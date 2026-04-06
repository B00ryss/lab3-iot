#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_BMP085.h>

const int ledPin = 2;
Adafruit_BMP085 bmp;
bool sensorOK = false; // Flaga pomocnicza

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  // Inicjalizacja magistrali I2C (standardowe piny dla ESP32 to 21 SDA, 22 SCL)
  Wire.begin(21, 22);

  // Próba uruchomienia sensora
  if (!bmp.begin()) {
    Serial.println("Błąd: Nie znaleziono sensora BMP180!");
    sensorOK = false;
  } else {
    Serial.println("Sensor BMP180 zainicjowany poprawnie.");
    sensorOK = true;
  }
}

void loop() {
  // --- Logika diody LED ---
  digitalWrite(ledPin, HIGH);
  Serial.printf("LED ON  | time: %lu ms\n", millis());
  
  // --- Odczyt Sensora ---
  if (sensorOK) {
    float temp = bmp.readTemperature();
    int32_t pres = bmp.readPressure();
    Serial.printf("[SENSOR] Temperatura: %.2f *C | Cisnienie: %d Pa\n", temp, pres);
  } else {
    Serial.println("[SENSOR] Brak danych (sensor rozlaczony)");
  }

  delay(1000);

  digitalWrite(ledPin, LOW);
  Serial.printf("LED OFF | time: %lu ms\n", millis());
  delay(1000);
}