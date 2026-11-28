#ifndef CONFIG_H
#define CONFIG_H

// --- DIRECCIONES MMIO RIPES ---
#define LED_MATRIX_0_BASE   0xf0000000
#define LED_MATRIX_0_WIDTH  35
#define LED_MATRIX_0_HEIGHT 25
#define D_PAD_0_BASE        0xf0000dac
#define SWITCHES_0_BASE     0xf0000dcc // Verifica esta dirección en tu pestaña I/O de Ripes

// --- CONSTANTES DEL JUEGO ---
#define TAMANO_MAX    100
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

// --- ESTRUCTURA DE ESTADO COMPARTIDA ---
typedef struct {
    int snake_x[TAMANO_MAX];
    int snake_y[TAMANO_MAX];
    int longitud;
    int dir_x;
    int dir_y;
    int apple_x;
    int apple_y;
    
    // Campos para tus implementaciones especiales
    unsigned int color_actual; // Especial 1: Color vigente de la serpiente
    int indice_color;          // Especial 1: Posición en PALETA_COLORES
    int score;                 // Especial 2: Contador de manzanas comidas
} GameState;

#endif