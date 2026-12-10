#include <Adafruit_MPU6050.h>
#include <Adafruit_sensor.h>
#include <Wire.h>
#include <math.h>
#define TAXA_ATUALIZACAO 100 // taxa de atualização dos sensores

/*
=============================================================

Importante definir: todas as velocidades, ângulos e etc, estão em radianos. Nada está em graus. Se estiver, corrija

Além disso: pitch é a rotação do eixo y, roll é a rotação do eixo x, e yaw é a rotação do eixo z (apenas para referência própria)

=============================================================
*/

/*

Até o momento, acreditamos ser mais fácil obter um vetor que indica a "força" existente sobre o pêndulo

Isso pode mudar posteriormente, mas por hora, entenda que os valores x e y são as coordenadas do vetor da força
*/
struct vetor {
  float x, y;
} Vetor;

static sensores_event_t acc, gyro; // respectivamente: a aceleracao e a velocidade angular
static Adafruit_Sensor *acelerometro, *giroscopio; // definimos os sensores que vamos usar
static float f_x, f_y, f_z;

/*
Como ainda não sei qual das direções vamos usar, criei uma função para ambas:

getVetorPitch: pega o vetor da força no eixo do pitch
getVetorRoll: pega o vetor da força no eixo do roll

Ambas funcionam da mesma forma, então também temos calcularVetor, que faz os mesmos cálculos para ambos
*/


Vetor getVetorPitch() {
  // configuramos as variáveis para receber os dados
  
}

Vetor getVetorRoll() {
  // configuramos as variáveis para receber os dados

  
}

/*
Essa função recebe como argumentos:

- acl: aceleracao no eixo que se deseja calcular o angulo da aceleração
- acl_z: aceleração no angulo z
- vel_angl: velocidade angular no eixo que se deseja calcular o angulo
- vel_angl_0: velocidade angular anterior
*/
Vetor calcularVetor(float acl, float acl_z, float vel_angl, float vel_angl_0) {
  float angulo = atan2f(acl, vel_z);

  float giro = vel_ang_0 + vel_angl*TAXA
}

// atualiza valores dos sensores
void atualizarValores() {
  acelerometro->getEvent(acc);
  giroscopio->getEvent(gyro);
}

/*
Função para configurar o giroscópio. A cada função, um novo parâmetro ajustável é adicionado:
- mpu6050_accel_range_t: limites de leitura do acelerômetro
- mpu6050_gyro_range_t: limetes de leitura do giroscópio
- mpu6050_bandwidth_t: sinceramente, eu não entendi o que isso configura, mas tá aí, quem sabe um dia eu descubra e atualize esse comentário
*/
void configurar_giroscopio(Adafruit_MPU6050 &mpu) {
  while(!mpu.begin()) { //verifica se o giriscópio está funcionando
    Serial.println("O giroscópio não está funcionando, idiota!!!");
    delay(100);
  }

  // Vinculamos os sensores no MPU
  acelerometro = mpu.getAcelerometerSensor();
  giroscopio = mpu.getGyroSensor();

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G); // seto a velocidade

  mpu.setGyroRange(MPU6050_RANGE_250_DEG); // seto a velocidade angular máxima

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // seto a largura de banda (de quê eu não sei)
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