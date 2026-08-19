/*============================================================================
 *============================================================================
 *
 *  LINKY 
 * 
 *  Affiche sur la console les informations reçues du compteurs LINKY
 * 
 *============================================================================
 *============================================================================*/

#include <Arduino.h>

// UART2 de l'ESP32
// RX = GPIO16 par défaut sur beaucoup de cartes ESP32
// TX n'est pas utilisé
#define LINKY_RX 16
#define LINKY_TX 17

// Vitesse TIC Linky en mode historique
#define LINKY_BAUD 1200

HardwareSerial LinkySerial(2);

void setup()
{
    // Console USB/série vers le PC
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("=================================");
    Serial.println("  ESP32 - Lecture TIC Linky");
    Serial.println("=================================");
    Serial.println();

    // UART2 utilisée pour le Linky
    LinkySerial.begin(
        LINKY_BAUD,
        SERIAL_7E1,       // 7 bits, parité paire, 1 stop
        LINKY_RX,
        LINKY_TX
    );

    Serial.println("Attente des trames Linky...");
    Serial.println();
}

void loop()
{
    while (LinkySerial.available())
    {
        char c = LinkySerial.read();

        Serial.write(c);
    }
}
