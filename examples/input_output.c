#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio_peripheral.h"

void app_main(void)
{
    gp_gpio_output_init(GPIO_NUM_2);       // Output pin
    gp_gpio_input_init(GPIO_NUM_4, GPIO_PULLUP_ONLY); // Input pin

    while(1)
    {
        int input_val = gp_gpio_read(GPIO_NUM_4);
        printf("Input GPIO4 = %d\n", input_val);

        gp_gpio_write(GPIO_NUM_2, input_val); // Mirror input to output
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
