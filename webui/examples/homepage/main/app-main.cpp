
// Start Docker
// docker run --rm -v ${PWD}:/home/mycomponents -w /home/mycomponents/webui/examples/homepage -e HOME=/tmp -p 8001:8001 -it espressif/idf
#include <string>
#include <chrono>
#include <thread>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "esp_log.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"

static const char* TAG = __FILE_NAME__;       // Локальный тег логирования модуля



using namespace std;
using namespace std::chrono;


 #define NUM_TIMERS 1
 TimerHandle_t xTimers[NUM_TIMERS];
 
 const auto sleep_time = seconds{10};


 void vMyTimer_callback(TimerHandle_t xTimer)
 {
    // static acmot_sineval_t pwmval = 0;
    // pwmval++;
    // ESP_LOGI(TAG, "pwmval = %d", pwmval);
    // motor.test_pwm(pwmval);
 }



extern "C" [[noreturn]] void app_main(void)
{

    printf("WebUI hello!\n");

    /* Print chip information */
    esp_chip_info_t chip_info;
    uint32_t flash_size;
    esp_chip_info(&chip_info);
    printf("This is %s chip with %d CPU core(s), %s%s%s%s, ",
           CONFIG_IDF_TARGET,
           chip_info.cores,
           (chip_info.features & CHIP_FEATURE_WIFI_BGN) ? "WiFi/" : "",
           (chip_info.features & CHIP_FEATURE_BT) ? "BT" : "",
           (chip_info.features & CHIP_FEATURE_BLE) ? "BLE" : "",
           (chip_info.features & CHIP_FEATURE_IEEE802154) ? ", 802.15.4 (Zigbee/Thread)" : "");

    unsigned major_rev = chip_info.revision / 100;
    unsigned minor_rev = chip_info.revision % 100;
    printf("silicon revision v%d.%d, ", major_rev, minor_rev);
    if(esp_flash_get_size(NULL, &flash_size) != ESP_OK) {
        printf("Get flash size failed");
    }

    printf("%" PRIu32 "MB %s flash\n", flash_size / (uint32_t)(1024 * 1024),
           (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    printf("Minimum free heap size: %" PRIu32 " bytes\n", esp_get_minimum_free_heap_size());


     // Let the main task do something too
    while (true) {

        this_thread::sleep_for(sleep_time);
    }
}

