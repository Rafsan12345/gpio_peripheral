#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio_peripheral.h"

void app_main(void)
{
    gp_dac_init(DAC_CHANNEL_1); // GPIO25 DAC

    while(1)
    {
        for(int val=0; val<=255; val+=5)
        {
            gp_dac_set(DAC_CHANNEL_1, val);
            vTaskDelay(pdMS_TO_TICKS(20));
        }
        for(int val=255; val>=0; val-=5)
        {
            gp_dac_set(DAC_CHANNEL_1, val);
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}
