#include <stdio.h>
#include <stdlib.h>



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
/*
NOTAS: Ya quedo todo lo de hardware y registro en memoria, ya hay macros directo al dpad que te dicen si es arriba, abajo etc...

*/
//////////////////////////////////HARDWARE.C////////////////////////////////////////
//FUNCIONES DPAD
unsigned int leer_dpad(){
    volatile unsigned int* ptr_dpad=(volatile unsigned int*)D_PAD_0_BASE;
    if (*ptr_dpad!=0)
    {
        return 1;
    }else if(*(ptr_dpad+1) != 0)
    {
        return 2;
    }else if(*(ptr_dpad+2) !=0){
        return 3;
    }else if(*(ptr_dpad+3) != 0){
        return 4;
    }
    return 0;

}

//FUNCIONES SWTICHES
unsigned int leer_switch(){
    volatile unsigned int* ptr_switches = (volatile unsigned int*)SWITCHES_0_BASE;
    return(*ptr_switches & 0x1);
}

//FUNCIONES LEDS
void prender_led(int x, int y, unsigned int color) {
    if (x >= 0 && x < LED_MATRIX_0_WIDTH && y >= 0 && y < LED_MATRIX_0_HEIGHT) {
        volatile unsigned int* xy_led = (volatile unsigned int*)LED_MATRIX_0_BASE;
        xy_led += x + (y * LED_MATRIX_0_WIDTH);
        *xy_led = color;
    }
}
//Limpiar tablero
void limpiar_pantalla(){
    volatile unsigned int* borrar_matrix = (volatile unsigned int*)LED_MATRIX_0_BASE;
    int i = 0;
    while (i<LED_MATRIX_0_WIDTH*LED_MATRIX_0_HEIGHT)
    {
        *borrar_matrix = 0x00000000;
        borrar_matrix++;
        i++;
    }
}


//Dibujar serpiente
void dibujar_serpiente(GameState *snake){

    for (int i = 0; i < snake->longitud; i++)
    {
        prender_led(*(snake->snake_x+i),*(snake->snake_y+i),snake->color_actual);
    }

}

//Dibujar manzana
void dibujar_manzana(int x, int y){
    prender_led(x,y,COLOR_MANZANA);
    prender_led(x,y+1,COLOR_MANZANA);
    prender_led(x+1,y,COLOR_MANZANA);
    prender_led(x+1,y+1,COLOR_MANZANA);


}



    

int main() {
   
    return 0;
}