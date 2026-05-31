# QuickStart-MyLife
Makes my life easier with macros
Basically just a bunch of stuff I like

Dependencies:
esp_driver_gpio 
nvs_flash 
esp_netif 
esp_event 
esp_wifi 
freertos 
esp_timer


# Arduino functions:
pinMode(pin, mode) - sets the pinMode to either output or input
digitalWrite(pin, value) - writes a high or low digital value (also for some reason works as analogWrite, might change in the future)
digitalRead(pin) - reads a pin
delay(ms) - delay in milliseconds
millis(void) - counts the time elapsed since esp32 was on
    extra:
    taskMillis(void) - counts time elapsed on a task

# wifi
wifi_init(void) - starts the wifi
wifi_connect(ssid, password) - connects to a network
wifi_disconnect(void) - force disconnects
wifi_status(void) - checks the wifi status
wifi_hotspot_init(ssid, password) - starts a hotspot with a specified ssid and password
wifi_get_ip(void) - gets the wifi's ip address

# Non-Volatile Storage
nvs_init(void) - initializes the nvs
nvs_set(key, value) - creates a key
nvs_get(key) - grabs a key
nvs_erase(key) - erases a key

# input related things
joystick_init(void) - initializes a joystick
joystick_read_x(void) - reads the value of the x potentiometer on the joystick
joystick_read_y(void) - reads the value of the y potentiometer
joystick_read_button(void) - reads the value of the button on the joystick

buttonToggle(pin) - sets up the button logic for a pin (must be input)