#include <Arduino.h>
#include <TCS3200.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include "hooks/actor.h"

#include "functions/read_color.h"
#include "hooks/sensor.h"
#include "functions/rfid_read.h"

#define servo_pin 13
#define mq2_pin 34
#define dht_pin 4
#define fire_sensor_pin 15
#define alert_pin 2
#define error_led_pin 16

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
Actor alert_output;
Actor error_led;

unsigned long tempo_servo = 0;
bool servo_aberto = false;

void verificarAlerta(int fogo)
{
  if (fogo == 1)
  {
    alert_output.high();
    delay(100);
    alert_output.low();
    delay(100);
  }
  else
  {
    alert_output.low();
  }
}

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
  alert_output.begin(alert_pin);
  error_led.begin(error_led_pin);

  SPI.begin(CUSTOM_SCK, CUSTOM_MISO, CUSTOM_MOSI, SS_PIN);
  rfid.PCD_Init();
  servo.write(0);
}

void loop()
{
  const int air_quality = mq2_sensor.analog();
  const int fire = (1 - fire_sensor.digital());
  const int temperature = (int)(round(dht.readTemperature()));
  const int humidity = (int)(round(dht.readHumidity()));

  verificarAlerta(fire);

  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial())
  {
    bool cartao_valido = read_card(rfid);

    if (cartao_valido)
    {
      Serial.println("[RFID] Cartao valido detectado. Acesso permitido.");
      alert_output.high();
      delay(100);
      alert_output.low();
      delay(100);
      alert_output.high();
      delay(100);
      alert_output.low();

      servo.write(90);
      servo_aberto = true;
      tempo_servo = millis();
      delay(1500);
    }
    else
    {
      Serial.println("[RFID][AVISO] Tentativa de acesso com cartao nao registado!");

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Acesso Negado!");
      lcd.setCursor(0, 1);
      lcd.print("Tag nao regist.");

      error_led.high();
      delay(200);
      error_led.low();
      delay(200);
      error_led.high();
      delay(200);
      error_led.low();
      delay(1000);
    }

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  if (servo_aberto && (millis() - tempo_servo >= 3000))
  {
    servo.write(0);
    alert_output.high();
    delay(200);
    alert_output.low();
    delay(200);
    alert_output.high();
    delay(200);
    alert_output.low();
    servo_aberto = false;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.printf("T:%iC U:%i%% A:%i", temperature, humidity, air_quality);

  lcd.setCursor(0, 1);
  if (fire == 1)
  {
    lcd.print("!FOGO DETECTADO!");
  }
  else if (servo_aberto)
  {
    lcd.print("Acess: permitido");
  }
  else
  {
    lcd.print("Aproxime o card");
  }

  delay(500);
}
