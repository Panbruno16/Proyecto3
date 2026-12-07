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
                printf("No hay mundo, no se puede iniciar la banda.\n");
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
                printf("No se pudo crear la banda.\n");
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
            printf("Opcion invalida.\n");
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
    printf("\n##########################################\n");
    printf("\n######## ¿QUE SE LE ANTOJA HACER? ########\n");
    printf("\n##########################################\n");
    printf("1. Ejecutar un proyecto\n");
    printf("2. Viajar\n");
    printf("3. Ver estado de la banda\n");
    printf("4. Ver bienestar\n");
    printf("5. Hacer una tarea secundaria\n");
    printf("6. Guardar partida\n");
    printf("7. Salir\n");
    printf("Opcion: ");
}
//SER FUNCION PARA SER MAS COMPACTOM Y SIMPLE EL MAIN
static void jugar(struct mapa* mapa, struct banda* banda){
    int salir=0;
    llegarAlLugar(mapa, banda);

    while(!salir){
        int estado=estadoJuego(mapa, banda);
        if(estado==1){
            printf("\n¡VICTORIA! Ya no quedan proyectos dañinos en el mundo.\n");
            break;
        }
        if(estado==-1){
            printf("\nDERROTA: la banda se quedo sin salud fisica o mental.\n");
            break;
        }

        if(eventoConductor(mapa)){
            llegarAlLugar(mapa,banda);
            eventoCuartoIntegrante(banda);
        }

        menuTurno();
        int opcion=leerEntero();
        switch(opcion){
            case 1:
            evaluarProyectos(mapa, banda);
            break;
            case 2: {
                int posicionAntes=mapa->posicionBanda;
                viajar(mapa, banda);
                if(mapa->posicionBanda!=posicionAntes){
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
                break;
            case 6:
            guardarPartida(mapa, banda);
            break;
            case 7:
                salir=1;
                break;
            default:
                printf("Opcion invalida.\n");
        }
    }
}
//UN SALUDO: att: Sander
//una, un uh... UN SALUDO A LA GRASAAA: att:Marciano