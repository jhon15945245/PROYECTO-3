#include "Sound.h"

// ===================== MELODÍAS PREPROGRAMADAS =====================

// Sonido de comer (Tono ascendente feliz)
const int EAT_NOTES[] = { NOTE_E4, NOTE_G4, NOTE_C5 };
const int EAT_DURATIONS[] = { 100, 100, 200 };

// Game Over (Tono descendente triste)
const int GAMEOVER_NOTES[] = { NOTE_C5, NOTE_A4, NOTE_F4, NOTE_D4, NOTE_C4 };
const int GAMEOVER_DURATIONS[] = { 200, 200, 200, 200, 400 };

// Movimiento (Beep corto)
const int MOVE_NOTES[] = { NOTE_C4 };
const int MOVE_DURATIONS[] = { 50 };

// Selección de menú (Tono de confirmación)
const int MENU_NOTES[] = { NOTE_E5, NOTE_C5 };
const int MENU_DURATIONS[] = { 100, 100 };

// Inicio de juego (Fanfarria)
const int START_NOTES[] = { NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5, NOTE_E5, NOTE_G5, NOTE_C6 };
const int START_DURATIONS[] = { 150, 150, 150, 150, 150, 150, 300 };

// Cambio de skin (Efecto swish)
const int SKINCHANGE_NOTES[] = { NOTE_G5, NOTE_E5, NOTE_C5 };
const int SKINCHANGE_DURATIONS[] = { 80, 80, 80 };

// Música de fondo (opcional - se puede activar/desactivar)
const int BACKGROUND_NOTES[] = { 
    NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5, 
    NOTE_E4, NOTE_G4, NOTE_C5, NOTE_E5,
    NOTE_G4, NOTE_C5, NOTE_E5, NOTE_G5 
};
const int BACKGROUND_DURATIONS[] = { 
    200, 200, 200, 400,
    200, 200, 200, 400,
    200, 200, 200, 800 
};

SoundManager::SoundManager(int buzzerPin) {
    pin = buzzerPin;
    volume = 5; // Volumen medio por defecto
    
    currentSound = SOUND_NONE;
    pendingSound = SOUND_NONE;
    soundActive = false;
    soundStartTime = 0;
    soundDuration = 0;
    currentNote = 0;
    
    // Configurar melodías
    eatMelody = { EAT_NOTES, EAT_DURATIONS, 3, 120 };
    gameOverMelody = { GAMEOVER_NOTES, GAMEOVER_DURATIONS, 5, 100 };
    moveMelody = { MOVE_NOTES, MOVE_DURATIONS, 1, 120 };
    menuMelody = { MENU_NOTES, MENU_DURATIONS, 2, 120 };
    startMelody = { START_NOTES, START_DURATIONS, 7, 120 };
    skinChangeMelody = { SKINCHANGE_NOTES, SKINCHANGE_DURATIONS, 3, 120 };
}

void SoundManager::begin() {
    ledcSetup(0, 5000, 8); // Canal 0, 5kHz, 8-bit resolution
    ledcAttachPin(pin, 0);
    ledcWrite(0, 0); // Silencio inicial
}

void SoundManager::setVolume(int vol) {
    volume = constrain(vol, 0, 10);
    Serial.print("Volumen ajustado a: ");
    Serial.println(volume);
}

void SoundManager::volumeUp() {
    if (volume < 10) {
        volume++;
        Serial.print("Volumen+: ");
        Serial.println(volume);
    }
}

void SoundManager::volumeDown() {
    if (volume > 0) {
        volume--;
        Serial.print("Volumen-: ");
        Serial.println(volume);
    }
}

void SoundManager::playNote(int frequency, int duration) {
    if (volume == 0 || frequency == 0) {
        ledcWriteTone(0, 0);
        return;
    }
    
    // Ajustar volumen (PWM duty cycle)
    int dutyCycle = map(volume, 0, 10, 0, 255);
    ledcWrite(0, dutyCycle);
    
    // Reproducir frecuencia
    ledcWriteTone(0, frequency);
}

void SoundManager::stopSound() {
    ledcWriteTone(0, 0);
    soundActive = false;
    currentSound = SOUND_NONE;
    currentNote = 0;
}

const Melody& SoundManager::getMelody(SoundType type) {
    switch(type) {
        case SOUND_EAT:         return eatMelody;
        case SOUND_GAME_OVER:   return gameOverMelody;
        case SOUND_MOVE:        return moveMelody;
        case SOUND_MENU_SELECT: return menuMelody;
        case SOUND_START_GAME:  return startMelody;
        case SOUND_SKIN_CHANGE: return skinChangeMelody;
        default:                return eatMelody; // Por defecto
    }
}

void SoundManager::play(SoundType type) {
    // Sistema de prioridades
    if (!soundActive) {
        currentSound = type;
        soundActive = true;
        soundStartTime = millis();
        currentNote = 0;
        
        const Melody& melody = getMelody(type);
        if (melody.length > 0) {
            playNote(melody.notes[0], melody.durations[0]);
            soundDuration = melody.durations[0];
        }
    } else {
        // Si hay un sonido en reproducción, decidir prioridad
        int currentPriority = 0;
        int newPriority = 0;
        
        // Asignar prioridades (mayor número = mayor prioridad)
        switch(currentSound) {
            case SOUND_GAME_OVER: currentPriority = 5; break;
            case SOUND_START_GAME: currentPriority = 4; break;
            case SOUND_EAT: currentPriority = 3; break;
            case SOUND_MENU_SELECT: currentPriority = 2; break;
            case SOUND_MOVE: currentPriority = 1; break;
            default: currentPriority = 0;
        }
        
        switch(type) {
            case SOUND_GAME_OVER: newPriority = 5; break;
            case SOUND_START_GAME: newPriority = 4; break;
            case SOUND_EAT: newPriority = 3; break;
            case SOUND_MENU_SELECT: newPriority = 2; break;
            case SOUND_MOVE: newPriority = 1; break;
            default: newPriority = 0;
        }
        
        // Si el nuevo sonido tiene mayor prioridad, interrumpir el actual
        if (newPriority > currentPriority) {
            currentSound = type;
            soundStartTime = millis();
            currentNote = 0;
            
            const Melody& melody = getMelody(type);
            if (melody.length > 0) {
                playNote(melody.notes[0], melody.durations[0]);
                soundDuration = melody.durations[0];
            }
        }
    }
}

void SoundManager::loop() {
    if (!soundActive) return;
    
    unsigned long currentTime = millis();
    unsigned long elapsed = currentTime - soundStartTime;
    
    const Melody& melody = getMelody(currentSound);
    
    if (elapsed >= soundDuration) {
        currentNote++;
        
        if (currentNote >= melody.length) {
            stopSound();
            return;
        }
        
        // Reproducir siguiente nota
        playNote(melody.notes[currentNote], melody.durations[currentNote]);
        soundStartTime = currentTime;
        soundDuration = melody.durations[currentNote];
    }
}