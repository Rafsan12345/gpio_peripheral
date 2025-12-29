#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio_peripheral.h"

void app_main(void)
{
    pwm_init(18, 5000, LEDC_TIMER_8_BIT);

    while(1)
    {
        for(int duty=0; duty<=255; duty+=5)
        {
            ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, duty);
            ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}
