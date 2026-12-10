#include <Arduino.h>

#include "roda_lib.h"

constexpr int ENABLE_A = 18;
constexpr int ENABLE_B = 19;

constexpr int MOTOR_IN1 = 25;
constexpr int MOTOR_IN2 = 26;
constexpr int MOTOR_IN3 = 32;
constexpr int MOTOR_IN4 = 33;

struct Rodas {
  Roda esq;
  Roda dir;
};

Rodas rodas;

Rodas rodas_criar(
  const int PIN_LEFT_ENABLE,
  const int PIN_LEFT_IN1,
  const int PIN_LEFT_IN2,
  const int PIN_RIGHT_ENABLE,
  const int PIN_RIGHT_IN1,
  const int PIN_RIGHT_IN2) {
  return {
    .esq = roda_iniciar(
      PIN_LEFT_ENABLE,
      PIN_LEFT_IN1,
      PIN_LEFT_IN2),
    .dir = roda_iniciar(
      PIN_RIGHT_ENABLE,
      PIN_RIGHT_IN1,
      PIN_RIGHT_IN2);
  }
}

void rodas_desativar(Rodas rodas) {
  roda_desativar(roda.esq);
  roda_desativar(roda.dir);
}

void rodas_ativar(Rodas rodas) {
  roda_ativar(roda.esq);
  roda_ativar(roda.dir);
}

void rodas_andar(Rodas rodas, float valor) {
  roda_girar(rodas.esq, valor);
  roda_girar(rodas.dir, valor);
}

void setup() {
  pinMode(ENABLE_A, OUTPUT);
  pinMode(ENABLE_B, OUTPUT);

  digitalWrite(ENABLE_A, HIGH);
  digitalWrite(ENABLE_B, HIGH);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_IN3, OUTPUT);
  pinMode(MOTOR_IN4, OUTPUT);

  rodas = rodas_criar(
    ENABLE_A,
    MOTOR_IN1,
    MOTOR_IN2,
    ENABLE_B,
    MOTOR_IN3,
    MOTOR_IN4
  );
}

void loop() {

}
