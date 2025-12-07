/**
 * @file inc.hpp
 * @brief Header file for ESP32 IoT monitoring and control system.
 * 
 * This file contains:
 * - Macro definitions for pins, thresholds, MQTT, WiFi, and peripherals
 * - Function prototypes for hardware initialization and utilities
 * 
 * @author Mohamed Waaer
 * @email mohamedshabanelwa3er@gmail.com
 */

#ifndef __INC__H__
#define __INC__H__

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ESP32Servo.h>
#include <FastLED.h>
#include <LiquidCrystal_I2C.h>
#include <sstream>
#include <string>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

/** @defgroup MQTT_CONFIG MQTT Configuration
 *  @brief WiFi and MQTT server settings
 *  @{
 */
#define SSID                    "Wokwi-GUEST"       ///< WiFi SSID
#define PASSWORD                ""                  ///< WiFi password
#define MQTT_SERVER             "test.mosquitto.org" ///< MQTT broker domain
#define CLIENT_ID               "ESP32Client001"    ///< MQTT client ID
#define TEMPHUM_TOPIC           "TemperatureHumidity" ///< MQTT topic for temp/humidity
#define PORT                    (uint16_t)(1883)   ///< MQTT port
/** @} */

/** @defgroup ESP_CONFIG ESP32 Core Configuration
 *  @brief ESP32 core selection and serial settings
 *  @{
 */
#define ESP32_FIRST_CORE        (uint8_t)(0)        ///< Core 0
#define ESP32_SECONED_CORE      (uint8_t)(1)        ///< Core 1
#define SERIAL_BAUD_RATE        (uint16_t)(115200)  ///< Serial baud rate
/** @} */

/** @defgroup LCD_CONFIG LCD Configuration
 *  @brief I2C LCD addresses and dimensions
 *  @{
 */
#define LCD_24_I2C_ADDS         (uint8_t)(0x27)     ///< I2C address of LCD
#define LCD_24_COLS_NUMBER      (uint8_t)(20)       ///< Number of columns
#define LCD_24_ROWS_NUMBER      (uint8_t)(4)        ///< Number of rows
/** @} */

/** @defgroup TWILIO_CONFIG Twilio WhatsApp Configuration
 *  @brief Twilio credentials for sending WhatsApp messages
 *  @{
 */
#define TWILIO_SID              ("") ///< Twilio SID                  --> you will get it from trilio
#define TWILIO_AUTH_TOKEN       ("")   ///< Twilio auth token           --> you will get it from trilio
#define TWILIO_TO               ("")            ///< Destination WhatsApp number  --> will be like this "whatsapp:+YourNumber"
#define TWILIO_FROM             ("")             ///< Twilio WhatsApp sender       --> will be like this "whatsapp:+TrilioNumber"
/** @} */

/** @defgroup PINS Pin Configuration
 *  @brief GPIO pins used for sensors, LEDs, and peripherals
 *  @{
 */
#define DHTPIN                  (uint8_t)(25)      ///< DHT22 sensor pin
#define LED                     (uint8_t)(26)      ///< Digital LED pin
#define SERVO_PIN               (uint8_t)(2)       ///< Servo control pin
#define SERVO_MIN               (uint16_t)(500)    ///< Servo minimum pulse width
#define SERVO_MAX               (uint16_t)(2400)   ///< Servo maximum pulse width
#define LED_PIN                 (uint8_t)(27)      ///< NeoPixel LED pin
#define NUM_LEDS                (uint8_t)(16)      ///< Number of NeoPixel LEDs
/** @} */

/** @defgroup THRESHOLDS Thresholds
 *  @brief Sensor threshold values for alerts
 *  @{
 */
#define TEMP_THRESHOLD          (70.0)             ///< Temperature threshold in Celsius
#define HUM_THRESHOLD           (90.0)             ///< Humidity threshold in %
/** @} */

#define DHTTYPE DHT22  ///< DHT sensor type

/** @defgroup FUNCTION_PROTOTYPES Function Prototypes
 *  @brief Hardware initialization and utility functions
 *  @{
 */

/**
 * @brief Initializes the I2C LCD display.
 * 
 * @param LCD Reference to LiquidCrystal_I2C object
 */
void vidLcdInitialization(LiquidCrystal_I2C &LCD);

/**
 * @brief Initializes the servo motor.
 * 
 * @param ServoMotor Reference to Servo object
 * @param pin GPIO pin connected to servo
 * @param min Minimum pulse width
 * @param max Maximum pulse width
 */
void vidServoInitialization(Servo &ServoMotor , int pin, int min, int max);

/**
 * @brief Initializes onboard LED pins.
 */
void vidLEDInitialization(void);

/**
 * @brief Initializes NeoPixel LED array.
 * 
 * @param ArrayofLeds Array of CRGB LEDs
 * @param LedNumbers Number of LEDs
 */
void vidNEOPIXELInitialization(CRGB ArrayofLeds[], int LedNumbers);

/**
 * @brief Initializes MQTT client and sets callback.
 * 
 * @param Client Reference to PubSubClient
 * @param domain MQTT broker address
 * @param port MQTT broker port
 * @param callback Callback function for incoming messages
 */
void vidMQTTLInitialization(PubSubClient &Client, const char *domain, uint16_t port, void (*callback)(char* topic, uint8_t* payload, uint32_t length));

/**
 * @brief URL-encodes a string for HTTP POST requests.
 * 
 * @param str Input string
 * @return Encoded string
 */
String urlencode(const String& str);

/**
 * @brief Parses a string representing RGB values and stores in array.
 * 
 * @param data Input string in "R,G,B" format
 * @param RGB Pointer to array of 3 integers to store values
 */
void ParseRGB(std::string data, int * RGB);

/**
 * @brief Sends a message to a specific MQTT topic.
 * 
 * @param Client Reference to PubSubClient
 * @param Topic MQTT topic
 * @param Message Message payload
 */
void vidSendMQTTMessage(PubSubClient &Client, const char * Topic, std::string Message);

/**
 * @brief Connects to WiFi network with given credentials.
 * 
 * @param ssid WiFi SSID
 * @param passphrase WiFi password
 */
void vidWiFiInitialization(const char *ssid, const char *passphrase);

/** @} */ // end FUNCTION_PROTOTYPES

#endif
