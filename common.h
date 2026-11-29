#ifndef CONFIG_H
#define CONFIG_H

// --- DIRECCIONES MMIO RIPES ---
//DEFINES DE LEDS
#define LED_MATRIX_0_BASE (0xf0000000)
#define LED_MATRIX_0_SIZE (0xdac)
#define LED_MATRIX_0_WIDTH (0x23)
#define LED_MATRIX_0_HEIGHT (0x19)

//DEFINES SWITCHES
#define SWITCHES_0_BASE (0xf0000dbc)
#define SWITCHES_0_SIZE (0x4)
#define SWITCHES_0_N (0x8)

//DEFINES DEL DPAD
#define D_PAD_0_BASE (0xf0000dac)
#define D_PAD_0_SIZE (0x10)
#define D_PAD_0_UP_OFFSET (0x0)
#define D_PAD_0_UP (0xf0000dac)
#define D_PAD_0_DOWN_OFFSET (0x4)
#define D_PAD_0_DOWN (0xf0000db0)
#define D_PAD_0_LEFT_OFFSET (0x8)
#define D_PAD_0_LEFT (0xf0000db4)
#define D_PAD_0_RIGHT_OFFSET (0xc)
#define D_PAD_0_RIGHT (0xf0000db8)


//CONSTANTES DEL JUEGO
#define TAMANO_MAX    (25*35)-1
#define COLOR_NEGRO   0x00000000
#define COLOR_MANZANA 0x0000FF00 // Verde (Rúbrica)
#define NUM_COLORES   6

// Paleta para Especial 1 (Inicia en Rojo por rúbrica, luego rota)
static const unsigned int PALETA_COLORES[NUM_COLORES] = {
    0x00FF0000, // 0: Rojo (Inicial)
    0x000000FF, // 1: Azul
    0x00FFFF00, // 2: Amarillo
    0x0000FFFF, // 3: Cian
    0x00FF00FF, // 4: Magenta
    0x00FFFFFF  // 5: Blanco
};

// ESTRUCTURA DE ESTADO COMPARTIDA
typedef struct {
    long long snake_x[TAMANO_MAX];
    long long snake_y[TAMANO_MAX];
    int longitud;
    int dir_x;
    int dir_y;
    int apple_x;
    int apple_y;
    

    unsigned int color_actual; // Especial 1: Color vigente de la serpiente
    int indice_color;          // Especial 1: Posición en PALETA_COLORES
    int score;                 // Especial 2: Contador de manzanas comidas
} GameState;

#define DPAD_NINGUNO   0
#define DPAD_ARRIBA    1
#define DPAD_ABAJO     2
#define DPAD_IZQUIERDA 3
#define DPAD_DERECHA   4

#endif