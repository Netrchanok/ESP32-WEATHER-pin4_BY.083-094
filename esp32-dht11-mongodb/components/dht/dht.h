#ifndef DHT_H
#define DHT_H

#include "driver/gpio.h"
#include "esp_err.h"

// DHT11 sensor types
#define DHT_TYPE_DHT11 0

// Function declarations
esp_err_t dht_init(gpio_num_t pin, uint8_t type);
esp_err_t dht_read_float_data(uint8_t type, gpio_num_t pin, float *humidity, float *temperature);

#endif // DHT_H