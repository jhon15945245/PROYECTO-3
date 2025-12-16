#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

enum GameAction { 
    ACTION_NONE, 
    BTN_UP, 
    BTN_DOWN, 
    BTN_LEFT, 
    BTN_RIGHT, 
    BTN_OK 
};

class InputHandler {
private:
    int adcPin;
    int okPin;
    GameAction lastAction;

public:
    InputHandler(int adcInputPin, int okButtonPin);
    void begin();
    GameAction getCommand();
};

#endif


