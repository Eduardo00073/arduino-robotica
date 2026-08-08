/*
  Buzzer - Toca uma melodia simples
  Buzzer no pino 8
*/
const int BUZZER = 8;

// Notas musicais (frequências em Hz)
#define DO  262
#define RE  294
#define MI  330
#define FA  349
#define SOL 392
#define LA  440
#define SI  494
#define DO2 523

int melodia[] = {DO, RE, MI, FA, SOL, LA, SI, DO2};
int duracao[] = {250, 250, 250, 250, 250, 250, 250, 500};

void setup() {
  for (int i = 0; i < 8; i++) {
    tone(BUZZER, melodia[i], duracao[i]);
    delay(duracao[i] + 50);
  }
  noTone(BUZZER);
}

void loop() {
  // Toca apenas uma vez (no setup)
}