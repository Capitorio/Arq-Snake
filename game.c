#include "common.h"
#include "game.h"

// Generador aleatorio simple
static unsigned int semilla = 12345;

static unsigned int numero_aleatorio(void) {
    semilla = semilla * 1103515245u + 12345u;
    return (semilla >> 16) & 0x7FFF;
}

void inicializar_juego(GameState *juego) {
    int i;

    juego->longitud = 4;

    for (i = 0; i < 4; i++) {
        juego->snake_x[i] = (LED_MATRIX_0_WIDTH / 2) - i;
        juego->snake_y[i] = LED_MATRIX_0_HEIGHT / 2;
    }

    juego->dir_x = 1;
    juego->dir_y = 0;
    juego->score = 0;
    juego->indice_color = 0;
    juego->color_actual = PALETA_COLORES[0];

    generar_manzana(juego);
}

void procesar_entrada(GameState *juego, unsigned int boton) {
    if (boton == DPAD_ARRIBA && juego->dir_y != 1) {
        juego->dir_x = 0;
        juego->dir_y = -1;
    } else if (boton == DPAD_ABAJO && juego->dir_y != -1) {
        juego->dir_x = 0;
        juego->dir_y = 1;
    } else if (boton == DPAD_IZQUIERDA && juego->dir_x != 1) {
        juego->dir_x = -1;
        juego->dir_y = 0;
    } else if (boton == DPAD_DERECHA && juego->dir_x != -1) {
        juego->dir_x = 1;
        juego->dir_y = 0;
    }
}

void mover_serpiente(GameState *juego) {
    int i;

    for (i = juego->longitud - 1; i >= 1; i--) {
        juego->snake_x[i] = juego->snake_x[i - 1];
        juego->snake_y[i] = juego->snake_y[i - 1];
    }

    juego->snake_x[0] += juego->dir_x;
    juego->snake_y[0] += juego->dir_y;
}

void generar_manzana(GameState *juego) {
    int i, x, y, choca;

    do {
        x = numero_aleatorio() % (LED_MATRIX_0_WIDTH - 1);
        y = numero_aleatorio() % (LED_MATRIX_0_HEIGHT - 1);

        choca = 0;
        for (i = 0; i < juego->longitud; i++) {
            if ((juego->snake_x[i] == x || juego->snake_x[i] == x + 1) &&
                (juego->snake_y[i] == y || juego->snake_y[i] == y + 1)) {
                choca = 1;
                break;
            }
        }
    } while (choca);

    juego->apple_x = x;
    juego->apple_y = y;
}

void verificar_manzana(GameState *juego) {
    long long hx = juego->snake_x[0];
    long long hy = juego->snake_y[0];
    long long cola_x, cola_y;
    int i;

    if ((hx == juego->apple_x || hx == juego->apple_x + 1) &&
        (hy == juego->apple_y || hy == juego->apple_y + 1)) {

        juego->score += 1;

        if (juego->longitud + 4 <= TAMANO_MAX) {
            cola_x = juego->snake_x[juego->longitud - 1];
            cola_y = juego->snake_y[juego->longitud - 1];
            for (i = 0; i < 4; i++) {
                juego->snake_x[juego->longitud + i] = cola_x;
                juego->snake_y[juego->longitud + i] = cola_y;
            }
            juego->longitud += 4;
        }

        juego->indice_color = (juego->indice_color + 1) % NUM_COLORES;
        juego->color_actual = PALETA_COLORES[juego->indice_color];

        generar_manzana(juego);
    }
}

int verificar_colisiones(GameState *juego) {
    int i;
    long long hx = juego->snake_x[0];
    long long hy = juego->snake_y[0];

    if (hx < 0 || hx >= LED_MATRIX_0_WIDTH ||
        hy < 0 || hy >= LED_MATRIX_0_HEIGHT) {
        return 1;
    }

    for (i = 1; i < juego->longitud; i++) {
        if (hx == juego->snake_x[i] && hy == juego->snake_y[i]) {
            return 1;
        }
    }

    return 0;
}