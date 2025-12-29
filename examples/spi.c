#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#include "gpio_peripheral.h"


#define PIN_MOSI 23
#define PIN_MISO 19
#define PIN_SCLK 18
#define PIN_CS   5   // Chip Select



void app_main(void)
{
    spi_device_handle_t spi_handle;
    init_spi(&spi_handle, PIN_MOSI, PIN_MISO, PIN_SCLK, PIN_CS);

    while(1)
    {
        uint8_t tx_data[1] = {0xAA};
        uint8_t rx_data[1] = {0};

        spi_transaction_t t = {
            .length = 8,       // bits
            .tx_buffer = tx_data,
            .rx_buffer = rx_data
        };

        esp_err_t ret = spi_device_transmit(spi_handle, &t);
        if(ret == ESP_OK) {
            printf("Received = 0x%X\n", rx_data[0]);
        } else {
            printf("SPI transmit error: %d\n", ret);
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
