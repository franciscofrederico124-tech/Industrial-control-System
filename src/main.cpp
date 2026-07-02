#include <Arduino.h>
#include <TCS3200.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#include "functions/read_color.h"
#include "hooks/sensor.h"
#include "functions/rfid_read.h"

#define servo_pin 13
#define mq2_pin 34
#define dht_pin 4
#define fire_sensor_pin 15

#define dht_type DHT11

#define CUSTOM_MISO 25
#define CUSTOM_MOSI 26
#define CUSTOM_SCK 27

#define RST_PIN 32
#define SS_PIN 33

MFRC522 rfid(SS_PIN, RST_PIN);
Servo servo;
DHT dht(dht_pin, dht_type);
LiquidCrystal_I2C lcd(0x27, 16, 2);

Sensor mq2_sensor;
Sensor fire_sensor;

unsigned long tempo_servo = 0;
bool servo_aberto = false;

void setup()
{
  dht.begin();
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  analogReadResolution(10);
  servo.attach(servo_pin);
  mq2_sensor.begin(mq2_pin);
  fire_sensor.begin(fire_sensor_pin);

  SPI.begin(CUSTOM_SCK, CUSTOM_MISO, CUSTOM_MOSI, SS_PIN);
  rfid.PCD_Init();
  servo.write(0);
}

void loop()
{
  const int air_quality = mq2_sensor.analog();
  const int fire = fire_sensor.digital();
  const int temperature = (int)(round(dht.readTemperature()));
  const int humidity = (int)(round(dht.readHumidity()));
  

  bool cartao_valido = read_card(rfid);

  if (cartao_valido)
  {
    servo.write(90);
    servo_aberto = true;
    tempo_servo = millis();
  }

  if (servo_aberto && (millis() - tempo_servo >= 3000))
  {
    servo.write(0);
    servo_aberto = false;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.printf("T:%iC U:%i%% A:%i", temperature, humidity, air_quality);

  lcd.setCursor(0, 1);
  if (servo_aberto)
  {
    lcd.print("Acess: permitido");
  }
  else
  {
    lcd.print("Aproxime o card");
  }

  delay(500);
}
