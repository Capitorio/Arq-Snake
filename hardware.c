#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "hardware.h"

//FUNCIONES de DPAD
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

//FUNCIONES de SWTICHES
unsigned int leer_switch(){
    volatile unsigned int* ptr_switches = (volatile unsigned int*)SWITCHES_0_BASE;
    return(*ptr_switches & 0x1);
}

//FUNCIONES de LEDS
void prender_led(int x, int y, unsigned int color) {
    if (x >= 0 && x < LED_MATRIX_0_WIDTH && y >= 0 && y < LED_MATRIX_0_HEIGHT) {
        volatile unsigned int* xy_led = (volatile unsigned int*)LED_MATRIX_0_BASE;
        xy_led += x + (y * LED_MATRIX_0_WIDTH);
        *xy_led = color;
    }
}
//Limpiar el tablero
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


//Dibujar la serpiente
void dibujar_serpiente(GameState *snake){

    for (int i = 0; i < snake->longitud; i++)
    {
        prender_led(*(snake->snake_x+i),*(snake->snake_y+i),snake->color_actual);
    }

}

//Dibujar la manzana
void dibujar_manzana(int x, int y){
    prender_led(x,y,COLOR_MANZANA);
    prender_led(x,y+1,COLOR_MANZANA);
    prender_led(x+1,y,COLOR_MANZANA);
    prender_led(x+1,y+1,COLOR_MANZANA);


}