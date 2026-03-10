#include <Arduino.h>
#include "audio2.h"
#include "audio3.h"

// ------ Configurações gerais

#define DAC_PIN 25
#define SAMPLE_RATE 8000
#define WAV_HEADER 44

// ----- Variáveis do motor de áudio

const uint8_t *audio_ptr = nullptr;
uint32_t audio_len = 0;
volatile uint32_t pos = 0;

hw_timer_t *timer = NULL;

// Interrupção de áudio (Envia uma amostra ao DAC a cada tick do timer)

void IRAM_ATTR onTimer() {

  if (!audio_ptr || audio_len == 0) {
    dacWrite(DAC_PIN, 128);
    return;
  }

  if (pos >= audio_len) {
    dacWrite(DAC_PIN, 128);
    return;
  }

  uint8_t sample = pgm_read_byte(&audio_ptr[pos]);
  dacWrite(DAC_PIN, sample);
  pos++;
}

// -----  Inicialização do motor de áudio

void initAudio() {
  timer = timerBegin(SAMPLE_RATE);
  timerAttachInterrupt(timer, &onTimer);
  timerAlarm(timer, 1, true, 0);
  timerStart(timer);
}

// ------ Função de alto nível

void tocarWav(const uint8_t *wav, uint32_t wav_len) {
  audio_ptr = wav + WAV_HEADER;
  audio_len = wav_len - WAV_HEADER;
  pos = 0;
}

// ----- SETUP

void setup() {
  initAudio();
  tocarWav(audio1_wav, audio2_wav_len);
  tocarWav(audio2_wav, audio3_wav_len);
}

// ----- LOOP

void loop() {}
