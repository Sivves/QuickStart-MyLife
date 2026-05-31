#include <stdio.h>
#include <string.h>
#include "QuickStart.h"
#include <esp_wifi.h>
#include <esp_event.h>
#include <esp_netif.h>
#include <esp_timer.h>
#include <nvs_flash.h>
#include <freertos/event_groups.h>
#include <driver/gpio.h>

static int joystick_x_pin = -1;
static int joystick_y_pin = -1;
static int joystick_button_pin = -1;

static void event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        esp_wifi_connect();
    }
}

//arduino functions
void pinMode(int pin, int mode){
    gpio_set_direction(pin, mode);
}
void digitalWrite(int pin, int value){
    gpio_set_level(pin, value);
}
int digitalRead(int pin){
    return gpio_get_level(pin);
}
void delay(int ms){
    vTaskDelay(pdMS_TO_TICKS(ms));
}
int millis(void){
    return esp_timer_get_time() / 1000;
}

//modded arduino functions
/*
int taskmillis(void){
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
}
    */

// wifi functionality
void wifi_init(void){
    // Initialize NVS
    nvs_flash_init();
    // Initialize network stack
    esp_netif_init();
    esp_event_loop_create_default();
    // Create default Wi-Fi station
    esp_netif_create_default_wifi_sta();

    // Initialize Wi-Fi driver
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    esp_wifi_set_mode(WIFI_MODE_STA);

    // Register event handlers (to know when connected)
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL);

    // Start Wi-Fi
    esp_wifi_start();
}
void wifi_connect(const char* ssid, const char* password){
    wifi_config_t wifi_config = {0};
    strncpy((char*)wifi_config.sta.ssid, ssid, sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char*)wifi_config.sta.password, password, sizeof(wifi_config.sta.password) - 1);
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
    esp_wifi_connect();
}

void wifi_disconnect(void){
    esp_wifi_disconnect();
}

int wifi_status(void){
    wifi_ap_record_t ap_info;
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK) {
        return 1; // Connected
    }
    return 0; // Not connected
}

void wifi_hotspot_init(const char* ssid, const char* password){
    wifi_config_t wifi_config = {0};
    strncpy((char*)wifi_config.ap.ssid, ssid, sizeof(wifi_config.ap.ssid) - 1);
    strncpy((char*)wifi_config.ap.password, password, sizeof(wifi_config.ap.password) - 1);
    wifi_config.ap.ssid_len = strlen(ssid);
    wifi_config.ap.max_connection = 4;
    wifi_config.ap.authmode = WIFI_AUTH_WPA_WPA2_PSK;

    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
    esp_wifi_start();
}

char* wifi_get_ip(void){
    esp_netif_ip_info_t ip_info;
    esp_netif_t* netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    if (netif == NULL) {
        return NULL;
    }
    if (esp_netif_get_ip_info(netif, &ip_info) == ESP_OK) {
        static char ip_str[16];
        sprintf(ip_str, "%d.%d.%d.%d", IP2STR(&ip_info.ip));
        return ip_str;
    }
    return NULL;
}

// NVS functionality
void nvs_init(void){
    nvs_flash_init();
}
void nvs_set(const char* key, const char* value){
    nvs_handle_t nvs_handle;
    nvs_open("storage", NVS_READWRITE, &nvs_handle);
    nvs_set_str(nvs_handle, key, value);
    nvs_commit(nvs_handle);
    nvs_close(nvs_handle);
}
const char* nvs_get(const char* key){
    nvs_handle_t nvs_handle;
    if (nvs_open("storage", NVS_READONLY, &nvs_handle) != ESP_OK) {
        return NULL;
    }
    static char value[64];
    size_t length = sizeof(value);
    if (nvs_get_str(nvs_handle, key, value, &length) != ESP_OK) {
        nvs_close(nvs_handle);
        return NULL;
    }
    nvs_close(nvs_handle);
    return value;
}
void nvs_erase(const char* key){
    nvs_handle_t nvs_handle;
    nvs_open("storage", NVS_READWRITE, &nvs_handle);
    nvs_erase_key(nvs_handle, key);
    nvs_commit(nvs_handle);
    nvs_close(nvs_handle);
}

// input logic
    //joystick stuffs
void joystick_init(int x_pin, int y_pin, int button_pin){
    joystick_x_pin = x_pin;
    joystick_y_pin = y_pin;
    joystick_button_pin = button_pin;
    pinMode(joystick_x_pin, GPIO_MODE_INPUT);
    pinMode(joystick_y_pin, GPIO_MODE_INPUT);
    pinMode(joystick_button_pin, GPIO_MODE_INPUT);
}
int joystick_read_x(void){
    return digitalRead(joystick_x_pin);
}
int joystick_read_y(void){
    return digitalRead(joystick_y_pin);
}
int joystick_read_button(void){
    return digitalRead(joystick_button_pin);
}
    //button related stuffs
void buttonToggle(int pin){
    int state = digitalRead(pin);
    digitalWrite(pin, !state);
}