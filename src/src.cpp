/**
 * @file inc.cpp
 * @brief Implementation of hardware initialization and utility functions for ESP32 IoT system.
 * 
 * This file implements functions declared in inc.hpp for:
 * - LCD initialization
 * - Servo, LED, and NeoPixel initialization
 * - MQTT setup
 * - WiFi connection
 * - URL encoding
 * - RGB parsing
 * - Sending MQTT messages
 * 
 * @author Mohamed Waaer
 * @email mohamedshabanelwa3er@gmail.com
 */

#include "inc.hpp"

/**
 * @brief Initializes the I2C LCD display.
 *
 * Turns on the backlight and sets the cursor to the top-left corner.
 *
 * @param LCD Reference to LiquidCrystal_I2C object
 */
void vidLcdInitialization(LiquidCrystal_I2C &LCD)
{
    LCD.init();          ///< Initialize the LCD
    LCD.backlight();     ///< Turn on LCD backlight
    LCD.setCursor(0, 0);///< Set cursor to row 0, column 0
}

/**
 * @brief Initializes the servo motor and sets it to 0 degrees.
 *
 * @param ServoMotor Reference to Servo object
 * @param pin GPIO pin connected to servo
 * @param min Minimum pulse width
 * @param max Maximum pulse width
 */
void vidServoInitialization(Servo &ServoMotor, int pin, int min, int max)
{
    ServoMotor.attach(pin, min, max); ///< Attach servo to pin with pulse range
    ServoMotor.write(0);              ///< Initialize servo at 0 degrees
}

/**
 * @brief Initializes the onboard LED pin as output.
 */
void vidLEDInitialization(void)
{
    pinMode(LED, OUTPUT); ///< Configure LED pin as output
}

/**
 * @brief Initializes NeoPixel LED array.
 *
 * Uses FastLED library to attach WS2812 LEDs to specified pin.
 *
 * @param ArrayofLeds Array of CRGB LEDs
 * @param LedNumbers Number of LEDs in the array
 */
void vidNEOPIXELInitialization(CRGB ArrayofLeds[], int LedNumbers)
{
    FastLED.addLeds<WS2812, LED_PIN, GRB>(ArrayofLeds, LedNumbers); ///< Attach LED strip
}

/**
 * @brief Initializes MQTT client with server and callback.
 *
 * @param Client Reference to PubSubClient
 * @param domain MQTT broker domain or IP
 * @param port MQTT broker port
 * @param callback Function pointer for incoming MQTT messages
 */
void vidMQTTLInitialization(PubSubClient &Client, const char *domain, uint16_t port, void (*callback)(char* topic, uint8_t* payload, uint32_t length))
{
    Client.setServer(domain, port); ///< Set MQTT server
    Client.setCallback(callback);   ///< Set callback function
}

/**
 * @brief URL-encodes a string for HTTP POST requests.
 *
 * Converts characters to %XX format if they are not alphanumeric or URL-safe.
 *
 * @param str Input string
 * @return Encoded string
 */
String urlencode(const String& str)
{
    String encoded = "";
    char c;
    char buf[4];

    for (int i = 0; i < str.length(); i++) 
    {
        c = str.charAt(i);
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') 
        {
            encoded += c; ///< Safe characters remain unchanged
        } 
        else 
        {
            snprintf(buf, sizeof(buf), "%%%02X", (unsigned char)c); ///< Convert to %XX
            encoded += buf;
        }
    }

    return encoded;
}

/**
 * @brief Parses RGB string in format "{R,G,B}" and stores in array.
 *
 * Example input: "{R:255,G:100,B:50}"
 *
 * @param data Input RGB string
 * @param RGB Pointer to array of 3 integers to store R, G, B values
 */
void ParseRGB(std::string data, int * RGB)
{
    data = data.substr(1, data.size() - 2); ///< Remove surrounding braces
    int pos = 0;
    std::string str, str2;
    std::stringstream s(data);

    while (std::getline(s, str, ':') && std::getline(s, str2, ',')) 
    {
        RGB[pos++] = std::stoi(str2); ///< Convert string to integer
    }
}

/**
 * @brief Publishes a message to a specific MQTT topic.
 *
 * @param Client Reference to PubSubClient
 * @param Topic MQTT topic string
 * @param Message Message payload as string
 */
void vidSendMQTTMessage(PubSubClient &Client, const char * Topic, std::string Message)
{
    Client.publish(Topic, Message.c_str()); ///< Publish message to MQTT
}

/**
 * @brief Connects ESP32 to a WiFi network.
 *
 * Blocks until the connection is successful.
 *
 * @param ssid WiFi SSID
 * @param passphrase WiFi password
 */
void vidWiFiInitialization(const char *ssid, const char *passphrase)
{
    WiFi.begin(ssid, passphrase); ///< Start WiFi connection

    while (WiFi.status() != WL_CONNECTED) 
    {
        delay(200); ///< Wait for connection
    }
}
