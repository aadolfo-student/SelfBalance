#include <Arduino.h>
#include <Adafruit_MPU6050.h>

#include "roda_lib.h"
#include "rotacao.h"

constexpr int ENABLE_A = 18;
constexpr int ENABLE_B = 19;

constexpr int MOTOR_IN1 = 25;
constexpr int MOTOR_IN2 = 26;
constexpr int MOTOR_IN4 = 32;
constexpr int MOTOR_IN3 = 33;

struct Rodas {
  Roda esq;
  Roda dir;
};

Rodas rodas;

Adafruit_MPU6050 mpu;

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
      PIN_RIGHT_IN2),
  };
}

void rodas_desativar(Rodas rodas) {
  roda_desativar(rodas.esq);
  roda_desativar(rodas.dir);
}

void rodas_ativar(Rodas rodas) {
  roda_ativar(rodas.esq);
  roda_ativar(rodas.dir);
}

void rodas_andar(Rodas rodas, float valor) {
  roda_girar(rodas.esq, valor);
  roda_girar(rodas.dir, valor);
}

float funcao_giro() {
  static float valor=0, step = 0.1;

  if (valor >= 1) {
    step = -0.1;
  } else if(valor <= -1) {
    step = 0.1;
  }

  valor += step;

  return valor;
}

void setup() {
  Serial.begin(115200);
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

  rodas_ativar(rodas);

  configurarGiroscopio(mpu);
}

void loop() {
  Vetor v = calcularVetor(0);

  Serial.printf("{X: %f, Y: %f}\n", v.x, v.y);

  rodas_andar(rodas,funcao_giro());

  delay(500);
}
