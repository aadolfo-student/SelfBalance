#ifndef RODA_LIB_H
#define RODA_LIB_H

struct Roda {
  const int ENABLE;
  const int INPUT1;
  const int INPUT2;
};

Roda roda_iniciar(
  const int ENABLE,
  const int INPUT1,
  const int INPUT2,
  bool* error
);
bool roda_ativada(Roda roda);
void roda_ativar(Roda roda);
void roda_desativar(Roda roda);

// Só aceita valores de 1.0 a -1.0.
void roda_girar(Roda roda, float valor);

#endif // RODA_LIB_H