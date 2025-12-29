#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio_peripheral.h"

volatile int flag = 0;

// লাইব্রেরি ফাংশন দিয়ে ISR সংযুক্ত
static void IRAM_ATTR btn_isr(void *arg)
{
    flag = !flag;  // শুধু flag change করবে
}

void app_main(void)
{
    // Output pin
    gp_gpio_output_init(GPIO_NUM_2);

    // Input pin
    gp_gpio_input_init(GPIO_NUM_4, GPIO_PULLUP_ONLY);

    // Interrupt attach from library
    gp_gpio_interrupt_init(GPIO_NUM_4,
                           GPIO_INTR_NEGEDGE,
                           btn_isr,
                           NULL);

    while(1)
    {
        // Main loop কোনো interrupt logic handle করছে না
        // শুধু output এর মান দেখাচ্ছে
        gp_gpio_write(GPIO_NUM_2, flag);
        printf("Flag = %d\n", flag);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
