#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED screen size
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pins
const int pirPin = 27;

const int redPin = 33;
const int bluePin = 25;

#define DHTPIN 26
#define DHTTYPE DHT11

const int ldrPin = 34;

// Create DHT sensor
DHT dht(DHTPIN, DHTTYPE);

// Room occupancy
bool occupied = false;

unsigned long lastMotionTime = 0;
const unsigned long vacancyTimeout = 30000;

// Sensor readings
float temperature = 0;
float humidity = 0;
int lightValue = 0;

// Room conditions
String lightStatus;
String temperatureStatus;

// Settings
const int darkThreshold = 2100;
const int coldTemp = 21;
const int hotTemp = 26;

// Smart light status
bool smartLightOn = false;

// Function declarations
void checkOccupancy();
void readSensors();
void determineConditions();
void controlSmartLight();
void updateDisplay();
void printSerialData();

void setup()
{
  Serial.begin(115200);

  // Set up sensors
  pinMode(pirPin, INPUT);
  dht.begin();

  // Set up RGB LED
  pinMode(redPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Start with the LED off
  digitalWrite(redPin, LOW);
  digitalWrite(bluePin, LOW);

  // OLED uses SDA on 14 and SCL on 13
  Wire.begin(14, 13);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED failed to start");

    while (true)
    {
    }
  }

  // Startup message
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.println("Smart Room System");
  display.println("----------------");
  display.println("System Starting...");

  display.display();

  delay(2000);

  Serial.println("Smart Room System Started");
}

void loop()
{
  // Check for motion and room occupancy
  checkOccupancy();

  // Read sensors every 2 seconds
  static unsigned long lastSensorRead = 0;

  if (millis() - lastSensorRead > 2000)
  {
    lastSensorRead = millis();

    readSensors();
    determineConditions();
    controlSmartLight();
    updateDisplay();
    printSerialData();
  }

  delay(100);
}

// Check PIR sensor and determine room occupancy
void checkOccupancy()
{
  int motion = digitalRead(pirPin);

  if (motion == HIGH)
  {
    lastMotionTime = millis();

    if (!occupied)
    {
      occupied = true;
      Serial.println("Room Occupied");
    }
  }

  // Mark room as empty after 30 seconds without motion
  if (occupied && (millis() - lastMotionTime > vacancyTimeout))
  {
    occupied = false;
    Serial.println("Room Unoccupied");
  }
}

// Read temperature, humidity, and light level
void readSensors()
{
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  lightValue = analogRead(ldrPin);

  // Check if DHT11 gave a valid reading
  if (isnan(temperature) || isnan(humidity))
  {
    Serial.println("DHT11 Failed");
    return;
  }
}

// Determine whether the room is dark and the temperature condition
void determineConditions()
{
  // Determine light condition
  if (lightValue < darkThreshold)
  {
    lightStatus = "Dark";
  }
  else
  {
    lightStatus = "Bright";
  }

  // Determine temperature condition
  if (temperature < coldTemp)
  {
    temperatureStatus = "Too Cold";
  }
  else if (temperature > hotTemp)
  {
    temperatureStatus = "Too Hot";
  }
  else
  {
    temperatureStatus = "Comfortable";
  }
}

// Control the RGB LED based on occupancy, lighting, and temperature
void controlSmartLight()
{
  // Turn the smart light on only when the room is occupied and dark
  if (occupied && lightValue < darkThreshold)
  {
    smartLightOn = true;

    // Red means temperature is uncomfortable
    if (temperature < coldTemp || temperature > hotTemp)
    {
      digitalWrite(redPin, HIGH);
      digitalWrite(bluePin, LOW);

      Serial.println("Smart Light: RED");
    }

    // Blue means temperature is comfortable
    else
    {
      digitalWrite(redPin, LOW);
      digitalWrite(bluePin, HIGH);

      Serial.println("Smart Light: BLUE");
    }
  }

  else
  {
    smartLightOn = false;

    // Turn the light off if the room is empty
    // or there is enough natural light
    digitalWrite(redPin, LOW);
    digitalWrite(bluePin, LOW);

    Serial.println("Smart Light: OFF");
  }
}

// Update OLED display
void updateDisplay()
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.print("Room: ");

  if (occupied)
  {
    display.println("Occupied");
  }
  else
  {
    display.println("Empty");
  }

  display.print("Temp: ");
  display.print(temperature, 1);
  display.println(" C");

  display.print("Humidity: ");
  display.print(humidity, 0);
  display.println("%");

  display.print("Light: ");
  display.println(lightStatus);

  display.print("Temp Status: ");

  if (temperature < coldTemp)
  {
    display.println("Cold");
  }
  else if (temperature > hotTemp)
  {
    display.println("Hot");
  }
  else
  {
    display.println("Good");
  }

  display.print("Smart Light: ");

  if (smartLightOn)
  {
    if (temperature < coldTemp || temperature > hotTemp)
    {
      display.println("RED");
    }
    else
    {
      display.println("BLUE");
    }
  }
  else
  {
    display.println("OFF");
  }

  display.display();
}

// Print sensor readings to Serial Monitor
void printSerialData()
{
  Serial.println("----------------");

  Serial.print("Occupancy: ");

  if (occupied)
  {
    Serial.println("Occupied");
  }
  else
  {
    Serial.println("Empty");
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Light Value: ");
  Serial.println(lightValue);

  Serial.print("Light Status: ");
  Serial.println(lightStatus);

  Serial.print("Temperature Status: ");
  Serial.println(temperatureStatus);

  Serial.println("----------------");
}