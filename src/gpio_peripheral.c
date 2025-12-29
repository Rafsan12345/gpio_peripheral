#include "gpio_peripheral.h"
#include <string.h>

/* ========= GPIO ========= */
void gp_gpio_output_init(gpio_num_t pin)
{
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode = GPIO_MODE_OUTPUT
    };
    gpio_config(&cfg);
}

void gp_gpio_input_init(gpio_num_t pin, gpio_pull_mode_t pull)
{
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en =
            (pull == GPIO_PULLUP_ONLY || pull == GPIO_PULLUP_PULLDOWN),
        .pull_down_en =
            (pull == GPIO_PULLDOWN_ONLY || pull == GPIO_PULLUP_PULLDOWN)
    };
    gpio_config(&cfg);
}

void gp_gpio_write(gpio_num_t pin, int level)
{
    gpio_set_level(pin, level);
}

int gp_gpio_read(gpio_num_t pin)
{
    return gpio_get_level(pin);
}

/* ========= GPIO INTERRUPT ========= */
void gp_gpio_interrupt_init(gpio_num_t pin,
                            gpio_int_type_t intr_type,
                            gpio_isr_t isr_handler,
                            void *arg)
{
    gpio_set_intr_type(pin, intr_type);
    gpio_install_isr_service(0);
    gpio_isr_handler_add(pin, isr_handler, arg);
}

/* ========= ADC ========= */
void gp_adc_init(adc1_channel_t channel)
{
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(channel, ADC_ATTEN_DB_12);
}

int gp_adc_read(adc1_channel_t channel)
{
    return adc1_get_raw(channel);
}

/* ========= PWM ========= */
static ledc_channel_t _channel;
static ledc_timer_t _timer;
static ledc_mode_t _speed_mode = LEDC_HIGH_SPEED_MODE;

void pwm_init( int gpio_pin, int freq_hz, int duty_resolution )
{
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_HIGH_SPEED_MODE,
        .duty_resolution  = duty_resolution,
        .timer_num        = LEDC_TIMER_0,
        .freq_hz          = freq_hz,
        .clk_cfg          = LEDC_AUTO_CLK,
        .deconfigure      = false,
    };
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_HIGH_SPEED_MODE,
        .channel        = LEDC_CHANNEL_0,
        .timer_sel      = LEDC_TIMER_0,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = gpio_pin,
        .duty           = 0,
        .hpoint         = 0,
    };
    ledc_timer_config(&ledc_timer);
    ledc_channel_config(&ledc_channel);

    //return 0;
}

void gp_pwm_set_duty(ledc_channel_t channel, uint32_t duty)
{
    ledc_set_duty(_speed_mode, channel, duty);
}

void gp_pwm_update_duty(ledc_channel_t channel)
{
    ledc_update_duty(_speed_mode, channel);
}
















/* ========= DAC ========= */
void gp_dac_init(dac_channel_t channel)
{
    dac_output_enable(channel);
}

void gp_dac_set(dac_channel_t channel, uint8_t value)
{
    dac_output_voltage(channel, value);
}

/* ========= UART ========= */
void gp_uart_init(uart_port_t uart_num,
                  int tx_pin,
                  int rx_pin,
                  int baud)
{
    uart_config_t cfg = {
        .baud_rate = baud,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1
    };

    uart_driver_install(uart_num, 1024, 0, 0, NULL, 0);
    uart_param_config(uart_num, &cfg);
    uart_set_pin(uart_num, tx_pin, rx_pin,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
}

void gp_uart_send(uart_port_t uart_num, const char *data)
{
    uart_write_bytes(uart_num, data, strlen(data));
}

/* ========= SPI (MASTER) ========= */
void init_spi(spi_device_handle_t *spi_handle,
              int pin_mosi, int pin_miso, int pin_sclk, int pin_cs)
{
    esp_err_t ret;

    // SPI bus configuration
    spi_bus_config_t buscfg = {
        .mosi_io_num = pin_mosi,
        .miso_io_num = pin_miso,
        .sclk_io_num = pin_sclk,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4096
    };

    // Initialize the SPI bus
    ret = spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        printf("Failed to initialize SPI bus: %d\n", ret);
        return;
    }

    // SPI device configuration
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1*1000*1000,   // 1 MHz
        .mode = 0,                        // SPI mode 0
        .spics_io_num = pin_cs,           // CS pin
        .queue_size = 1
    };

    // Attach device to SPI bus
    ret = spi_bus_add_device(SPI2_HOST, &devcfg, spi_handle);
    if (ret != ESP_OK) {
        printf("Failed to add SPI device: %d\n", ret);
        return;
    }
}

/* ========= I2C (MASTER) ========= */



void i2c_master_init(int sda_io_num, int scl_io_num, int clk_speed, int freq_hz, i2c_port_t i2c_master_num)
{
    i2c_config_t cfg = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = sda_io_num,
        .scl_io_num = scl_io_num,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = freq_hz
    };

    i2c_param_config(i2c_master_num, &cfg);
    i2c_driver_install(i2c_master_num, cfg.mode, 0, 0, 0);
}