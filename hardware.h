#ifndef HARDWARE_H
#define HARDWARE_H

#include "common.h"

unsigned int leer_dpad(void);
unsigned int leer_switch(void);
void prender_led(int x, int y, unsigned int color);

// Aquí irán también limpiar_pantalla, dibujar_serpiente y dibujar_manzana

#endif