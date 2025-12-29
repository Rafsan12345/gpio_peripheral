#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c.h"
#include "gpio_peripheral.h"




#define I2C_MASTER_NUM I2C_NUM_0           // I2C port number for master device
#define I2C_MASTER_SDA 21                   // GPIO number for I2C master data
#define I2C_MASTER_SCL 22                   // GPIO number for I2C master clock
#define I2C_MASTER_FREQ 100000              // I2C master clock frequency
#define SLAVE_ADDR 0x28                     // I2C slave device address



void app_main(void)
{
    i2c_master_init(I2C_MASTER_SDA, I2C_MASTER_SCL, I2C_MASTER_FREQ, I2C_MASTER_FREQ, I2C_MASTER_NUM);
    
    uint8_t write_data = 0x55;
    uint8_t read_data = 0;

    while(1)
    {
        // Write to I2C slave
        i2c_master_write_to_device(I2C_MASTER_NUM, SLAVE_ADDR, &write_data, 1, pdMS_TO_TICKS(1000));
        printf("I2C sent 0x%X to slave 0x%X\n", write_data, SLAVE_ADDR);

        // Read from I2C slave
        i2c_master_read_from_device(I2C_MASTER_NUM, SLAVE_ADDR, &read_data, 1, pdMS_TO_TICKS(1000));
        printf("I2C received 0x%X from slave 0x%X\n", read_data, SLAVE_ADDR);

        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
