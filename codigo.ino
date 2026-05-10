#include "Arduino.h"
#include "AudioFileSourcePROGMEM.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"
#include "sonido.h"

#define I2S_LRC       25
#define I2S_BCLK      26
#define I2S_DOUT      22

#define PIEZO_PIN     32
#define UMBRAL        1500
#define COOLDOWN_MS   200

AudioGeneratorWAV      *wav  = nullptr;
AudioFileSourcePROGMEM *file = nullptr;
AudioOutputI2S         *out  = nullptr;

bool reproduciendo = false;
unsigned long ultimoDisparo = 0;

void setup() {
    Serial.begin(115200);

    // dma_buf_count = 3 para reducir latencia (default es 8)
    out = new AudioOutputI2S(0, AudioOutputI2S::EXTERNAL_I2S, 3);
    out->SetPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
    out->SetGain(0.8);

    wav  = new AudioGeneratorWAV();
    file = new AudioFileSourcePROGMEM(gota_mp3, sizeof(gota_mp3));

    Serial.println("Listo. Esperando golpe...");
}

void loop() {
    if (reproduciendo) {
        if (!wav->loop()) {
            wav->stop();
            reproduciendo = false;
        }
        return;
    }

    int nivel = analogRead(PIEZO_PIN);
    unsigned long ahora = millis();

    if (nivel > UMBRAL && (ahora - ultimoDisparo) > COOLDOWN_MS) {
        ultimoDisparo = ahora;
        file->open(gota_mp3, sizeof(gota_mp3));
        wav->begin(file, out);
        reproduciendo = true;
    }
}
