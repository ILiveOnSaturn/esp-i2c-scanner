#include "driver/i2c_types.h"
#include "esp_err.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "soc/clk_tree_defs.h"
#include <freertos/FreeRTOS.h>
#include <stdint.h>


#define TAG "I2C Scanner"

#define I2C_MASTER_NUM I2C_NUM_0

#define I2C_MASTER_SCL_PIN 7
#define I2C_MASTER_SDA_PIN 6

void app_main(void)
{
    i2c_master_bus_handle_t bus_handle;

    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,
        .sda_io_num = I2C_MASTER_SDA_PIN,
        .scl_io_num = I2C_MASTER_SCL_PIN,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_LOGI(TAG, "initializing i2c bus");
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));

    ESP_LOGI(TAG, "initializing complete, starting scan...");


    esp_err_t res;
    for (uint16_t i=0; i<128; i++) {
        res = i2c_master_probe(bus_handle, i, 50);
        if (res == ESP_OK) {
            ESP_LOGI(TAG, "%02x: OK", i);
        } else if (res == ESP_ERR_TIMEOUT) {
            ESP_LOGI(TAG, "%02x: TT", i);
        } else {
            ESP_LOGI(TAG, "%02x: --", i);
        }
    }


    ESP_LOGI(TAG, "stopped scanning, deinitializing...");
    ESP_ERROR_CHECK(i2c_del_master_bus(bus_handle));
    ESP_LOGI(TAG, "Done, entering sleep.");


    vTaskDelay(pdMS_TO_TICKS(10000000));
}
