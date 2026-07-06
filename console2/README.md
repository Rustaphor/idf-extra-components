# Console2 Component

## Overview

Console2 — компонент для ESP-IDF, предоставляющий интерактивную интерфейсы консольных оболочек. В библиотеке уже реализован компонент UART. Компонент реализует объектно-ориентированный подход к управлению консолью и командами представляет удобную оболочку C++ встроенного в ESP-IDF компонента `console`, используя FreeRTOS для многозадачности. Легковесная библиотека *linenoise* для продвинутой работы с командной строкой.

При подключении к чипу ESP32 консоль недоступна (неактивна). Чтобы активировать консоль необходимо нажать клавишу <kbd>Enter</kbd>. Из консоли можно выйти командой `exit`.

> [!TIP]
> Неактивность по-умолчанию предусмотрена, чтобы не мешать стандартному выводу логов в поток `stdout`, в случае UART. Но если вдруг требуется взаимодействие, диагностика, работы, можно активировать консоль.

## Features

- Объектно-ориентированная архитектура на C++
- Поддержка регистрации и отмены регистрации пользовательских команд
- Встроенные команды: `help`, `exit`
- История команд с возможностью сохранения в память
- Автодополнение команд по нажатию Tab
- История команд сохраняется только в памяти (ОЗУ), компонент NVS и FAT удалены за ненадобностью
- Навигация по истории команд с помощью стрелок <kbd>Up</kbd>/<kbd>Down</kbd>
- Мультистрочный ввод команд
- Конфигурируемые параметры через `menuconfig`
- Асинхронное управление
- Совместимость с любыми чипами ESP32

> [!TIP]
> Также есть команда `info`, как примеркода  использования библиотеки. Эту команду нужно добавить вручную, как любые новые собственные команды.

## Architecture

### Основные классы

#### `AConsole2` (абстрактный базовый класс)

Класс `AConsole2` предоставляет общий интерфейс для управления консолью:

- `initialize()` — инициализация периферии консоли
- `run()` — запуск консоли (создание задачи FreeRTOS)
- `stop()` — остановка консоли
- `registerCommand()` — регистрация пользовательской команды
- `unregisterCommand()` — удаление команды из списка
- `getState()` — получение текущего состояния консоли

#### `AConsole2Cmd` (абстрактный класс команды)

Базовый класс для создания пользовательских команд:

- Конструктор принимает имя команды, описание и подсказки
- Метод `exec_func_cb()` — обработчик команды (должен быть переопределен в производных классах)
- Вспомогательный метод `getOpts()` для парсинга аргументов и флагов

#### `CUartConsole2` (реализация UART-консоли)

Готовый реализованный класс консоли UART:

- Создает отдельную задачу FreeRTOS для обработки консольного ввода
- Поддерживает конфигурируемый номер UART порта и размер буфера
- Использует драйверы UART/USB-SERIAL-JTAG/USB-CDC в зависимости от конфигурации

### Состояния консоли

- `CONSOLE_STATUS_NOT_INITIALIZED` — консоль не инициализирована
- `CONSOLE_STATUS_INITIALIZED` — консоль инициализирована, но не запущена
- `CONSOLE_STATUS_RUNNED` — консоль активна и обрабатывает команды
- `CONSOLE_STATUS_BUSY` — в данный момент исполняется команда


## Usage Example

### 1. Подключение и установка библиотеки

В корневой директории своего проекта необходимо внести изменения в имеющийся файл или создать новый `idf_component.yml`. В разделе зависимостей, необходимо вписать адрес репозитория библиотеки, как сделано ниже.

```yaml
dependencies:
  # Define a dependency from a Git repository
  console2:
    path: console2
    git: https://github.com/Rustaphor/idf-extra-components.git
```

Далее требуется полностью очистить проект и пересобрать, командами ниже:

```bash
idf.py fullclean build
```

При очередной сборке, сборочная система должна начать скачивать библиотеку из репозитория. После успешного выполнения команды настройки библиотеки должны отобразиться в меню `idf.py menuconfig`.

> [!TIP]
> Настройки по-умолчанию подходят для большинства проектов можно не менять


### 2. Регистрация и использование консоли

```cpp
#include "CUartConsole2.h"

// Создание экземпляра консоли
CUartConsole2 console;

// Инициализация периферии
console.initialize();

// Регистрация пользовательской команды
MyCommand myCmd;
console.registerCommand(myCmd);

// Запуск консоли (задача FreeRTOS)
console.run();
```

### 3. Циклический опрос проверка ввода Enter

С целью экономии ресурсов, запуск консоли по факту происходит из прерывания. Низкоуровневый драйвер UART сообщает о наличии символа в потоке, позже низкоприоритетный поток, например, поток бездействия *Idle* проверяет, нажатие <kbd>Enter</kbd>.

Необходимо вызывать в любом удобном бесконечном цикле добавить неблокирующую функцию опроса срабатывания прерывания

```cpp
// Функция обратного вызова Idle Task FreeRTOS
#ifdef CONFIG_FREERTOS_USE_IDLE_HOOK
extern "C"
void vApplicationIdleHook(void) {
    // В бесконечном цикле (например, в idle-задаче) вызывать dispatch()
     console2.dispatch();
}
#endif
```


### 4. Создание пользовательской команды

```cpp
#include "AConsole2Cmd.h"

class MyCommand : public AConsole2Cmd {
public:
    MyCommand() : AConsole2Cmd("mycmd", "My custom command") {}
    
    int exec_func_cb(int argc, char* argv[]) override {
        printf("MyCommand executed!\n");
        return 0;
    }
};
```


## Configuration

Конфигурация компонента выполняется через `menuconfig`:

```
Component config > Console2 Component
```

| Параметр | По умолчанию | Описание |
|----------|-------------|----------|
| `CONSOLE2_STORE_HISTORY` | `y` | Сохранение истории команд в памяти |
| `CONSOLE2_PRESSENTER_MSG` | `y` | Показ сообщения о входе в консоль |
| `CONSOLE2_MAX_COMMAND_LINE_LENGTH` | `256` | Максимальная длина командной строки |
| `CONSOLE2_TASK_HEAP_STACK_SIZE` | `3072` | Размер стека задачи консоли (байты) |
| `CONSOLE2_GREETINGS_MESSAGE` | "Welcome to the console command line interface" | Приветственное сообщение |

## Dependencies

Зависимости компонента

- `console` (ESP-IDF)
- `cmd_system` (из примеров ESP-IDF)
- `esp_driver_uart`
- `esp_driver_usb_serial_jtag`
- `esp_hw_support`

## Requirements

- ESP-IDF >= 5.0
- C++17 compatible compiler

## License

Apache License Version 2.0, January 2004


[1]: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/tools/idf-component-manager.html "IDF Component Manager"
[2]: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html "ESP-IDF Main Page"
[3]: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/build-system.html "ESP-IDF: Build System"
