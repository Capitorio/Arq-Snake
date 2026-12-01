
    //DEFINES DE LEDS
    #define LED_MATRIX_0_BASE (0xf0000000)
    #define LED_MATRIX_0_SIZE (0xdac)
    #define LED_MATRIX_0_WIDTH (0x23)
    #define LED_MATRIX_0_HEIGHT (0x19)

    //DEFINES DE SWITCHES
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

    #define DPAD_NINGUNO   0
    #define DPAD_ARRIBA    1
    #define DPAD_ABAJO     2
    #define DPAD_IZQUIERDA 3
    #define DPAD_DERECHA   4


    #define RETARDO 100000

    // Paleta de colores
    static const unsigned int PALETA_COLORES[NUM_COLORES] = {
        0x00FF0000, // 0: Rojo 
        0x000000FF, // 1: Azul
        0x00FFFF00, // 2: Amarillo
        0x0000FFFF, // 3: Cian
        0x00FF00FF, // 4: Magenta
        0x00FFFFFF  // 5: Blanco
    };

    // ESTRUCTURA DE ESTADO COMPARTIDA
    typedef struct {
        int snake_x[TAMANO_MAX];
        int snake_y[TAMANO_MAX];
        int longitud;
        int dir_x;
        int dir_y;
        int apple_x;
        int apple_y;
        unsigned int color_actual;
        int indice_color;
        int score;
    }GameState;
    GameState juego;
    void generar_manzana(GameState *juego);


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
        int hx = juego->snake_x[0];
        int hy = juego->snake_y[0];
        int cola_x, cola_y;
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
        int hx = juego->snake_x[0];
        int hy = juego->snake_y[0];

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


        

    int main() {
        
        int game_over = 0;
        int i;
        volatile int d;

        inicializar_juego(&juego);

        while (1) {
            if (game_over) {
                // Espera a que el Switch 0 se active para reiniciar
                if (leer_switch() == 1) {
                    inicializar_juego(&juego);
                    game_over = 0;
                }
                continue;
            }

            // 1. Dibujar el estado actual primero
            limpiar_pantalla();
            dibujar_manzana(juego.apple_x, juego.apple_y);
            dibujar_serpiente(&juego);

            // 2. Esperar el retardo del fotograma
            for (i = 0; i < RETARDO; i++) {
                d = i;
            }

            // 3. Leer controles y actualizar lógica para el siguiente cuadro
            procesar_entrada(&juego, leer_dpad());
            mover_serpiente(&juego);
            verificar_manzana(&juego);

            if (verificar_colisiones(&juego) == 1) {
                game_over = 1;
            }
        }

        return 0;
    }

