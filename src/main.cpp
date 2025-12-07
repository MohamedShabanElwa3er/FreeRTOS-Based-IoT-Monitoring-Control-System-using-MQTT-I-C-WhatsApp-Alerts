
/**
 * @file main.c
 * @author Mohamed Waaer
 * @email mohamedshabanelwa3er@gmail.com
 * @brief Main application for ESP32 IoT monitoring and control system.
 *
 * This file manages:
 * - Temperature and humidity monitoring using DHT22 sensor
 * - LCD display updates via I2C
 * - Servo motor control
 * - NeoPixel LED control
 * - MQTT communication for remote control
 * - WhatsApp alerts via Twilio when thresholds are exceeded
 *
 * The system uses FreeRTOS tasks to separate:
 * - Sensor reading and alert generation
 * - MQTT handling
 *
 * @note All hardware initialization is performed in setup(), and loop() is unused because FreeRTOS tasks handle periodic execution.
 */

/** @defgroup Includes
 *  @brief Header
 *  @{
 */
#include "inc.hpp"

/** @} */
/** @defgroup MACROS Macros
 *  @brief Stack sizes and configuration constants
 *  @{
 */
#define SENSOR_TASK_STACK_SIZE      (uint16_t)(4096)  ///< Stack size for Sensor_Task
#define MQTT_TASK_STACK_SIZE        (uint16_t)(4096)  ///< Stack size for MQTT_Task
/** @} */

/** @defgroup GLOBAL_VARIABLES Global Variables
 *  @brief Variables used across tasks and functions
 *  @{
 */
float f32CurrentTempValue = 0;          ///< Current temperature in Celsius
float f32CurrentHumValue = 0;           ///< Current humidity in percentage
std::string strCurrentLightsState = ""; ///< Current lights state ("ON"/"OFF")
std::string strCurrentServoRotation = "";//< Current servo angle

DHT DHT_22_Sensor(DHTPIN, DHTTYPE);  ///< DHT22 sensor object
LiquidCrystal_I2C Screen(LCD_24_I2C_ADDS, LCD_24_COLS_NUMBER, LCD_24_ROWS_NUMBER); ///< I2C LCD
Servo Servo_Motor;                   ///< Servo motor object
CRGB ArrayofLeds[NUM_LEDS];         ///< NeoPixel LED array
WiFiClient espClient;                ///< WiFi client for MQTT
PubSubClient client(espClient);     ///< MQTT client

SemaphoreHandle_t LCD_RESOURCE_SEMAPHORE; ///< Mutex for LCD access

TaskHandle_t SensorTaskHandler; ///< Handle for Sensor_Task
TaskHandle_t MqttTaskHandler;   ///< Handle for MQTT_Task
/** @} */

/** @defgroup FUNCTION_DECLARATIONS Function Declarations
 *  @brief Prototypes of internal helper functions
 *  @{
 */
static void vidLcdConstantContent();
static int int32SendWhatsappMessageTwilio(const String& body);
/** @} */

/**
 * @brief Sends a WhatsApp message using Twilio API.
 *
 * Ensures WiFi connection before sending. Returns -1 if WiFi is unavailable,
 * otherwise posts the message to Twilio.
 *
 * @param body Message content to send
 * @return int Returns 0 on success, -1 on WiFi failure or HTTP POST error
 */
static int int32SendWhatsappMessageTwilio(const String& body) 
{
    int ret = 0;
    int counter = 5;

    while ((WiFi.status() != WL_CONNECTED) && (counter >= 0))
    {
        delay(200);
        counter--;
    }

    if (WiFi.status() != WL_CONNECTED)
    {
        ret = -1;
    }
    else
    {
        WiFiClientSecure clientSecure;
        clientSecure.setInsecure();
        HTTPClient https;

        String url = "https://api.twilio.com/2010-04-01/Accounts/";
        url += TWILIO_SID;
        url += "/Messages.json";

        String postData = "From=" + urlencode(TWILIO_FROM) +
                          "&To=" + urlencode(TWILIO_TO) +
                          "&Body=" + urlencode(body);

        https.begin(clientSecure, url);
        https.setAuthorization(TWILIO_SID, TWILIO_AUTH_TOKEN);
        https.addHeader("Content-Type", "application/x-www-form-urlencoded");

        ret = https.POST(postData);

        Serial.println("Ret = ");
        Serial.println(ret);

        https.end();
    }

    return ret;
}

/**
 * @brief Reconnects to MQTT broker if disconnected.
 *
 * Subscribes to required topics after connecting.
 */
void reconnect() 
{
    while (!client.connected()) 
    {
        if (client.connect(CLIENT_ID)) 
        {
            client.subscribe("Lights");
            client.subscribe("Servo_Motor");
            client.subscribe("Neopixel");
        }
        delay(2000);
    }
}

/**
 * @brief Initializes LCD with static headings for Lights and Servo.
 */
static void vidLcdConstantContent() 
{
    Screen.clear();
    Screen.setCursor(0, 1);
    Screen.print("Lights: ---");
    Screen.setCursor(0, 2);
    Screen.print("Servo: ---");
}

/**
 * @brief MQTT callback for handling incoming messages.
 *
 * Handles three types of topics:
 * - "Lights": updates LED state and LCD
 * - "Servo_Motor": updates servo angle and LCD
 * - "Neopixel": updates NeoPixel colors
 *
 * @param topic Incoming topic string
 * @param payload Message payload
 * @param length Payload length
 */
void callback(char* topic, uint8_t* payload, uint32_t length) 
{
    std::string data = "";
    std::string strRecievedTopic = topic;

    for (uint32_t i = 0; i < length; i++)
    {    
        data += (char)payload[i];
    }

    if (strRecievedTopic == "Lights") 
    {
        digitalWrite(LED, (data == "ON"));
        strCurrentLightsState = data + " ";

        if (xSemaphoreTake(LCD_RESOURCE_SEMAPHORE, portMAX_DELAY)) 
        {
            Screen.setCursor(8, 1);
            Screen.print(strCurrentLightsState.c_str());
            xSemaphoreGive(LCD_RESOURCE_SEMAPHORE);
        }
    }

    if (strRecievedTopic == "Servo_Motor") 
    {
        Servo_Motor.write(std::stoi(data));
        strCurrentServoRotation = data + " ";

        if (xSemaphoreTake(LCD_RESOURCE_SEMAPHORE, portMAX_DELAY)) 
        {
            Screen.setCursor(7, 2);
            Screen.print(strCurrentServoRotation.c_str());
            xSemaphoreGive(LCD_RESOURCE_SEMAPHORE);
        }
    }

    if (strRecievedTopic == "Neopixel") 
    {
        int RGB_DATA[3] = {};
        ParseRGB(data, RGB_DATA);
        fill_solid(ArrayofLeds, NUM_LEDS, CRGB(RGB_DATA[0], RGB_DATA[1], RGB_DATA[2]));
        FastLED.show();
    }
}

/**
 * @brief FreeRTOS task for reading sensors and sending alerts.
 *
 * Periodically reads temperature and humidity, updates LCD and MQTT,
 * and sends WhatsApp alerts if thresholds are exceeded.
 *
 * @param parameter Task argument (unused)
 */
void Sensor_Task(void * parameter) 
{    
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t systemPeriod = 500 / portTICK_PERIOD_MS;

    float f32OldTempValue = 0;
    float f32OldHumValue = 0;
    int int32MessageStatus = -1;
    char acharTempHum[30] = {};
    char acharMQTTMessage[30] = {};
    static bool boolAlertSent = false;

    while (1) 
    {
        f32CurrentTempValue = DHT_22_Sensor.readTemperature();
        f32CurrentHumValue = DHT_22_Sensor.readHumidity();

        if ((f32CurrentTempValue != f32OldTempValue) || (f32CurrentHumValue != f32OldHumValue))
        {
            if(xSemaphoreTake(LCD_RESOURCE_SEMAPHORE, portMAX_DELAY))
            {
                snprintf(acharTempHum, sizeof(acharTempHum), "T:%0.2fC  H:%0.2f%% ", f32CurrentTempValue, f32CurrentHumValue);
                Screen.setCursor(0, 0);
                Screen.print(acharTempHum);
                xSemaphoreGive(LCD_RESOURCE_SEMAPHORE);
            }

            snprintf(acharMQTTMessage, sizeof(acharMQTTMessage), "%0.2f,%0.2f", f32CurrentTempValue, f32CurrentHumValue);
            vidSendMQTTMessage(client, TEMPHUM_TOPIC, acharMQTTMessage);

            f32OldTempValue = f32CurrentTempValue;
            f32OldHumValue = f32CurrentHumValue;

            if ((f32CurrentTempValue > TEMP_THRESHOLD || f32CurrentHumValue > HUM_THRESHOLD) && !boolAlertSent) 
            {
                char buffer[200];
                snprintf(buffer, sizeof(buffer),
                         "ALERT!\nTemp: %.2fC\nHumidity: %.2f%%\nLights: %s\nServo: %s",
                         f32CurrentTempValue, f32CurrentHumValue,
                         strCurrentLightsState.c_str(), strCurrentServoRotation.c_str());

                std::string msg = buffer;
                int32MessageStatus = int32SendWhatsappMessageTwilio(msg.c_str());

                if (xSemaphoreTake(LCD_RESOURCE_SEMAPHORE, portMAX_DELAY))
                {
                    Screen.setCursor(0, 3);
                    Screen.print((int32MessageStatus >= 0) ? "Message Sent  " : "Message Failed");
                    delay(1500);
                    Screen.setCursor(0, 3);
                    Screen.print("                    ");
                    xSemaphoreGive(LCD_RESOURCE_SEMAPHORE);
                }

                boolAlertSent = (int32MessageStatus >= 0);
            }

            if (f32CurrentTempValue <= TEMP_THRESHOLD && f32CurrentHumValue <= HUM_THRESHOLD) 
            {
                boolAlertSent = false;
            }
        }

        vTaskDelayUntil(&xLastWakeTime, systemPeriod);
    }
}

/**
 * @brief FreeRTOS task for handling MQTT communication.
 *
 * Periodically checks connection and handles incoming messages.
 *
 * @param parameter Task argument (unused)
 */
void MQTT_Task(void * parameter) 
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t systemPeriod = 10 / portTICK_PERIOD_MS;

    while (1) 
    {
        if (!client.connected())
        {
            reconnect();
        }
        client.loop();
        vTaskDelayUntil(&xLastWakeTime, systemPeriod);
    }
}

/**
 * @brief Arduino setup function.
 *
 * Initializes all peripherals and creates FreeRTOS tasks.
 */
void setup() 
{
    Serial.begin(SERIAL_BAUD_RATE);

    DHT_22_Sensor.begin();
    LCD_RESOURCE_SEMAPHORE = xSemaphoreCreateMutex();

    vidLEDInitialization();
    vidServoInitialization(Servo_Motor, SERVO_PIN, SERVO_MIN, SERVO_MAX);
    vidNEOPIXELInitialization(ArrayofLeds, NUM_LEDS);
    vidLcdInitialization(Screen);
    vidWiFiInitialization(SSID, PASSWORD);
    vidMQTTLInitialization(client, MQTT_SERVER, PORT, callback);

    vidLcdConstantContent();

    xTaskCreatePinnedToCore(Sensor_Task, "Sensor Task", SENSOR_TASK_STACK_SIZE, NULL, 1, &SensorTaskHandler, ESP32_FIRST_CORE);
    xTaskCreatePinnedToCore(MQTT_Task, "MQTT Task", MQTT_TASK_STACK_SIZE, NULL, 1, &MqttTaskHandler, ESP32_SECONED_CORE);
}

/**
 * @brief Arduino loop function (unused).
 */
void loop() {}
