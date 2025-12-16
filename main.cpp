#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Game.h"
#include "Input.h"
#include "Sound.h"

// --- OBJETOS GLOBALES ---
TFT_eSPI tft = TFT_eSPI();
InputHandler input(32, 33);  // ADC pin 32, OK pin 33
SoundManager sound(25);      // Buzzer pin 25
SnakeGame game(&tft, &sound);

// --- TAREA DEL SONIDO MEJORADA ---
void TaskSound(void *pvParameters) {
    Serial.println("Tarea de sonido iniciada en Core 0");
    
    while (true) { 
        sound.loop(); 
        vTaskDelay(10 / portTICK_PERIOD_MS); // 10ms para mejor responsividad
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("Snake Game ");
    Serial.println("========================================");
    
    // Iniciar Pantalla
    tft.init();
    tft.setRotation(1);  // Horizontal (480x320)
    tft.fillScreen(TFT_BLACK);
    
    // Iniciar Módulos
    input.begin();
    sound.begin();
    game.begin();
    
    // Configurar volumen inicial
    sound.setVolume(7); // 70% de volumen
    
    // Mensaje inicial con estilo
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.drawString("SNAKE GAME PRO", SCREEN_W/2, SCREEN_H/2 - 40, 6);
    
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString("Sistema de Sonido Mejorado", SCREEN_W/2, SCREEN_H/2 + 10, 2);
    
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("Cargando...", SCREEN_W/2, SCREEN_H/2 + 50, 2);
    
    // Animación de carga
    for(int i = 0; i < 10; i++) {
        tft.fillCircle(SCREEN_W/2 - 45 + i*10, SCREEN_H/2 + 80, 3, TFT_BLUE);
        delay(50);
        if (i > 0) {
            tft.fillCircle(SCREEN_W/2 - 45 + (i-1)*10, SCREEN_H/2 + 80, 3, TFT_BLACK);
        }
    }
    
    delay(1000);
    
    // Crear hilo de sonido en Core 0
    xTaskCreatePinnedToCore(
        TaskSound,           // Función
        "SoundTask",         // Nombre
        8192,               // Stack más grande para melodías complejas
        NULL,               // Parámetros
        2,                  // Prioridad más alta (para sonido en tiempo real)
        NULL,               // Handle
        0                   // Núcleo 0
    );
    
    Serial.println("Sistema listo:");
    Serial.println("- Core 0: Sonido y efectos");
    Serial.println("- Core 1: Juego principal");
    Serial.println("Controles: OK=Start, LEFT=Skins, RIGHT=Sonido");
    Serial.println("========================================");
}

void loop() {
    // Leer entrada
    GameAction action = input.getCommand();
    
    // Procesar juego (esto corre en Core 1)
    game.handleInput(action);
    game.update();
    game.draw();
    
    // Control de velocidad ajustable
    static int gameSpeed = 150; // ms entre updates
    delay(gameSpeed);
    
    // Aumentar velocidad gradualmente con el score
    if (game.getScore() > 10 && gameSpeed > 100) {
        gameSpeed = 150 - (game.getScore() / 5);
        if (gameSpeed < 80) gameSpeed = 80; // Velocidad mínima
    }
}