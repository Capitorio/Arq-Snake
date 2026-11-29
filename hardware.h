#ifndef HARDWARE_H
#define HARDWARE_H

#include "common.h"

unsigned int leer_dpad();
unsigned int leer_switch();
void prender_led(int x, int y, unsigned int color);

// Aquí irán también limpiar_pantalla, dibujar_serpiente y dibujar_manzana
void limpiar_pantalla();
void dibujar_serpiente(GameState*);
void dibujar_manzana(int x, int y);


#endif