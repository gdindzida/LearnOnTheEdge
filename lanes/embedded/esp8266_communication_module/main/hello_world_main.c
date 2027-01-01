/* Hello World Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdbool.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_spi_flash.h"


void app_main()
{
    /* Print chip information */
    esp_chip_info_t chipInfo;
    esp_chip_info(&chipInfo);
    printf("This is ESP8266 chip with %d CPU cores, WiFi, ",
            chipInfo.cores);

    printf("silicon revision %d, ", chipInfo.revision);

    printf("%dMB %s flash\n", spi_flash_get_chip_size() / (1024 * 1024),
            (chipInfo.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    while (true) {
        printf("Hello world!\n");
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}

