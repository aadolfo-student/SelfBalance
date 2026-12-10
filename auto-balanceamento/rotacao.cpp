#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <math.h>
#define TAXA_ATUALIZACAO 100 // taxa de atualização dos sensores
#define PESO_GIROSCOPIO 0.98 // peso que o valor do giroscópio terá no cálculo do ângulo do eixo
#define GRAVIDADE 9.98 // aceleracao da gravidade
#define MASSA_ROBO 1 // em kg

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
typedef struct vetor {
  float x, y; // fora desse módulo, não precisamos nos preocupar com o eixo z
} Vetor;

static sensors_event_t acc, gyro; // respectivamente: a aceleracao e a velocidade angular
static Adafruit_Sensor *acelerometro, *giroscopio; // definimos os sensores que vamos usar
static float f_x, f_y, f_z; // força específica em cada eixo
static float w_x, w_y, w_z; // velocidade angular em cada eixo

void atualizarValores();
float getAnguloPitch();
float getAnguloRoll();
float calcularAngulo(float, float);

/*
Calcula o vetor de força existente no robo, usando a massa do objeto que ele carrega.

A massa do robô é dada pela soma da massa do objeto mais a massa constante do próprio robô (até agora)

Retorna um vetor em duas dimensões que indica a força sobre o objeto
*/
Vetor calcularVetor(float massa) {
  float g_x, g_y, g_z, pitch, roll, m = massa + MASSA_ROBO;

  atualizarValores();

  pitch = getAnguloPitch();
  roll = getAnguloRoll();

  g_x = (-GRAVIDADE) * sin(pitch);
  // g_y = GRAVIDADE * sin(roll) * cos(pitch);
  g_z = GRAVIDADE * cos(roll) * cos(pitch);

  return Vetor {.x = m * (f_x + g_x), .y = m * (f_z + g_z)}; // retorno assim porque pro restante do código, y não interessa, então ele vira o eixo z
}

// Retorna o angulo do pitch radianos
float getAnguloPitch() { // todos os valores dentro dessa função SE REFEREM A PITCH
  static float velocidade = 0;
  
  float aceleracao = atan2f(-f_x, sqrtf(f_y*f_y + f_z*f_z));
  velocidade = velocidade + (w_y * TAXA_ATUALIZACAO);
  
  return calcularAngulo(aceleracao, velocidade);
}

// Retorna o angulo do roll radianos
float getAnguloRoll() {
  static float velocidade = 0;

  float aceleracao = atan2f(f_y, f_z);
  velocidade = velocidade + (w_x * TAXA_ATUALIZACAO);
  
  return calcularAngulo(aceleracao, velocidade);
}

// pega a aceleracao e a velocidade em relação ao eixo desejado (roll ou pitch) e retorna o angulo naquele eixo
float calcularAngulo(float aceleracao, float velocidade) { return PESO_GIROSCOPIO*velocidade + (1-PESO_GIROSCOPIO)*aceleracao; }


// atualiza valores dos sensores, e também os valores de f_x, f_y, f_z, w_x, w_y e w_z
void atualizarValores() {
  acelerometro->getEvent(&acc);
  giroscopio->getEvent(&gyro);

  f_x = acc.acceleration.x; f_y = acc.acceleration.y; f_z = acc.acceleration.z;
  w_x = gyro.gyro.x; w_y = gyro.gyro.y; w_z = gyro.gyro.z;
}

/*
Função para configurar o giroscópio. A cada função, um novo parâmetro ajustável é adicionado:
- mpu6050_accel_range_t: limites de leitura do acelerômetro
- mpu6050_gyro_range_t: limetes de leitura do giroscópio
- mpu6050_bandwidth_t: sinceramente, eu não entendi o que isso configura, mas tá aí, quem sabe um dia eu descubra e atualize esse comentário
*/
void configurarGiroscopio(Adafruit_MPU6050 &mpu) {
  while(!mpu.begin()) { //verifica se o giriscópio está funcionando
    Serial.println("O giroscópio não está funcionando, idiota!!!");
    delay(100);
  }

  // Vinculamos os sensores no MPU
  acelerometro = mpu.getAccelerometerSensor();
  giroscopio = mpu.getGyroSensor();

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G); // seto a velocidade

  mpu.setGyroRange(MPU6050_RANGE_250_DEG); // seto a velocidade angular máxima

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // seto a largura de banda (de quê eu não sei)
}

void configurarGiroscopio(Adafruit_MPU6050 &mpu, mpu6050_accel_range_t aceleracao) {
  configurarGiroscopio(mpu);

  mpu.setAccelerometerRange(aceleracao);

}

void configurarGiroscopio(
  Adafruit_MPU6050 &mpu,
  mpu6050_accel_range_t aceleracao,
  mpu6050_gyro_range_t giro
){
  configurarGiroscopio(mpu, aceleracao);

  mpu.setGyroRange(giro);
}

void configurarGiroscopio(
  Adafruit_MPU6050 &mpu,
  mpu6050_accel_range_t aceleracao,
  mpu6050_gyro_range_t giro,
  mpu6050_bandwidth_t largura_banda
){
  configurarGiroscopio(mpu, aceleracao, giro);

  mpu.setFilterBandwidth(largura_banda);
}