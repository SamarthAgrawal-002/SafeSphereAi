/* Safe Sphere- AI for Social Good
Safety device for Women and Children
Team Members: Samarth Agrawal, Divesh Raj, Arindam Roy
*/
// Sck of OLED is connected to D1 or GPIO 5 & SDA of OLED is connected to D2 or GPIO 4-- to be changed

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

//Adafruit_SSD1306 display(-1);

#include <TinyGPS++.h>
#include <HardwareSerial.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels
// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
#define GPS_TX_PIN 19  // TX pin of GPS module connected to pin 19 (UART2 RX) of ESP32
#define GPS_RX_PIN 18  // RX pin of GPS module connected to pin 18 (UART2 TX) of ESP32
#define GSM_TX_PIN 17  // TX pin of GSM module connected to pin 17 (UART1 RX) of ESP32
#define GSM_RX_PIN 16  // RX pin of GSM module connected to pin 16 (UART1 TX) of ESP32

// Define the structure for storing relative information
struct Relative {
  String name;
  String phoneNumber;
  float lat;
  float lng;
};

// Define an array to store relative information
Relative relatives[] = {
  { "Surya Pratap", "+919608366479", 25.27, 83.01 },  // Replace with actual relative information
  { "Samarth", "+917481078588", 18.45, 99.89 },  // Replace with actual relative information
  // Add more relatives as needed
};

const char* ssid = "Samarth PS";
const char* password = "12345678";
const char* recipientNumber = "+917481078588";  // Change to your recipient's phone number
float avgLat = 0.0;
float avgLng = 0.0;
int locationCount = 0;

TinyGPSPlus gps;              // Create a TinyGPS++ object



void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
  Serial.begin(9600);                                         // Initialize serial communication with the PC
  Serial2.begin(9600, SERIAL_8N1, GSM_RX_PIN, GSM_TX_PIN);  // Initialize UART2 for GSM communication

  Serial2.println("AT+CMGF=1");  // Set SMS mode to text mode
  delay(1000);
  // Command to set SIM900 to answer calls automatically
  Serial2.print("AT+AUTO=1\r\n");
  delay(1000);
  
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}
//**to make wifi connections

// to send the sms
void sendSMS(String message) {
  Serial2.println("AT+CMGF=1");  // Set SMS mode to text mode
  delay(1000);
  Serial2.println("AT+CMGS=\"" + String(recipientNumber) + "\"");  // Set recipient phone number
  delay(1000);
  Serial2.println(message);  // Send message content
  delay(1000);
  Serial2.write(26);  // Send CTRL+Z character to indicate end of message
  delay(5000);          // Wait for a moment before sending the next message (if any)
}
void mapLink(float lat=25.27, float lng=83.08)
{
  String googleMapsLink = "https://www.google.com/maps?q=" + String(lat) + "," + String(lng);
  sendSMS(googleMapsLink);
}
//****autocall receive
void autoCallReceive() {

  // Check if there's any data available on SIM900
  if (Serial2.available()) {
    // Read the data from SIM900
    String response = Serial2.readStringUntil('\n');
    // Print the received data to Serial Monitor
    Serial2.println(response);

    // Check if the response indicates an incoming call
    if (response.indexOf("RING") != -1) {
      // Answer the call
      Serial2.println("ATA");
      delay(1000);  // Allow time to establish the call
    }
  }
}

// to automatically initiate the call
void makeCall(const char* phoneNumber) {
  // Send AT command to make a voice call
  Serial2.print("ATD");
  Serial2.print(phoneNumber);
  Serial2.println(";");
  delay(1000);  // Give time for the call to connect (adjust this delay as needed)
}
//** to get the traffic using api
String getTrafficInfo(float lat = 25.27, float lng = 83.01) {
  HTTPClient http;
  String apiKey = "WKZOe0SjLSrEIF38t5O3yTzkgOo8VX0b";  // Replace with your TomTom API key
  String url = "https://api.tomtom.com/traffic/services/4/flowSegmentData/absolute/10/json?point=" + String(lat, 6) + "," + String(lng, 6) + "&key=" + apiKey;
  http.begin(url);
  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload);
    JsonObject root = doc.as<JsonObject>();
    // Assuming the API returns traffic information in a certain format, adjust this part accordingly
    // For example, you might need to parse the JSON to extract traffic status
    String trafficInfo = "Heavy";  // Example - replace this with actual traffic information
    return trafficInfo;
  } else {
    Serial.println("Failed to fetch traffic information");
    return "Unknown";
  }
  http.end();
}
//****to get the realtime traffic
void trafficDetails() {
  String trafficInfo = getTrafficInfo(25.27, 83.01);

  // Send SMS
  sendSMS("Traffic Info: " + trafficInfo);

  delay(30000);  // Wait for 30 seconds before checking traffic again
}





//** to calculate average location over the last 2 hours

void updateAverageLocation(float latitudes[], float longitudes[], int numLocations) {
  // Reset average latitude and longitude
  avgLat = 0.0;
  avgLng = 0.0;
  // Calculate the sum of latitude and longitude coordinates
  for (int i = 0; i < numLocations; i++) {
    avgLat += latitudes[i];
    avgLng += longitudes[i];
  }
  // Calculate the average latitude and longitude
  avgLat /= numLocations;
  avgLng /= numLocations;
  // Update location count
  locationCount = numLocations;
}




//** to get weather forecast
String getWeatherInfo(float lat = 25.27, float lng = 83.01) {
  // Construct the URL for the OpenWeatherMap API request
  String url = "http://api.openweathermap.org/data/2.5/weather?lat=" + String(lat) + "&lon=" + String(lng) + "&appid=" + "af64f003fe8ba5bb8e7206f8ec458756";

  // Send HTTP GET request to OpenWeatherMap API
  HTTPClient http;
  http.begin(url);
  int httpCode = http.GET();

  // If the request was successful (HTTP 200)
  if (httpCode == HTTP_CODE_OK) {
    // Parse the JSON response
    DynamicJsonDocument jsonBuffer(1024);
    DeserializationError error = deserializeJson(jsonBuffer, http.getString());

    // Check if parsing was successful
    if (!error) {
      // Extract weather description from the JSON response
      String weatherDescription = jsonBuffer["weather"][0]["description"];

      return weatherDescription;
    } else {
      // Failed to parse JSON
      return "Failed to parse weather data";
    }
  } else {
    // Failed to fetch weather data
    return "Failed to fetch weather data";
  }
}

// * to check if the device is outside geofence
bool outsideGeofence(float currentLat = 40.27, float currentLng = 21.01, float geofenceLat = 25.27, float geofenceLng = 83.01, float geofenceRadius = 20) {
  // Calculate distance between current GPS coordinates and geofence center
  float distance = calculateDistance(currentLat, currentLng, geofenceLat, geofenceLng);

  // Check if the distance is greater than the geofence radius
  if (distance > geofenceRadius) {
    // Current location is outside the geofence
    return true;
  } else {
    // Current location is inside the geofence
    return false;
  }
}

// Function to calculate distance between two GPS coordinates (Haversine formula)
float calculateDistance(float lat1, float lng1, float lat2, float lng2) {
  // Radius of the Earth in kilometers
  const float R = 6371.0;

  // Convert latitude and longitude from degrees to radians
  float lat1_rad = radians(lat1);
  float lng1_rad = radians(lng1);
  float lat2_rad = radians(lat2);
  float lng2_rad = radians(lng2);

  // Calculate differences in latitude and longitude
  float dlat = lat2_rad - lat1_rad;
  float dlng = lng2_rad - lng1_rad;

  // Calculate distance using Haversine formula
  float a = pow(sin(dlat / 2), 2) + cos(lat1_rad) * cos(lat2_rad) * pow(sin(dlng / 2), 2);
  float c = 2 * atan2(sqrt(a), sqrt(1 - a));
  float distance = R * c;

  return distance;
}

//** to check battery status
float getBatteryVoltage() {
  // Read the battery voltage using an analog pin
  int sensorValue = analogRead(A0);  // Assuming the battery voltage is connected to analog pin A0
  // Convert the analog reading to voltage (assuming 3.3V reference voltage and a voltage divider)
  float voltage = sensorValue * (3.3 / 4096) * 2;  // Assuming a 2:1 voltage divider
  return voltage;
}

bool isBatteryLow(float minVoltage) {
  float batteryVoltage = getBatteryVoltage();
  if (batteryVoltage < minVoltage) {
    // Battery voltage is below the minimum threshold
    return true;
  } else {
    // Battery voltage is above the minimum threshold
    return false;
  }
}

void displayText(char message) {
  delay(2000);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println(message);
  display.display();
}
void loop() {
  
  // main logic to call other functions continuously
}
