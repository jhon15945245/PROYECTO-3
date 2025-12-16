#include "skins.h"

SkinManager::SkinManager() : currentSkinIndex(0), skinCount(0) {
    loadDefaultSkins();
}

void SkinManager::loadDefaultSkins() {
    // Skin 0: Clásica
    skins[0] = {
        "Classic",
        TFT_GREENYELLOW,
        TFT_GREEN,
        TFT_RED,
        TFT_DARKGREY,
        true,
        true,
        8,
        6,
        true,
        false,
        TFT_WHITE,
        1000,
        150
    };
    
    // Skin 1: Neon
    skins[1] = {
        "Neon",
        TFT_CYAN,
        TFT_MAGENTA,
        TFT_YELLOW,
        TFT_BLACK,
        false,
        false,
        0,
        0,
        false,
        true,
        TFT_WHITE,
        1200,
        200
    };
    
    // Skin 2: Retro
    skins[2] = {
        "Retro",
        TFT_DARKGREEN,
        TFT_GREEN,
        TFT_ORANGE,
        TFT_NAVY,
        false,
        false,
        0,
        0,
        true,
        false,
        TFT_WHITE,
        800,
        100
    };
    
    // Skin 3: Arcoíris
    skins[3] = {
        "Rainbow",
        TFT_RED,
        TFT_ORANGE,
        TFT_PURPLE,
        TFT_BLACK,
        true,
        true,
        10,
        8,
        false,
        false,
        TFT_WHITE,
        1500,
        300
    };
    
    // Skin 4: Fantasía
    skins[4] = {
        "Fantasy",
        TFT_PURPLE,
        TFT_PINK,
        TFT_GOLD,
        TFT_DARKCYAN,
        true,
        true,
        12,
        10,
        true,
        true,
        TFT_SILVER,
        1100,
        180
    };
    
    skinCount = 5;
}

const Skin& SkinManager::getCurrentSkin() const {
    return skins[currentSkinIndex];
}

void SkinManager::nextSkin() {
    currentSkinIndex = (currentSkinIndex + 1) % skinCount;
}

void SkinManager::prevSkin() {
    currentSkinIndex = (currentSkinIndex - 1 + skinCount) % skinCount;
}

void SkinManager::setSkin(int index) {
    if (index >= 0 && index < skinCount) {
        currentSkinIndex = index;
    }
}

int SkinManager::getSkinCount() const {
    return skinCount;
}