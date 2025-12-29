#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio_peripheral.h"

void app_main(void)
{
    gp_uart_init(UART_NUM_1, 17, 16, 115200);

    while(1)
    {
        gp_uart_send(UART_NUM_1, "Hello ESP32 UART!\r\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
