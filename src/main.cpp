#include <Arduino.h>
#include <DHT.h>  

// Set up the DHT sensor 
DHT dht(D4, DHT11);

// LED pins
#define LED_RED1 D1
#define LED_RED2 D2

float temperature;
float humidity;
int counter = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
  dht.begin(); 

  // ตั้งค่า LED เป็น OUTPUT
  pinMode(LED_RED1, OUTPUT);
  pinMode(LED_RED2, OUTPUT);
}

void loop() {
  temperature = dht.readTemperature();
  humidity    = dht.readHumidity();

  Serial.println("Data: " + String(counter));

  // Print temperature (Celsius)
  Serial.print("Temperature:\t");
  Serial.print(temperature);
  Serial.println(" C");

  // Print humidity
  Serial.println("Humidity:\t" + String(humidity) + " %");

  // ===== Condition & Logic =====
  if (temperature <= 30) {
    // สถานะปกติ
    digitalWrite(LED_RED1, HIGH);
    digitalWrite(LED_RED2, LOW);
  } else {
    // สถานะแจ้งเตือน
    digitalWrite(LED_RED1, LOW);
    digitalWrite(LED_RED2, HIGH);
    Serial.println("WARNING: High Temp!");
  }

  Serial.println("--------------------");
  counter++;
  delay(2000);
}