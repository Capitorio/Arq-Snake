#ifndef GAME_H
#define GAME_H

#include "common.h"

void inicializar_juego(GameState *juego);
void procesar_entrada(GameState *juego, unsigned int boton);
void mover_serpiente(GameState *juego);
void generar_manzana(GameState *juego);
void verificar_manzana(GameState *juego);
int  verificar_colisiones(GameState *juego);

#endif