#include "rodas.h"

#include <Arduino.h>

Roda roda_iniciar(
  const int ENABLE,
  const int INPUT1,
  const int INPUT2,
  bool* error
) {
  pinMode(ENABLE, OUTPUT);
  pinMode(INPUT1, OUTPUT);
  pinMode(INPUT2, OUTPUT);

  return Roda{
    .ENABLE = ENABLE,
    .INPUT1 = INPUT1,
    .INPUT2 = INPUT2,
  }
}

bool roda_ativada(Roda roda) {
  return digitalRead(roda.ENABLE) == HIGH;
}

void roda_ativar(Roda roda) {
  digitalWrite(roda.ENABLE, HIGH);
}

void roda_desativar(Roda rodas) {
  digitalWrite(roda.ENABLE, LOW);
}

void roda_girar(Roda roda, float valor) {
  // A Matemática do lround(fabsf) é para alimentar o PWM com valores de 0 a 255.
  // primeiro ele multiplica o valor absoluto (-1.0 a 1.0) por 255 e 
  float valor_clamp = constrain(valor, -1.0, 1.0);
  int valor_final = lround(fabsf(valor_clamp) * 255.0;

  if (valor_clamp < 0.0) {
    analogWrite(roda.INPUT1, valor_final));
    digitalWrite(roda.INPUT2, LOW);
    return;
  }

  analogWrite(roda.INPUT2, valor_final));
  digitalWrite(roda.INPUT1, LOW);
  return;
}
