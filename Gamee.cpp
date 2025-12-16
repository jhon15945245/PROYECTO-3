#include "Game.h"

SnakeGame::SnakeGame(TFT_eSPI* display, SoundManager* soundSystem) {
    tft = display;
    sound = soundSystem;
    lastSkinChange = 0;
    lastMoveTime = 0;
    needsRedraw = true;
    soundEnabled = true;
    score = 0;
    highScore = 0;
}

void SnakeGame::begin() {
    state = STATE_MENU;
    const Skin& skin = skinManager.getCurrentSkin();
    tft->fillScreen(skin.backgroundColor);
    drawMenu();
    
    // Sonido de inicio
    if (sound && soundEnabled) {
        sound->playStartGame();
    }
}

void SnakeGame::startGame() {
    snake.clear();
    snake.push_back({10, 10});
    snake.push_back({9, 10});
    snake.push_back({8, 10});

    currentDir = DIR_RIGHT;
    nextDir = DIR_RIGHT;
    lastMoveDir = DIR_RIGHT;
    score = 0;
    state = STATE_PLAYING;
    lastMoveTime = millis();

    spawnFood();

    const Skin& skin = skinManager.getCurrentSkin();
    tft->fillScreen(skin.backgroundColor);

    drawHead(snake[0].x, snake[0].y);
    for (size_t i = 1; i < snake.size(); i++) {
        drawBody(snake[i].x, snake[i].y);
    }
    drawFood(food.x, food.y);
    
    // Sonido de inicio de juego
    if (sound && soundEnabled) {
        sound->playStartGame();
    }
}

void SnakeGame::spawnFood() {
    bool valid = false;
    int attempts = 0;
    while (!valid && attempts < 100) {
        food.x = random(1, GRID_COLS - 1);
        food.y = random(1, GRID_ROWS - 1);
        valid = true;
        attempts++;

        for (auto &p : snake) {
            if (p.x == food.x && p.y == food.y) {
                valid = false;
                break;
            }
        }
    }
}

/* ===================== DIBUJO CON SKINS ===================== */

void SnakeGame::drawBody(int x, int y) {
    const Skin& skin = skinManager.getCurrentSkin();
    
    if (strcmp(skin.name, "Rainbow") == 0) {
        // Buscar índice del segmento
        for (size_t i = 0; i < snake.size(); i++) {
            if (snake[i].x == x && snake[i].y == y) {
                drawRainbowBody(x, y, i);
                return;
            }
        }
    }
    
    int px = x * CELL_SIZE;
    int py = y * CELL_SIZE;

    if (skin.roundedBody) {
        tft->fillRoundRect(
            px + 2,
            py + 2,
            CELL_SIZE - 4,
            CELL_SIZE - 4,
            skin.bodyRadius,
            skin.bodyColor
        );
        
        if (skin.hasPattern) {
            tft->drawRect(
                px + 4,
                py + 4,
                CELL_SIZE - 8,
                CELL_SIZE - 8,
                skin.patternColor
            );
        }
    } else {
        tft->fillRect(
            px + 1,
            py + 1,
            CELL_SIZE - 2,
            CELL_SIZE - 2,
            skin.bodyColor
        );
    }
}

void SnakeGame::drawRainbowBody(int x, int y, int segmentIndex) {
    int px = x * CELL_SIZE;
    int py = y * CELL_SIZE;
    
    uint16_t colors[] = {
        TFT_RED, 
        TFT_ORANGE, 
        TFT_YELLOW, 
        TFT_GREEN, 
        TFT_BLUE, 
        TFT_PURPLE,
        TFT_MAGENTA
    };
    
    static unsigned long colorOffset = 0;
    unsigned long currentTime = millis();
    if (currentTime - lastSkinChange > 100) {
        colorOffset = (colorOffset + 1) % 7;
        lastSkinChange = currentTime;
    }
    
    uint16_t color = colors[(segmentIndex + colorOffset) % 7];
    
    tft->fillRoundRect(
        px + 2,
        py + 2,
        CELL_SIZE - 4,
        CELL_SIZE - 4,
        8,
        color
    );
}

void SnakeGame::drawHead(int x, int y) {
    const Skin& skin = skinManager.getCurrentSkin();
    int px = x * CELL_SIZE;
    int py = y * CELL_SIZE;

    if (skin.roundedHead) {
        tft->fillRoundRect(
            px + 1,
            py + 1,
            CELL_SIZE - 2,
            CELL_SIZE - 2,
            skin.headRadius,
            skin.headColor
        );
    } else {
        tft->fillRect(
            px,
            py,
            CELL_SIZE,
            CELL_SIZE,
            skin.headColor
        );
    }

    if (skin.hasEyes) {
        int eyeOffsetX = 0, eyeOffsetY = 0;
        switch(currentDir) {
            case DIR_RIGHT: eyeOffsetX = 3; break;
            case DIR_LEFT:  eyeOffsetX = -3; break;
            case DIR_UP:    eyeOffsetY = -3; break;
            case DIR_DOWN:  eyeOffsetY = 3; break;
        }
        
        tft->fillCircle(px + 7 + eyeOffsetX, py + 7 + eyeOffsetY, 2, TFT_BLACK);
        tft->fillCircle(px + 13 + eyeOffsetX, py + 7 + eyeOffsetY, 2, TFT_BLACK);
    }
}

void SnakeGame::drawFood(int x, int y) {
    const Skin& skin = skinManager.getCurrentSkin();
    int px = x * CELL_SIZE;
    int py = y * CELL_SIZE;

    if (strcmp(skin.name, "Neon") == 0) {
        tft->fillCircle(px + CELL_SIZE/2, py + CELL_SIZE/2, 8, skin.foodColor);
        tft->fillCircle(px + CELL_SIZE/2, py + CELL_SIZE/2, 4, TFT_WHITE);
        
        for(int i = 0; i < 3; i++) {
            tft->drawCircle(px + CELL_SIZE/2, py + CELL_SIZE/2, 10 + i, skin.foodColor);
        }
    } else if (strcmp(skin.name, "Retro") == 0) {
        tft->fillRect(px + 4, py + 4, CELL_SIZE - 8, CELL_SIZE - 8, skin.foodColor);
        tft->drawRect(px + 2, py + 2, CELL_SIZE - 4, CELL_SIZE - 4, TFT_WHITE);
    } else {
        tft->fillCircle(px + CELL_SIZE/2, py + CELL_SIZE/2, 7, skin.foodColor);
        tft->fillCircle(px + CELL_SIZE/2 - 3, py + CELL_SIZE/2 - 3, 2, TFT_WHITE);
    }
}

/* ===================== UI ===================== */

void SnakeGame::drawMenu() {
    const Skin& skin = skinManager.getCurrentSkin();
    tft->fillScreen(skin.backgroundColor);
    
    tft->setTextDatum(MC_DATUM);
    
    // Título con color de cabeza
    tft->setTextColor(skin.headColor, skin.backgroundColor);
    tft->drawString("SNAKE GAME", SCREEN_W / 2, SCREEN_H / 2 - 80, 6);
    
    // High Score
    tft->setTextColor(TFT_GOLD, skin.backgroundColor);
    tft->drawString("High Score: " + String(highScore), SCREEN_W / 2, SCREEN_H / 2 - 20, 2);
    
    // Opciones
    tft->setTextColor(TFT_WHITE, skin.backgroundColor);
    tft->drawString("Press OK to Start", SCREEN_W / 2, SCREEN_H / 2 + 20, 2);
    tft->drawString("LEFT: Skins   RIGHT: Sound", SCREEN_W / 2, SCREEN_H / 2 + 50, 2);
    
    // Estado del sonido
    tft->setTextColor(soundEnabled ? TFT_GREEN : TFT_RED, skin.backgroundColor);
    tft->drawString("Sound: " + String(soundEnabled ? "ON" : "OFF"), SCREEN_W / 2, SCREEN_H / 2 + 80, 2);
    
    // Mostrar skin actual
    tft->setTextColor(skin.bodyColor, skin.backgroundColor);
    tft->drawString("Skin: " + String(skin.name), SCREEN_W / 2, SCREEN_H / 2 + 110, 2);
}

void SnakeGame::drawGameOver() {
    const Skin& skin = skinManager.getCurrentSkin();
    tft->fillScreen(skin.backgroundColor);
    
    tft->setTextDatum(MC_DATUM);
    tft->setTextColor(TFT_RED, skin.backgroundColor);
    tft->drawString("GAME OVER", SCREEN_W / 2, SCREEN_H / 2 - 60, 4);

    tft->setTextColor(TFT_WHITE, skin.backgroundColor);
    tft->drawString("Score: " + String(score), SCREEN_W / 2, SCREEN_H / 2 - 10, 3);
    
    if (score > highScore) {
        highScore = score;
        tft->setTextColor(TFT_GOLD, skin.backgroundColor);
        tft->drawString("NEW HIGH SCORE!", SCREEN_W / 2, SCREEN_H / 2 + 30, 2);
    }
    
    tft->setTextColor(TFT_WHITE, skin.backgroundColor);
    tft->drawString("OK: Menu   LEFT: Retry", SCREEN_W / 2, SCREEN_H / 2 + 70, 2);
}

void SnakeGame::drawPauseScreen() {
    const Skin& skin = skinManager.getCurrentSkin();
    
    // Fondo semitransparente
    for(int i = 0; i < SCREEN_H; i += 2) {
        tft->drawFastHLine(0, i, SCREEN_W, TFT_BLACK);
    }
    
    tft->setTextDatum(MC_DATUM);
    tft->setTextColor(TFT_YELLOW, TFT_BLACK);
    tft->drawString("PAUSED", SCREEN_W / 2, SCREEN_H / 2 - 20, 4);
    
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->drawString("Score: " + String(score), SCREEN_W / 2, SCREEN_H / 2 + 20, 2);
    tft->drawString("Press OK to Resume", SCREEN_W / 2, SCREEN_H / 2 + 50, 2);
}

void SnakeGame::drawSkinSelector() {
    const Skin& skin = skinManager.getCurrentSkin();
    tft->fillScreen(skin.backgroundColor);
    
    // Título
    tft->setTextDatum(TC_DATUM);
    tft->setTextColor(TFT_WHITE, skin.backgroundColor);
    tft->drawString("SELECT SKIN", SCREEN_W / 2, 20, 4);
    
    // Nombre skin actual
    tft->setTextColor(skin.headColor, skin.backgroundColor);
    tft->drawString(skin.name, SCREEN_W / 2, 60, 4);
    
    // Preview de la skin
    int previewX = SCREEN_W / 2 - 60;
    int previewY = 100;
    
    // Dibujar ejemplo de serpiente
    for(int i = 0; i < 5; i++) {
        if(i == 0) {
            drawHead(previewX + i * (CELL_SIZE + 5), previewY);
        } else {
            drawBody(previewX + i * (CELL_SIZE + 5), previewY);
        }
    }
    
    // Dibujar comida de ejemplo
    drawFood(previewX + 200, previewY);
    
    // Instrucciones
    tft->setTextColor(TFT_WHITE, skin.backgroundColor);
    tft->setTextDatum(BC_DATUM);
    tft->drawString("<  LEFT/RIGHT  >", SCREEN_W / 2, SCREEN_H - 60, 2);
    tft->drawString("OK to Select", SCREEN_W / 2, SCREEN_H - 30, 2);
    
    // Indicador de skins (puntos)
    int dotSpacing = 20;
    int startX = SCREEN_W / 2 - (skinManager.getSkinCount() * dotSpacing) / 2;
    for(int i = 0; i < skinManager.getSkinCount(); i++) {
        if(i == skinManager.getCurrentSkinIndex()) {
            tft->fillCircle(startX + i * dotSpacing, SCREEN_H - 80, 4, TFT_WHITE);
        } else {
            tft->drawCircle(startX + i * dotSpacing, SCREEN_H - 80, 4, TFT_DARKGREY);
        }
    }
}

/* ===================== INPUT ===================== */

void SnakeGame::handleInput(GameAction action) {
    if (state == STATE_MENU) {
        if (action == BTN_OK) {
            startGame();
            if (sound && soundEnabled) {
                sound->playMenuSelect();
            }
        } else if (action == BTN_LEFT) {
            selectSkin();
            if (sound && soundEnabled) {
                sound->playMenuSelect();
            }
        } else if (action == BTN_RIGHT) {
            toggleSound();
            drawMenu();
        }
        return;
    }

    if (state == STATE_GAMEOVER) {
        if (action == BTN_OK) {
            state = STATE_MENU;
            drawMenu();
            if (sound && soundEnabled) {
                sound->playMenuSelect();
            }
        } else if (action == BTN_LEFT) {
            startGame(); // Reiniciar inmediatamente
        }
        return;
    }

    if (state == STATE_SKIN_SELECT) {
        unsigned long now = millis();
        if (now - lastSkinChange > 200) { // Debounce
            if (action == BTN_LEFT) {
                skinManager.prevSkin();
                drawSkinSelector();
                lastSkinChange = now;
                if (sound && soundEnabled) {
                    sound->playSkinChange();
                }
            } else if (action == BTN_RIGHT) {
                skinManager.nextSkin();
                drawSkinSelector();
                lastSkinChange = now;
                if (sound && soundEnabled) {
                    sound->playSkinChange();
                }
            } else if (action == BTN_OK) {
                state = STATE_MENU;
                drawMenu();
                if (sound && soundEnabled) {
                    sound->playMenuSelect();
                }
            }
        }
        return;
    }

    if (state == STATE_PAUSED) {
        if (action == BTN_OK) {
            state = STATE_PLAYING;
            if (sound && soundEnabled) {
                sound->playMenuSelect();
            }
        }
        return;
    }

    // Estado PLAYING
    switch (action) {
        case BTN_UP:    
            if (currentDir != DIR_DOWN) {
                nextDir = DIR_UP;
                if (sound && soundEnabled && lastMoveDir != DIR_UP) {
                    sound->playMove();
                }
                lastMoveDir = DIR_UP;
            }
            break;
        case BTN_DOWN:  
            if (currentDir != DIR_UP) {
                nextDir = DIR_DOWN;
                if (sound && soundEnabled && lastMoveDir != DIR_DOWN) {
                    sound->playMove();
                }
                lastMoveDir = DIR_DOWN;
            }
            break;
        case BTN_LEFT:  
            if (currentDir != DIR_RIGHT) {
                nextDir = DIR_LEFT;
                if (sound && soundEnabled && lastMoveDir != DIR_LEFT) {
                    sound->playMove();
                }
                lastMoveDir = DIR_LEFT;
            }
            break;
        case BTN_RIGHT: 
            if (currentDir != DIR_LEFT) {
                nextDir = DIR_RIGHT;
                if (sound && soundEnabled && lastMoveDir != DIR_RIGHT) {
                    sound->playMove();
                }
                lastMoveDir = DIR_RIGHT;
            }
            break;
        case BTN_OK:
            togglePause();
            break;
        default: break;
    }
}

/* ===================== GAME LOOP ===================== */

void SnakeGame::update() {
    if (state != STATE_PLAYING) return;

    currentDir = nextDir;
    Point newHead = snake[0];

    if (currentDir == DIR_UP)    newHead.y--;
    if (currentDir == DIR_DOWN)  newHead.y++;
    if (currentDir == DIR_LEFT)  newHead.x--;
    if (currentDir == DIR_RIGHT) newHead.x++;

    // Colisión con bordes
    if (newHead.x < 0 || newHead.x >= GRID_COLS ||
        newHead.y < 0 || newHead.y >= GRID_ROWS) {
        state = STATE_GAMEOVER;
        if (sound && soundEnabled) {
            sound->playGameOver();
        }
        drawGameOver();
        return;
    }

    // Colisión con cuerpo
    for (auto &p : snake) {
        if (p.x == newHead.x && p.y == newHead.y) {
            state = STATE_GAMEOVER;
            if (sound && soundEnabled) {
                sound->playGameOver();
            }
            drawGameOver();
            return;
        }
    }

    snake.insert(snake.begin(), newHead);

    // Redibujar cabeza y cuello
    const Skin& skin = skinManager.getCurrentSkin();
    
    drawHead(newHead.x, newHead.y);
    if (snake.size() > 1) {
        drawBody(snake[1].x, snake[1].y);
    }

    // Comer comida
    if (newHead.x == food.x && newHead.y == food.y) {
        score++;
        if (sound && soundEnabled) {
            sound->playEat();
        }
        spawnFood();
        drawFood(food.x, food.y);
    } else {
        Point tail = snake.back();
        tft->fillRect(
            tail.x * CELL_SIZE,
            tail.y * CELL_SIZE,
            CELL_SIZE,
            CELL_SIZE,
            skin.backgroundColor
        );
        snake.pop_back();
    }
}

void SnakeGame::draw() {
    if (state == STATE_PAUSED) {
        drawPauseScreen();
        return;
    }
    
    if (state != STATE_PLAYING) return;

    const Skin& skin = skinManager.getCurrentSkin();
    
    tft->setCursor(5, 5);
    tft->setTextColor(TFT_WHITE, skin.backgroundColor);
    tft->setTextFont(2);
    tft->print("Score: ");
    tft->print(score);
    
    tft->setCursor(SCREEN_W - 100, 5);
    tft->print("High: ");
    tft->print(highScore);
    
    tft->setCursor(SCREEN_W - 200, 5);
    tft->print("Skin: ");
    tft->print(skin.name);
}

void SnakeGame::selectSkin() {
    state = STATE_SKIN_SELECT;
    drawSkinSelector();
}

void SnakeGame::togglePause() {
    if (state == STATE_PLAYING) {
        state = STATE_PAUSED;
        if (sound && soundEnabled) {
            sound->playMenuSelect();
        }
    } else if (state == STATE_PAUSED) {
        state = STATE_PLAYING;
        if (sound && soundEnabled) {
            sound->playMenuSelect();
        }
    }
}

void SnakeGame::toggleSound() {
    soundEnabled = !soundEnabled;
    Serial.print("Sonido ");
    Serial.println(soundEnabled ? "ACTIVADO" : "DESACTIVADO");
}