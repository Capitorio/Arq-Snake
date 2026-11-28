#include<stdio.h>
#include<stdlib.h>
#include "common.h"
//FUNCIONES DPAD
unsigned int leer_dpad(){
    volatile unsigned int* ptr_dpad=(volatile unsigned int*)D_PAD_0_BASE;
    return *ptr_dpad;
}

//FUNCIONES SWTICHES
unsigned int leer_switch(){
    volatile unsigned int* ptr_switches = (volatile unsigned int*)SWITCHES_0_BASE;
    return(*ptr_switches & 0x1);
}

//FUNCIONES LEDS
void prender_led(int x, int y, unsigned int color) {
    volatile unsigned int* xy_led = (volatile unsigned int*)LED_MATRIX_0_BASE;
    xy_led+=y+(x*LED_MATRIX_0_WIDTH);
    *xy_led=color;

}
