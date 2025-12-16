#ifndef SKINS_H
#define SKINS_H

#include <Arduino.h>
#include <TFT_eSPI.h>

struct Skin {
    const char* name;
    
    // Colores principales
    uint16_t headColor;
    uint16_t bodyColor;
    uint16_t foodColor;
    uint16_t backgroundColor;
    
    // Estilos
    bool roundedHead;
    bool roundedBody;
    int headRadius;
    int bodyRadius;
    
    // Efectos
    bool hasEyes;
    bool hasPattern;
    uint16_t patternColor;
    
    // Sonido
    int eatSoundFrequency;
    int crashSoundFrequency;
};

class SkinManager {
private:
    static const int MAX_SKINS = 5;
    Skin skins[MAX_SKINS];
    int skinCount;
    int currentSkinIndex;
    
public:
    SkinManager();
    void loadDefaultSkins();
    const Skin& getCurrentSkin() const;
    void nextSkin();
    void prevSkin();
    void setSkin(int index);
    int getSkinCount() const;
    int getCurrentSkinIndex() const { return currentSkinIndex; }
};

#endif