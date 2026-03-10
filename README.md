# WAV_ESP32

Reprodução simples de arquivos WAV 8-bit utilizando o DAC interno do ESP32.

Este projeto demonstra como tocar áudio armazenado em memória (PROGMEM) usando interrupção de timer, enviando cada amostra diretamente ao DAC.

O exemplo inclui arquivos de áudio já convertidos para arrays C (.h), prontos para compilação.

Este código foi desenvolvido para um artigo publicado no blog da Eletrogate.

O tutorial completo pode ser encontrado em:

[Reproduzindo áudio WAV no ESP32](https://blog.eletrogate.com/reproduzindo-audio-wav-no-esp32/)

## Hardware

ESP32

Saída DAC no pino GPIO 25

Amplificador ou módulo de áudio

Conexão básica:

ESP32 GPIO25 → amplificador → alto-falante

## Estrutura do projeto

wav-esp32
│
├── wav-esp32.ino
├── audio2.h (exemplo)
└── audio3.h (exemplo)

Os arquivos .h contêm os dados de áudio convertidos para arrays.

## Preparando novos áudios

Os arquivos devem estar no formato:

WAV
Mono
8000 Hz
Unsigned 8-bit PCM

**Conversão no Audacity**

Importar o áudio

Converter para Mono

Ajustar a taxa para 8000 Hz (pode ser ajustado conforme o código)

Exportar como WAV – Unsigned 8-bit PCM

**Converter WAV para array C**

**Linux / macOS**

Use o comando:

xxd -i audio.wav > audio.h

**Windows**

Uma alternativa simples é o aplicativo Hex2C, que converte arquivos binários diretamente para arrays C.

## Aplicações

reprodução de áudio em projetos embarcados

sintetizadores experimentais

instrumentos eletrônicos DIY