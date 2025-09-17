#include "dht.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "rom/ets_sys.h"

static const char *TAG = "DHT";

#define DHT_READ_TIMEOUT_US 100

/**
 * @brief Waits for the GPIO pin to reach a specific level.
 *
 * @param pin The GPIO pin number.
 * @param level The target level (0 or 1).
 * @param timeout_us Timeout in microseconds.
 * @return esp_err_t ESP_OK on success, ESP_ERR_TIMEOUT on timeout.
 */
static esp_err_t _wait_for_level(gpio_num_t pin, int level, uint32_t timeout_us) {
    uint64_t start_time = esp_timer_get_time();
    while (gpio_get_level(pin) != level) {
        if (esp_timer_get_time() - start_time > timeout_us) {
            return ESP_ERR_TIMEOUT;
        }
    }
    return ESP_OK;
}

/**
 * @brief Reads the 40 bits of data from the DHT sensor.
 *
 * @param pin The GPIO pin number.
 * @param data An array to store the 5 bytes of data.
 * @return esp_err_t ESP_OK on success, or an error code on failure.
 */
static esp_err_t _read_dht_data(gpio_num_t pin, uint8_t data[5]) {
    // Phase A: Send start signal
    gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    gpio_set_level(pin, 0);
    ets_delay_us(18000); // 18ms
    gpio_set_level(pin, 1);
    ets_delay_us(30); // 30us
    gpio_set_direction(pin, GPIO_MODE_INPUT);

    // Phase B: Wait for sensor response
    if (_wait_for_level(pin, 0, DHT_READ_TIMEOUT_US) != ESP_OK) {
        ESP_LOGE(TAG, "Timeout waiting for sensor response (low)");
        return ESP_ERR_TIMEOUT;
    }
    if (_wait_for_level(pin, 1, DHT_READ_TIMEOUT_US) != ESP_OK) {
        ESP_LOGE(TAG, "Timeout waiting for sensor response (high)");
        return ESP_ERR_TIMEOUT;
    }

    // Phase C: Read data bits
    for (int i = 0; i < 40; i++) {
        // Wait for the bit to start (low level)
        if (_wait_for_level(pin, 0, DHT_READ_TIMEOUT_US) != ESP_OK) {
            ESP_LOGE(TAG, "Timeout waiting for bit %d start", i);
            return ESP_ERR_TIMEOUT;
        }
        // Wait for the bit to end (high level)
        if (_wait_for_level(pin, 1, DHT_READ_TIMEOUT_US) != ESP_OK) {
            ESP_LOGE(TAG, "Timeout waiting for bit %d end", i);
            return ESP_ERR_TIMEOUT;
        }

        uint64_t start_time = esp_timer_get_time();
        // Wait for the high pulse to finish
        if (_wait_for_level(pin, 0, DHT_READ_TIMEOUT_US) != ESP_OK) {
            ESP_LOGE(TAG, "Timeout waiting for bit %d pulse finish", i);
            return ESP_ERR_TIMEOUT;
        }
        uint64_t pulse_width = esp_timer_get_time() - start_time;

        // Shift the bit into the data array
        data[i / 8] <<= 1;
        if (pulse_width > 40) { // Long pulse (70us) is '1', short pulse (26-28us) is '0'
            data[i / 8] |= 1;
        }
    }

    // Phase D: Checksum validation
    uint8_t checksum = data[0] + data[1] + data[2] + data[3];
    if (checksum != data[4]) {
        ESP_LOGE(TAG, "Checksum error. Expected: %d, Got: %d", data[4], checksum);
        return ESP_FAIL;
    }

    return ESP_OK;
}

esp_err_t dht_init(gpio_num_t pin, uint8_t type) {
    // Configure the GPIO pin as open-drain with a pull-up resistor.
    // This allows switching between output (for start signal) and input (for reading).
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << pin),
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&io_conf);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure GPIO %d", pin);
        return err;
    }
    ESP_LOGI(TAG, "DHT sensor initialized on GPIO %d", pin);
    return ESP_OK;
}

esp_err_t dht_read_float_data(uint8_t type, gpio_num_t pin, float *humidity, float *temperature) {
    uint8_t data[5] = {0, 0, 0, 0, 0};

    // The sensor can be busy, so we retry a few times.
    int max_retries = 3;
    for (int i = 0; i < max_retries; i++) {
        if (_read_dht_data(pin, data) == ESP_OK) {
            // Calculate temperature and humidity based on sensor type
            if (type == DHT_TYPE_DHT11) {
                *humidity = data[0];
                *temperature = data[2];
            } else { // DHT22, AM2302
                *humidity = (data[0] * 256 + data[1]) / 10.0;
                *temperature = ((data[2] & 0x7F) * 256 + data[3]) / 10.0;
                if (data[2] & 0x80) { // Negative temperature
                    *temperature *= -1;
                }
            }
            ESP_LOGI(TAG, "Read from DHT: Humidity: %.1f%%, Temperature: %.1f°C", *humidity, *temperature);
            return ESP_OK;
        }
        // Wait before retrying
        vTaskDelay(pdMS_TO_TICKS(500));
    }

    ESP_LOGE(TAG, "Failed to read from DHT sensor after multiple retries.");
    return ESP_FAIL;
}