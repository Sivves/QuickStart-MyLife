idf_component_register(SRCS "QuickStart.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_gpio nvs_flash esp_netif esp_event esp_wifi freertos esp_timer)