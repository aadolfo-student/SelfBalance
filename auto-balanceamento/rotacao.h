#ifndef ROTACAO_LIB_H
#define ROTACAO_LIB_H

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

/*
Até o momento, acreditamos ser mais fácil obter um vetor que indica a "força" existente sobre o pêndulo

Isso pode mudar posteriormente, mas por hora, entenda que os valores x e y são as coordenadas do vetor da força
*/
typedef struct vetor {
  float x, y; // fora desse módulo, não precisamos nos preocupar com o eixo z
} Vetor;

/*
Calcula o vetor de força existente no robo, usando a massa do objeto que ele carrega.

A massa do robô é dada pela soma da massa do objeto mais a massa constante do próprio robô (até agora)

Retorna um vetor em duas dimensões que indica a força sobre o objeto
*/
Vetor calcularVetor(float massa);

void configurarGiroscopio(Adafruit_MPU6050&);
void configurarGiroscopio(Adafruit_MPU6050&, mpu6050_accel_range_t);
void configurarGiroscopio(Adafruit_MPU6050&, mpu6050_accel_range_t, mpu6050_gyro_range_t);
void configurarGiroscopio(Adafruit_MPU6050&, mpu6050_accel_range_t, mpu6050_gyro_range_t, mpu6050_bandwidth_t);

#endif // ROTACAO_LIB_H