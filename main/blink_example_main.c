#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LOG_LOCAL_LEVEL ESP_LOG_DEBUG
#include "esp_log.h"
#include "esp_err.h"

#define LED 2   // LED embebido en GPIO2 (ESP32)

static uint8_t led_level = 0; 
static uint8_t count = 0;
static const char *TAG = "Inicializacion";

// Inicializar pin digital
esp_err_t init_led(void){
    gpio_reset_pin(LED);
    esp_err_t err = gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    
    if (err == ESP_OK){
        ESP_LOGI(TAG, "El LED se inicializo correctamente en GPIO %d", LED);
        ESP_LOGD(TAG, "Debug: init_led() regreso ESP_OK");
    } else {                
        ESP_LOGE(TAG, "El LED fallo en inicializarse.");
    }
    
    return err;
}

esp_err_t blink_led(void){
    led_level = !led_level;
    ESP_LOGD(TAG, "Debug: parpadeo del LED, siguiente estado = %u", led_level);
    ESP_LOGI(TAG, "El estado del LED cambio");
    return gpio_set_level(LED, led_level);    
}

void app_main(void){

    // ESP_LOG_ERROR   -> Solo errores
    // ESP_LOG_WARN    -> Warning + Error
    // ESP_LOG_INFO    -> Info + Warning + Error
    // ESP_LOG_DEBUG   -> Debug + Info + Warning + Error
       
    esp_log_level_set(TAG, ESP_LOG_DEBUG);

    ESP_ERROR_CHECK(init_led());

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(blink_led());
        count++;
        
        if (count > 30) count = 0;

        if (count < 10){
            ESP_LOGI(TAG, "Log de info");
        } 
        else if (count < 20){
            ESP_LOGW(TAG, "Log de warning");
        } 
        else {
            ESP_LOGE(TAG, "Log de error");
        }
    }    
}
