/*
 * Project: Smart Irrigation System
 * Author: Jhonatan Felipe de Oliveira Rosa
 * Institution: UTFPR
 * Version: 1.0 - Academic Version
 *
 * Reconstructed from the original academic paper.
 * Original control logic preserved.
 *
 * Note: LCD pin assignments must be verified.
 */

#include <LiquidCrystal.h>

// Configuração provisória dos pinos do LCD
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Variáveis do programa
const int pinoSensor = A0;
const int pinoValvula = 10;

// Limite de umidade do solo
const int limiarSeco = 70;

// Tempo de rega em segundos
const int tempoRega = 20;

int umidadeSolo = 0;

void setup() {

    pinMode(pinoValvula, OUTPUT);

    // Desliga a válvula
    digitalWrite(pinoValvula, LOW);

    // Define o tamanho do Display LCD
    lcd.begin(16, 2);

    // Exibe a mensagem inicial
    lcd.print(" Auto Regador");

    Serial.begin(9600);
}

void loop() {

    // Mede a umidade a cada segundo,
    // durante cinco leituras consecutivas
    for (int i = 0; i < 5; i++) {

        // Posiciona o cursor na segunda linha
        lcd.setCursor(0, 1);

        // Exibe a mensagem no LCD
        lcd.print("Umidade: ");

        // Faz a leitura do sensor de umidade
        umidadeSolo = analogRead(pinoSensor);

        // Converte a leitura para a escala original de 0 a 80
        umidadeSolo = map(umidadeSolo, 1023, 0, 0, 80);

        // Exibe a umidade no LCD
        lcd.print(umidadeSolo);
        lcd.print(" % ");

        // Espera um segundo
        delay(1000);
    }

    if (umidadeSolo < limiarSeco) {

        // Posiciona o cursor na segunda linha
        lcd.setCursor(0, 1);

        // Exibe o status da irrigação
        lcd.print(" Regando ");

        // Liga a válvula
        digitalWrite(pinoValvula, HIGH);

        // Aguarda o tempo de irrigação
        delay(tempoRega * 1000);

        // Desliga a válvula
        digitalWrite(pinoValvula, LOW);

    } else {

        // Posiciona o cursor na segunda linha
        lcd.setCursor(0, 1);

        // Exibe o status do solo
        lcd.print("Solo Encharcado ");

        // Aguarda três segundos
        delay(3000);
    }
}
