// ============================================================
// Roland E-280 → MIDI Controller — VERSÃO FINAL
// Arduino Mega 2560 + Hairless MIDI + Reaper
// ============================================================

//
// CORREÇÃO CHAVE:
// Teclas BRANCAS: START=MK (fecha primeiro), STOP=BR
// Teclas PRETAS:  START=BR (fecha primeiro), STOP=MK
// Os pads das pretas ficam invertidos na borracha por serem
// teclas mais curtas — confirmado experimentalmente.
//
// Baud rate Hairless: 115200
// ============================================================

#define MIDI_CHANNEL  0
#define TIMEOUT_US    50000UL
#define DEBOUNCE_MS   80
#define LED_PIN       13

struct Tecla {
  int  pinoStart;   // fecha PRIMEIRO (inicia contagem)
  int  pinoStop;    // fecha DEPOIS   (dispara nota)
  int  pinoColuna;
  byte notaMidi;
  unsigned long tempoStart;
  bool ativoStart;
  bool ativoStop;
  unsigned long ultimoMidi;
};

// Macros para legibilidade
// Branca: START=MK, STOP=BR
// Preta:  START=BR, STOP=MK
//
// Régua esquerda por grupo:
//   G0: MK=24 BR=22  G1: MK=26 BR=28  G2: MK=32 BR=30  G3: MK=36 BR=34
// Régua direita por grupo:
//   G4: MK=A2 BR=A0  G5: MK=A6 BR=A4  G6: MK=A10 BR=A8  G7: MK=A14 BR=A12
//
// Padrão B/P por posição cromática dentro do grupo:
//   Grupo começa em C ou G# alternando a cada 8 notas
//   C  C# D  D# E  F  F# G   → B P B P B B P B
//   G# A  A# B  C  C# D  D#  → P B P B B P B P
//   (repete alternando)

#define N 61

Tecla teclado[N] = {
  // GRUPO 0: MK=24 BR=22, começa em C2
  // C  D  E  F  G = branca (START=24 STOP=22)
  // C# D#    F#   = preta  (START=22 STOP=24)
  {24, 22,  23, 36,  0,false,false,0},  // C2  branca
  {22, 24,  25, 37,  0,false,false,0},  // C#2 preta
  {24, 22,  27, 38,  0,false,false,0},  // D2  branca
  {22, 24,  29, 39,  0,false,false,0},  // D#2 preta
  {24, 22,  31, 40,  0,false,false,0},  // E2  branca
  {24, 22,  33, 41,  0,false,false,0},  // F2  branca
  {22, 24,  35, 42,  0,false,false,0},  // F#2 preta
  {24, 22,  37, 43,  0,false,false,0},  // G2  branca

  // GRUPO 1: MK=26 BR=28, começa em G#2
  // G# A# C C# D# = preta  (START=28 STOP=26)
  // A  B  C  D    = branca (START=26 STOP=28)
  {28, 26,  23, 44,  0,false,false,0},  // G#2 preta
  {26, 28,  25, 45,  0,false,false,0},  // A2  branca
  {28, 26,  27, 46,  0,false,false,0},  // A#2 preta
  {26, 28,  29, 47,  0,false,false,0},  // B2  branca
  {26, 28,  31, 48,  0,false,false,0},  // C3  branca
  {28, 26,  33, 49,  0,false,false,0},  // C#3 preta
  {26, 28,  35, 50,  0,false,false,0},  // D3  branca
  {28, 26,  37, 51,  0,false,false,0},  // D#3 preta

  // GRUPO 2: MK=32 BR=30, começa em E3
  // E  F  G  A  B = branca (START=32 STOP=30)
  // F# G# A#     = preta  (START=30 STOP=32)
  {32, 30,  23, 52,  0,false,false,0},  // E3  branca
  {32, 30,  25, 53,  0,false,false,0},  // F3  branca
  {30, 32,  27, 54,  0,false,false,0},  // F#3 preta
  {32, 30,  29, 55,  0,false,false,0},  // G3  branca
  {30, 32,  31, 56,  0,false,false,0},  // G#3 preta
  {32, 30,  33, 57,  0,false,false,0},  // A3  branca
  {30, 32,  35, 58,  0,false,false,0},  // A#3 preta
  {32, 30,  37, 59,  0,false,false,0},  // B3  branca

  // GRUPO 3: MK=36 BR=34, começa em C4
  // C  D  E  F  G = branca (START=36 STOP=34)
  // C# D#    F#   = preta  (START=34 STOP=36)
  {36, 34,  23, 60,  0,false,false,0},  // C4  branca (Dó central)
  {34, 36,  25, 61,  0,false,false,0},  // C#4 preta
  {36, 34,  27, 62,  0,false,false,0},  // D4  branca
  {34, 36,  29, 63,  0,false,false,0},  // D#4 preta
  {36, 34,  31, 64,  0,false,false,0},  // E4  branca
  {36, 34,  33, 65,  0,false,false,0},  // F4  branca
  {34, 36,  35, 66,  0,false,false,0},  // F#4 preta
  {36, 34,  37, 67,  0,false,false,0},  // G4  branca

  // GRUPO 4: MK=A2 BR=A0, começa em G#4
  // G# A# C C# D# = preta  (START=A0 STOP=A2)
  // A  B  C  D    = branca (START=A2 STOP=A0)
  {A0, A2,  A1, 68,  0,false,false,0},  // G#4 preta
  {A2, A0,  A3, 69,  0,false,false,0},  // A4  branca
  {A0, A2,  A5, 70,  0,false,false,0},  // A#4 preta
  {A2, A0,  A7, 71,  0,false,false,0},  // B4  branca
  {A2, A0,  A9, 72,  0,false,false,0},  // C5  branca
  {A0, A2, A11, 73,  0,false,false,0},  // C#5 preta
  {A2, A0, A13, 74,  0,false,false,0},  // D5  branca
  {A0, A2, A15, 75,  0,false,false,0},  // D#5 preta

  // GRUPO 5: MK=A6 BR=A4, começa em E5
  // E  F  G  A  B = branca (START=A6 STOP=A4)
  // F# G# A#     = preta  (START=A4 STOP=A6)
  {A6, A4,  A1, 76,  0,false,false,0},  // E5  branca
  {A6, A4,  A3, 77,  0,false,false,0},  // F5  branca
  {A4, A6,  A5, 78,  0,false,false,0},  // F#5 preta
  {A6, A4,  A7, 79,  0,false,false,0},  // G5  branca
  {A4, A6,  A9, 80,  0,false,false,0},  // G#5 preta
  {A6, A4, A11, 81,  0,false,false,0},  // A5  branca
  {A4, A6, A13, 82,  0,false,false,0},  // A#5 preta
  {A6, A4, A15, 83,  0,false,false,0},  // B5  branca

  // GRUPO 6: MK=A10 BR=A8, começa em C6
  // C  D  E  F  G = branca (START=A10 STOP=A8)
  // C# D#    F#   = preta  (START=A8  STOP=A10)
  {A10, A8,  A1, 84,  0,false,false,0}, // C6  branca
  {A8, A10,  A3, 85,  0,false,false,0}, // C#6 preta
  {A10, A8,  A5, 86,  0,false,false,0}, // D6  branca
  {A8, A10,  A7, 87,  0,false,false,0}, // D#6 preta
  {A10, A8,  A9, 88,  0,false,false,0}, // E6  branca
  {A10, A8, A11, 89,  0,false,false,0}, // F6  branca
  {A8, A10, A13, 90,  0,false,false,0}, // F#6 preta
  {A10, A8, A15, 91,  0,false,false,0}, // G6  branca

  // GRUPO 7: MK=A14 BR=A12, começa em G#6
  // G# A# = preta  (START=A12 STOP=A14)
  // A  B  C = branca (START=A14 STOP=A12)
  {A12, A14,  A1, 92,  0,false,false,0}, // G#6 preta
  {A14, A12,  A3, 93,  0,false,false,0}, // A6  branca
  {A12, A14,  A5, 94,  0,false,false,0}, // A#6 preta
  {A14, A12,  A7, 95,  0,false,false,0}, // B6  branca
  {A14, A12,  A9, 96,  0,false,false,0}, // C7  branca
};

// ============================================================
void midiNoteOn(byte nota, byte vel) {
  Serial.write(0x90 | MIDI_CHANNEL);
  Serial.write(nota & 0x7F);
  Serial.write(vel  & 0x7F);
}

void midiNoteOff(byte nota) {
  Serial.write(0x80 | MIDI_CHANNEL);
  Serial.write(nota & 0x7F);
  Serial.write((byte)0);
}

byte calcVelocity(unsigned long deltaUs) {
  if (deltaUs <   2000) return 127;
  if (deltaUs >= 50000) return   1;
  float ratio = (float)(deltaUs - 2000) / 48000.0;
  int v = (int)(127.0 * (1.0 - sqrt(ratio)));
  if (v < 1)   v = 1;
  if (v > 127) v = 127;
  return (byte)v;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  for (int p = 22; p <= 37; p++) pinMode(p, INPUT);
  for (int p = A0; p <= A15; p++) pinMode(p, INPUT);
}

void loop() {
  unsigned long agora   = micros();
  unsigned long agoraMs = millis();

  for (int i = 0; i < N; i++) {
    Tecla &t = teclado[i];

    pinMode(t.pinoColuna, OUTPUT);
    digitalWrite(t.pinoColuna, LOW);
    delayMicroseconds(10);

    pinMode(t.pinoStart, INPUT_PULLUP);
    pinMode(t.pinoStop,  INPUT_PULLUP);
    bool lStart = (digitalRead(t.pinoStart) == LOW);
    bool lStop  = (digitalRead(t.pinoStop)  == LOW);

    if (lStart && !t.ativoStart) {
      t.tempoStart = agora;
      t.ativoStart = true;
      t.ativoStop  = false;
    }

    if (t.ativoStart && !t.ativoStop) {
      unsigned long delta = agora - t.tempoStart;
      if ((lStop || delta >= TIMEOUT_US) &&
          (agoraMs - t.ultimoMidi >= DEBOUNCE_MS)) {
        t.ativoStop  = true;
        t.ultimoMidi = agoraMs;
        midiNoteOn(t.notaMidi, calcVelocity(delta));
        digitalWrite(LED_PIN, HIGH);
      }
    }

    if (!lStart && t.ativoStop) {
      if (agoraMs - t.ultimoMidi >= DEBOUNCE_MS) {
        t.ativoStart = false;
        t.ativoStop  = false;
        t.tempoStart = 0;
        t.ultimoMidi = agoraMs;
        midiNoteOff(t.notaMidi);
        digitalWrite(LED_PIN, LOW);
      }
    }

    digitalWrite(t.pinoColuna, HIGH);
    pinMode(t.pinoColuna, INPUT);
    pinMode(t.pinoStart,  INPUT);
    pinMode(t.pinoStop,   INPUT);
  }
}