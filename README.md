# Rustaphor's ESP-IDF Extra Components

![Open Source badge](https://img.shields.io/badge/Open%20Source-Free-darkgreen?logo=opensourceinitiative)
![ESP-IDF Required badge](https://img.shields.io/badge/ESP--IDF-required-orange?logo=espressif)

Этот репозиторий содержит набор сторонних дополнительных библиотек (компонентов) для **ESP-IDF** (Espressif IoT Development Framework), предназначенных для работы с чипами ESP32.

## Установка

Правильно настроенный проект ESP-IDF автоматически копирует все файлы из репозитория, вручную ничего делать не нужно.
Клонируйте этот репозиторий в папку `components` вашего ESP-IDF проекта:

### 1. Создать/настроить файл проекта _idf_component.yml_

В корневой директории своего проекта необходимо внести изменения в имеющийся файл или создать новый `idf_component.yml`. В разделе зависимостей, необходимо вписать адрес репозитория библиотеки и её название, как указано ниже.

```yaml
dependencies:
  # Define a dependency from a Git repository
  console2:
    path: <component_name>
    git: https://github.com/Rustaphor/idf-extra-components.git
```

### 2. Очистить проект от старых кешей
Далее требуется полностью очистить проект и пересобрать, командами ниже:
```bash
idf.py fullclean build
```
> [!NOTE]
> При очередной сборке, сборочная система должна автоматически начать скачивать требуемый компонент из репозитория. После успешного выполнения команды появяться новые настройки компоненты в меню `idf.py menuconfig`.


После добавления компонента файлы добавятся в поддиректорию проекта `managed_components/<component_name>`, он будет автоматически обнаружен и подключен CMake при сборке проекта.

## Лицензия

Каждый компонент может иметь свою собственную лицензию. Пожалуйста, проверьте файл лицензии в каталоге конкретного компонента.
