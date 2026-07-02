#pragma once
#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>
#include <LiquidCrystal_I2C.h>
#include "hooks/global.h"

extern LiquidCrystal_I2C lcd;

bool read_card(MFRC522 &leitorRfid)
{
    if (!leitorRfid.PICC_IsNewCardPresent())
    {
        return false;
    }

    if (!leitorRfid.PICC_ReadCardSerial())
    {
        return false;
    }

    String rfid_id = "";

    for (byte i = 0; i < leitorRfid.uid.size; i++)
    {
        if (leitorRfid.uid.uidByte[i] < 0x10)
        {
            rfid_id += "0";
        }
        rfid_id += String(leitorRfid.uid.uidByte[i], HEX);
    }

    rfid_id.trim();
    rfid_id.toUpperCase();
    printf("ID da Tag RFID: %s\n", rfid_id.c_str());

    bool permition = false;
    int tamanho_array = sizeof(UID) / sizeof(UID[0]);

    for (int i = 0; i < tamanho_array; i++)
    {
        String uid_cadastrado = String(UID[i]);

        uid_cadastrado.replace(" ", "");
        uid_cadastrado.trim();
        uid_cadastrado.toUpperCase();

        if (rfid_id == uid_cadastrado)
        {
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Acesso permitido!");
            permition = true;
            break;
        }
    }

    leitorRfid.PICC_HaltA();

    return permition;
}
