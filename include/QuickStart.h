// some arduino functions I can't live without
void pinMode(int pin, int mode);
void digitalWrite(int pin, int value);
int digitalRead(int pin);
void delay(int milliseconds);
int millis(void);

#define HIGH 1
#define LOW 0

//modded arduino functions
int taskmillis(void);

// wifi functionality
void wifi_init(void);
void wifi_connect(const char* ssid, const char* password);
void wifi_disconnect(void);
int wifi_status(void);
void wifi_hotspot_init(const char* ssid, const char* password);
char* wifi_get_ip(void);

// NVS functionality
void nvs_init(void);
void nvs_set(const char* key, const char* value);
const char* nvs_get(const char* key);
void nvs_erase(const char* key);

// input logic
    //joystick stuffs
void joystick_init(int x_pin, int y_pin, int button_pin);
int joystick_read_x(void);
int joystick_read_y(void);
int joystick_read_button(void);

    //button related stuffs
void buttonToggle(int pin);
