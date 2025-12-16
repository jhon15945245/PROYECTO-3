#ifndef GAME_H
#define GAME_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <vector>
#include "Input.h"
#include "Sound.h"
#include "skins.h"

#define SCREEN_W 480
#define SCREEN_H 320
#define CELL_SIZE 20

#define GRID_COLS (SCREEN_W / CELL_SIZE)
#define GRID_ROWS (SCREEN_H / CELL_SIZE)

struct Point {
    int x, y;
};

enum Direction { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };
enum GameState { 
    STATE_MENU, 
    STATE_PLAYING, 
    STATE_GAMEOVER, 
    STATE_SKIN_SELECT, 
    STATE_PAUSED 
};

class SnakeGame {
private:
    TFT_eSPI* tft;
    SoundManager* sound;
    SkinManager skinManager;

    std::vector<Point> snake;
    Point food;

    Direction currentDir;
    Direction nextDir;
    Direction lastMoveDir;

    int score;
    int highScore;
    GameState state;
    unsigned long lastSkinChange;
    unsigned long lastMoveTime;
    bool needsRedraw;
    bool soundEnabled;

    void spawnFood();
    void drawBody(int x, int y);
    void drawHead(int x, int y);
    void drawFood(int x, int y);
    void drawRainbowBody(int x, int y, int segmentIndex);
    
    void drawMenu();
    void drawGameOver();
    void drawSkinSelector();
    void drawPauseScreen();
    void startGame();

public:
    SnakeGame(TFT_eSPI* display, SoundManager* soundSystem);
    void begin();
    void handleInput(GameAction action);
    void update();
    void draw();
    void selectSkin();
    void togglePause();
    void toggleSound();
    
    bool isInSkinSelection() { return state == STATE_SKIN_SELECT; }
    bool isPaused() { return state == STATE_PAUSED; }
    bool isSoundEnabled() { return soundEnabled; }
    
    int getScore() const { return score; }
    int getHighScore() const { return highScore; }
};

#endif