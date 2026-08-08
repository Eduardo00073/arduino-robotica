/*
  Display LCD 16x2
  Exibe mensagem no display LCD
  Conexões: RS=12, EN=11, D4=5, D5=4, D6=3, D7=2
*/
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);         // 16 colunas, 2 linhas
  lcd.print("Hello, World!");
  lcd.setCursor(0, 1);      // Linha 2
  lcd.print("Arduino LCD");
}

void loop() {
  // Display estático
}