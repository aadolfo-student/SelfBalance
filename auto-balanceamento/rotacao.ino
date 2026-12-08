#include <Adafruit_MPU6050.h>
#include <Adafruit_sensor.h>
#include <Wire.h>

sensores_event_t acc, gyr, tmp;

struct vetor {
  float x, y;
} Vetor;

Vetor getVetor() {
  mpu.getEvent(&acc,&gyr,&temp); // configuramos as variáveis para receber os dados

  
}

void configurar_giroscopio(Adafruit_MPU6050 &mpu) {
  while(!mpu.begin()) { //verifica se o giriscópio está funcionando
    Serial.println("O giroscópio não está funcionando, idiota!!!");
    delay(100);
  }


  mpu.setAccelerometerRange(MPU6050_RANGE_2_G); // seto a velocidade

  mpu.setGyroRange(MPU6050_RANGE_250_DEG); // seto a velocidade angular máxima

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // seto a largura de banda
}

void configurar_giroscopio(Adafruit_MPU6050 &mpu, mpu6050_accel_range_t aceleracao) {
  configurar_giroscopio(mpu);

  setAccelerometerRange(aceleracao);

}

void configurar_giroscopio(
  Adafruit_MPU6050 &mpu,
  mpu6050_accel_range_t aceleracao,
  mpu6050_gyro_range_t giro
){
  configurar_giroscopio(mpu, aceleracao);

  mpu.setGyroRange(giro)
}

void configurar_giroscopio(
  Adafruit_MPU6050 &mpu,
  mpu6050_accel_range_t aceleracao,
  mpu6050_gyro_range_t giro,
  mpu6050_bandwidth_t largura_banda
){
  configurar_giroscopio(mpu, aceleracao, giro);

  mpu.setFilterBandwidth(giro);
}