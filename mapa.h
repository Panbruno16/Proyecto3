/**
 * PROYECTO: PORTALCRAFT
 * Autores: Emmanuel Matarrita Pineda, Maria Paula Ureña Azofeifa y Carlos Bruno Diaz Cordoba.
 * Fecha de creacion: 25/11/26
*/

#ifndef MAPA_H
#define MAPA_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Colores
#define C_RESET    "\033[0m"
#define C_BOLD     "\033[1m"
#define C_ROJO     "\033[31m"
#define C_VERDE    "\033[32m"
#define C_AMARILLO "\033[33m"
#define C_MAGENTA  "\033[35m"
#define C_CIAN     "\033[36m"
#define C_BLANCO   "\033[1;37m"
#define C_GRIS     "\033[90m"


/* Probabilidad (en %) de que aparezca el conductor al llegar a un lugar */
#define PROB_EVENTO_CONDUCTOR 10

/**
 * Structs y datos
 */

struct mapa {
    int cantidadDeLugares;
    int matrizPortales[200][200];    
    int densidadDePortales;
    int posicionBanda;
    int pesoTotalProyectos;
    struct lugar* listaLugares;
};

struct lugar {
    char nombre[50];
    struct actor* listaDeActores;
    int pesoInicialProyectos;
    struct proyecto* listaDeProyectos;
    struct secundaria* listaDeSecundarias;
    struct lugar* siguiente;
};


struct banda {
    struct persona* integrantes;
    int saludMentalBanda;
    int saludFisicaBanda;
    int misionActual;
    int turnosTemporal;
    struct secundaria* listaSecundarias;
};

struct persona {
    char nombre[50];
    char profesion[50];
    int saludMental;
    int saludFisica;
    int esTemporal;
    struct emocion* listaEmociones;
    struct persona* siguiente;
};

struct emocion{
    char nombre[30];
    int valor;
    int esNegativa;
    struct emocion* siguiente;
};

struct actor {
    char nombre[50];
    int dannoMental;
    int dannoFisico;
    struct actor* siguiente;
};

struct proyecto {
    char nombre[50];
    int dannoBienestar;
    int saludMentalRequerida;
    int lugarDestino;
    int aceptado;
    struct proyecto* siguiente;
};

struct secundaria {
    char nombre[50];
    char profesionRequerida[50];
    int recompensaMental;
    int recompensaFisica;
    struct secundaria* siguiente;
};

//Funciones

/**
 * Muestra el menu principal del juego.
 */
void menu();


/**
 * Genera la matriz de adyacencia aleatoria con los portales y sus pesos.
 */
void generarMapa(struct mapa* mapa);

/**
 * Lee el archivo lugares.txt y crea la lista enlazada de lugares.
 */
void crearLugares(struct mapa* mapa);

/**
 * Muestra un resumen de los primeros lugares y sus portales (para pruebas).
 */
void mostrarResumenMundo(struct mapa* mapa);

/**
 * Asegura que el mapa sea conexo creando portales adicionales si es necesario.
 */
void asegurarComponenteConexa(struct mapa* mapa);

/**
 * Recorre el mapa desde un nodo inicial y marca los nodos visitados.
 */
void recorrerMapa(struct mapa* mapa, int nodoInicio, int* visitados);

/**
 * Crea una banda con 3 integrantes y asigna profesiones aleatorias desde el archivo profesiones.txt.
 */
void crearBanda(struct banda* banda);

/**
 * Calcula la distancia mínima entre todos los lugares usando el algoritmo de Dijkstra.
 */
void calcularDijkstra(struct mapa* mapa, int origen, int distancia[], int anteriores[]);

/**
 * Asigna las emociones a cada Integrante de la banda de manera enlistada. 
 */

void asignarEmociones(struct persona* persona);

/**
 * Mostrar emociones de cada persona integrante en la banda. 
 */
void mostrarEmociones(struct persona* persona);

/**
 * Funcion que se usa para calcular la salud mental en general.
 */

 int calcularSaludMental(struct persona* persona);

/**
 * Lee el catalogo de actores para poder determinar el catalogo del mismo y usarse para asignar con una probabilidad en cada lugar. 
 */
int leerCatalogoActores(struct actor catalogo[], int capacidad);

/**
 * Hace la asignacion de los actores en lugar con una probabilidad que haya 1 o 0 actores en cada lugar. 
 */
void asignarActores(struct mapa* mapa);

/**
 * funcion momentanea que muestra los actores de un lugar.
 */
void mostrarActores(struct mapa* mapa);

/**
 * funcion para leer un catalogo de proyectos y asi poder usarlos despues en asignarProyectos.
 */
int leerCatalogoProyectos(struct proyecto catalogo[], int capacidad);

/**
 * Funcion para poder asignar los proyectos en distintos lugares, tienen nombre, dañobienestar, saludrequerida y destino. 
 */
void asignarProyectos(struct mapa* mapa);

/**
 * Funcion para mostrar los proyectos y sus asiganciones.
 */
void mostrarProyectos(struct mapa* mapa);

/**
 * Funcion para obtener el lugar de donde esta la banda y ser apoyada en la funcion de llegarAlLugar
 */
struct lugar* obtenerLugar(struct mapa* mapa, int posicion);

/**
 * Funcion calcular la llegada a un lugar.
 */
void llegarAlLugar(struct mapa* mapa, struct banda* banda);

/**
 * funcion para calcular los pesos de proyectos de unb lugar.
 */
int calcularPesoProyectos(struct lugar* lugar);

/**
 * Funcion para calcular el peso de proyectos en todo el mapa. 
 */
int calcularPesoTotalMundo(struct mapa* mapa);

/**
 * Funcion que muestra el indice de bienestar en todo el mapa.
 */
void mostrarBienestarMundo(struct mapa* mapa);

/**
 * Funcion para calcular el bienestar de un lugar.
 */
int calcularBienestarLugar(struct lugar* lugar);

/**
 * Funcion para mostrar el porcentaje del bienestar en un lugar.
 */
void mostrarBienestarLugar(struct lugar* lugar);

/**
 * Funcion que se usa para colocar un integrante al azar para quitarle su debida vida por parte del actor. 
 */
struct persona* integranteAlAzar(struct banda* banda);

/**
 * Funcion que se usa para ataque del actor, para que le quite salud mental y fisica a uno de los integrantes. 
 */
void atacarPorActores(struct mapa* mapa, struct banda* banda);


/**
 * Suma la salud mental y fisica de los integrantes y actualiza los totales de la banda.
 */
void recalcularTotalesBanda(struct banda* banda);

/**
 * Lista los proyectos ejecutables en el lugar actual (su lugarDestino es la posicion de la banda),
 * deja elegir uno y llama a ejecutarProyecto.
 */
void evaluarProyectos(struct mapa* mapa, struct banda* banda);

/**
 * Funcion que permite leer un catalogo de secundarias y asi poder asignarlas a la banda.
 */
int leerCatalogoSecundarias(struct secundaria catalogo[], int capacidad);

/**
 * Funcion que permite agreagar las secundarias a la banda y asi poder tener mas salud mental y fisica.
 */
void asignarSecundarias(struct mapa* mapa, struct banda* banda);

/**
 * Funcion que evalua las secundarias que tiene la banda y permite elegir una para ejecutarla, asi poder aumentar la salud mental y fisica de la banda.
 */
void evaluarSecundarias(struct mapa* mapa, struct banda* banda);

/**
 * Ejecuta un proyecto: el lider (mayor salud mental) paga, el proyecto se borra de su lugar de origen
 * y se recalculan los totales.
 */
void ejecutarProyecto(struct mapa* mapa, struct banda* banda, struct proyecto* proyecto, struct lugar* lugarOrigen);

/**
 * Muestra los portales de salida, permite elegir uno y mueve a la banda cobrando el costo del portal.
 */
void moverBanda(struct mapa* mapa, struct banda* banda);

/**
 * Devuelve 1 si el mundo no tiene proyectos (victoria), -1 si la banda no tiene salud fisica (derrota), 0 si el juego sigue.
 */
int estadoJuego(struct mapa* mapa, struct banda* banda);

/**
 * Muestra la salud de la banda y de cada integrante.
 */
void mostrarBanda(struct banda* banda);

/**
 * Libera toda la memoria dinamica del mundo (lugares, actores y proyectos).
 */
void liberarMundo(struct mapa* mapa);

/**
 * Libera toda la memoria dinamica de la banda (integrantes y emociones).
 */
void liberarBanda(struct banda* banda);

/**
 * Evento aleatorio: con PROB_EVENTO_CONDUCTOR% de probabilidad aparece un conductor que ofrece llevar
 * a la banda en carro a uno de hasta tres lugares que tienen proyectos. Devuelve 1 si la banda
 * acepto y fue movida (el llamador debe hacer llegarAlLugar), 0 si no hubo evento o lo rechazo.
 */
int eventoConductor(struct mapa* mapa);

/**
 * Funcion que verifica si algun integrante de la banda ha muerto y lo elimina de la lista. 
 */
void verificarMuertes(struct banda* banda);

/**
 * Funcion para viajar entre lugares.
 */
void viajar(struct mapa* mapa, struct banda* banda);

/**
 * funcion para contar los integrantes de la banda. 
 */
int contarIntegrantes(struct banda* banda);

/**
 * funcion para configurar el mundo con una cantidad de lugares y densidad de portales. 
 */
void configurarMundo(struct mapa* mapa);

/**
 * Funcion para guardar el estado del juego en un archivo. 
 */
void guardarPartida(struct mapa* mapa, struct banda* banda);

/**
 * Funcion para cargar el estado del juego desde un archivo. 
 */
int cargarPartida(struct mapa* mapa, struct banda* banda);

/**
 * Funcion para hacer un evento del cuarto integrante.
 */
void eventoCuartoIntegrante(struct banda* banda);

/**
 * funcion que permite ver los proyectos actuales y pendientes.
 */
void verProyectos(struct mapa* mapa, struct banda* banda);
#endif // MAPA_H