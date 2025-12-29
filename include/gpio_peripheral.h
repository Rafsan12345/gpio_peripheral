#ifndef GPIO_PERIPHERAL_H
#define GPIO_PERIPHERAL_H

#include "driver/gpio.h"
#include "driver/adc.h"
#include "driver/ledc.h"
#include "driver/dac.h"
#include "driver/uart.h"
#include "driver/spi_master.h"
#include "driver/i2c.h"

/* ========= GPIO ========= */
void gp_gpio_output_init(gpio_num_t pin);
void gp_gpio_input_init(gpio_num_t pin, gpio_pull_mode_t pull);
void gp_gpio_write(gpio_num_t pin, int level);
int  gp_gpio_read(gpio_num_t pin);

/* ========= GPIO INTERRUPT ========= */
void gp_gpio_interrupt_init(gpio_num_t pin,
                            gpio_int_type_t intr_type,
                            gpio_isr_t isr_handler,
                            void *arg);

/* ========= ADC ========= */
void gp_adc_init(adc1_channel_t channel);
int  gp_adc_read(adc1_channel_t channel);

/* ========= PWM (LEDC) ========= */
// PWM init
void pwm_init( int gpio_pin, int freq_hz, int duty_resolution );

// Set PWM duty
void gp_pwm_set_duty(ledc_channel_t channel, uint32_t duty);

// Update duty (helper)
void gp_pwm_update_duty(ledc_channel_t channel);

/* ========= DAC ========= */
void gp_dac_init(dac_channel_t channel);
void gp_dac_set(dac_channel_t channel, uint8_t value);

/* ========= UART ========= */
void gp_uart_init(uart_port_t uart_num,
                  int tx_pin,
                  int rx_pin,
                  int baud);
void gp_uart_send(uart_port_t uart_num, const char *data);

/* ========= SPI (MASTER) ========= */
void gp_spi_init(spi_host_device_t host,
                 int mosi,
                 int miso,
                 int sclk);

/* ========= I2C (MASTER) ========= */
void i2c_master_init(int sda_io_num, int scl_io_num, int clk_speed, int freq_hz, i2c_port_t i2c_master_num);

void init_spi(spi_device_handle_t *spi_handle,
              int pin_mosi, int pin_miso, int pin_sclk, int pin_cs);
#endif
