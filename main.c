/**
 * PROYECTO: PORTALCRAFT
 * Autores: Emmanuel Matarrita Pineda, Maria Paula Ureña Azofeifa y Carlos Bruno Diaz Cordoba.
 * Fecha de creacion: 25/11/26
*/

#include "mapa.h"
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

static int leerEntero(void);
static void jugar(struct mapa* mapa, struct banda* banda);

int main() {
    srand(time(NULL));

    int terminar=0;
    struct mapa* miMapa= calloc(1, sizeof(struct mapa));
    struct banda miBanda={0};

    while(!terminar){
        menu();
        int opcion=leerEntero();

        if(opcion==1){
            configurarMundo(miMapa);
            crearLugares(miMapa);
            if(miMapa->cantidadDeLugares<=0){
                printf(C_ROJO C_BOLD"No hay mundo, no se puede iniciar la banda.\n"C_RESET);
                free(miMapa);
                return 1;
            }

            miMapa->posicionBanda=rand()%miMapa->cantidadDeLugares;
            asignarActores(miMapa);
            asignarProyectos(miMapa);
            miMapa->pesoTotalProyectos=calcularPesoTotalMundo(miMapa);
            generarMapa(miMapa);
            asegurarComponenteConexa(miMapa);
            crearBanda(&miBanda);

            if(miBanda.integrantes==NULL){
                printf(C_ROJO C_BOLD"No se pudo crear la banda.\n"C_RESET);
                liberarMundo(miMapa);
                free(miMapa);
                return 1;
            }

            asignarSecundarias(miMapa, &miBanda);
            jugar(miMapa, &miBanda);

            liberarBanda(&miBanda);
            liberarMundo(miMapa);
            terminar=1;
        }else if(opcion==2){
            if(cargarPartida(miMapa, &miBanda)){
                jugar(miMapa, &miBanda);
                liberarBanda(&miBanda);
                liberarMundo(miMapa);
                terminar=1;
            }
        }else if(opcion==3){
            terminar=1;
        }else{
            printf(C_MAGENTA C_BOLD"Opcion invalida.\n"C_RESET);
        }
    }
    free(miMapa);
    return 0;
}

// Lee un entero de la consola; devuelve -1 si la entrada no es un numero.
static int leerEntero(void){
    int valor;
    if(scanf("%d", &valor)!=1){
        int c;
        while((c=getchar())!='\n' && c!=EOF){}
        return -1;
    }
    return valor;
}

static void menuTurno(void){
    printf(C_CIAN C_BOLD"\n##########################################\n"C_RESET);
    printf(C_AMARILLO C_BOLD"\n========"C_VERDE C_BOLD" ¿QUE SE LE ANTOJA HACER? "C_AMARILLO C_BOLD"========\n"C_RESET);
    printf(C_CIAN C_BOLD"\n##########################################\n"C_RESET);
    printf(C_CIAN"1."C_BLANCO C_BOLD" Ejecutar un proyecto\n"C_RESET);
    printf(C_CIAN"2."C_BLANCO C_BOLD" Viajar\n"C_RESET);
    printf(C_CIAN"3."C_BLANCO C_BOLD" Ver estado de la banda\n"C_RESET);
    printf(C_CIAN"4."C_BLANCO C_BOLD" Ver bienestar\n"C_RESET);
    printf(C_CIAN"5."C_BLANCO C_BOLD" Hacer una tarea secundaria\n"C_RESET);
    printf(C_CIAN"6."C_BLANCO C_BOLD" Guardar partida\n"C_RESET);
    printf(C_CIAN"7."C_BLANCO C_BOLD" Ver proyectos\n"C_RESET);
    printf(C_CIAN"8."C_BLANCO C_BOLD" Salir\n"C_RESET);
    printf(C_AMARILLO C_BOLD"Opcion: "C_RESET);
}
//SER FUNCION PARA SER MAS COMPACTOM Y SIMPLE EL MAIN
static void jugar(struct mapa* mapa, struct banda* banda){
    int salir=0;
    llegarAlLugar(mapa, banda);

    while(!salir){
        int estado=estadoJuego(mapa, banda);
        if(estado==1){
            printf(C_VERDE C_BOLD"\n¡VICTORIA!"C_BLANCO C_BOLD" Ya no quedan proyectos dañinos en el mundo, PERO la maldad nunca acaba.\n"C_RESET);
            break;
        }
        if(estado==-1){
            printf(C_ROJO C_BOLD"\nDERROTA:"C_BLANCO C_BOLD" la banda se quedo sin salud fisica o mental.\n"C_RESET);
            break;
        }


        menuTurno();
        int opcion=leerEntero();
        printf("\n");
        switch(opcion){
            case 1:
            evaluarProyectos(mapa, banda);
            if(eventoConductor(mapa)){
                llegarAlLugar(mapa,banda);
                eventoCuartoIntegrante(banda);
            }
            break;
            case 2: {
                int posicionAntes=mapa->posicionBanda;
                viajar(mapa, banda);
                if(mapa->posicionBanda!=posicionAntes){
                    if(eventoConductor(mapa)){
                        llegarAlLugar(mapa,banda);
                    }
                    eventoCuartoIntegrante(banda);
                }
                break;
            }
            case 3:
                mostrarBanda(banda);
                break;
            case 4: {
                struct lugar* actual=obtenerLugar(mapa, mapa->posicionBanda);
                if(actual!=NULL){
                    mostrarBienestarLugar(actual);
                }
                mostrarBienestarMundo(mapa);
                break;
            }
            case 5:
                evaluarSecundarias(mapa, banda);
                if(eventoConductor(mapa)){
                    llegarAlLugar(mapa,banda);
                    eventoCuartoIntegrante(banda);
                }
                break;
            case 6:
            guardarPartida(mapa, banda);
            break;

            case 7:
            verProyectos(mapa, banda);
            break;

            case 8:
                salir=1;
                break;
            default:
                printf(C_MAGENTA C_BOLD"Opcion invalida.\n"C_RESET);
        }
    }
}
//UN SALUDO: att: Sander
//una, un uh... UN SALUDO A LA GRASAAA: att:Marciano