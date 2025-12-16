

#include "Input.h"

InputHandler::InputHandler(int adcInputPin, int okButtonPin) {
    adcPin = adcInputPin;
    okPin  = okButtonPin;
    lastAction = ACTION_NONE;
}

void InputHandler::begin() {
    pinMode(adcPin, INPUT);
    pinMode(okPin, INPUT_PULLUP);  // OK con pullup interno
}

GameAction InputHandler::getCommand() {
    GameAction current = ACTION_NONE;

    // ===== BOTÓN OK DIGITAL (PRIORIDAD) =====
    if (digitalRead(okPin) == LOW) {   // Presionado
        current = BTN_OK;
    } 
    else {
        // ===== TECLADO POR ADC =====
        int adcVal = analogRead(adcPin);

        if (adcVal < 100) {
            current = BTN_LEFT;
        }
        else if (adcVal >= 700 && adcVal <= 900) {
            current = BTN_UP;
        }
        else if (adcVal >= 1600 && adcVal <= 1800) {
            current = BTN_DOWN;
        }
        else if (adcVal >= 2400 && adcVal <= 2900) {
            current = BTN_RIGHT;
        }
    }

    // ===== FILTRO POR FLANCO =====
    if (current == lastAction) {
        return ACTION_NONE;
    }

    lastAction = current;
    return current;
}