#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio_peripheral.h"

void app_main(void)
{
    gp_adc_init(ADC1_CHANNEL_6); // GPIO34 ADC

    while(1)
    {
        int val = gp_adc_read(ADC1_CHANNEL_6);
        printf("ADC Value = %d\n", val);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
