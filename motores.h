#pragma once

#include "config.h"

// ============================================================
//  TABELA DE COMANDOS
//  Uma linha por movimento: rota, nome no log, sinal lado esq/dir.
//  Para acrescentar um movimento, basta inserir uma linha.
// ============================================================
struct Comando {
  const char* rota;
  const char* nome;
  int8_t esq;     // -1 = ré,  +1 = frente
  int8_t dir;
};

const Comando COMANDOS[] = {
  {"/frente",    "FRENTE",    +1, +1},
  {"/tras",      "TRAS",      -1, -1},
  {"/esquerda",  "ESQUERDA",  -1, +1},
  {"/direita",   "DIREITA",   +1, -1},
};

const size_t TOTAL_COMANDOS = sizeof(COMANDOS) / sizeof(COMANDOS[0]);

// ============================================================
//  CONTROLE DOS MOTORES
// ============================================================

// Um lado do driver: sentido > 0 anda, sentido < 0 ré, 0 parado (freio).
void motorLado(int inA, int inB, int8_t sentido) {
  digitalWrite(inA, sentido > 0);
  digitalWrite(inB, sentido < 0);
}

// Único ponto do programa que comanda os motores.
// esq/dir: -1 = ré, 0 = parado, +1 = frente
void mover(int8_t esq, int8_t dir, const char* nome) {
  motorLado(IN1, IN2, esq);
  motorLado(IN3, IN4, dir);

  dbg("[MOTOR] %-9s  Esq: %+2d  Dir: %+2d", nome, esq, dir);
}

void parar() {
  mover(0, 0, "PARAR");
}

// Aplica uma entrada da tabela de comandos.
void executar(const Comando& c) {
  mover(c.esq, c.dir, c.nome);
}

// ============================================================
//  SETUP
// ============================================================
void iniciarMotores() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  parar();
}
