

#define R_EN_DX 8
#define L_EN_DX 9
#define RPWM_DX 10
#define LPWM_DX 11

#define R_EN_SX 2
#define L_EN_SX 3
#define RPWM_SX 4
#define LPWM_SX 5

#define PIN_DX 6
#define PIN_SX 7

#define nPassiRotazione 4

Ruota* ruotaDx;
Ruota* ruotaSx;
Sensore* sDx;
Sensore* sSx;
Tagliaerba* t;

void setup() {
  ruotaDx = new Ruota(R_EN_DX, L_EN_DX, RPWM_DX, LPWM_DX);
  ruotaSx = new Ruota(R_EN_SX, L_EN_SX, RPWM_SX, LPWM_SX);
  sDx = new Sensore(PIN_DX);
  sSx = new Sensore(PIN_SX);
  t = new Tagliaerba(ruotaDx, ruotaSx, sDx, sSx);
}

void loop() {
  /*ruotaSx->forward();
  ruotaDx->forward();*/
  t->forward(5);
  t->back(55);
}
