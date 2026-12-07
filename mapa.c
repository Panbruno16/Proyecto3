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

void menu(){
    printf("\n##########################################\n");
    printf("\n########### BIENVENIDO A PORTALCRAFT ###########\n");
    printf("\n##########################################\n");
    printf("1. Iniciar juego\n");
    printf("2. Cargar juego\n");
    printf("3. Salir\n");
    printf("Opcion: ");
}

void generarMapa(struct mapa* mapa){
    //mapa->cantidadDeLugares= 100 + rand() % 101;
    int n=mapa->cantidadDeLugares;
    for(int i=0; i<mapa->cantidadDeLugares; i++){
        for (int j=0; j<mapa->cantidadDeLugares; j++){
            mapa->matrizPortales[i][j] = 0;
        }
    }
    for(int i=0; i<mapa->cantidadDeLugares; i++){
        for (int j=0; j<mapa->cantidadDeLugares; j++){
            if(i!=j){
                int probabilidad = rand() % 100;
                if(probabilidad < mapa->densidadDePortales){
                    mapa->matrizPortales[i][j] = 1 + rand() % 50;
                }
            }
        }
    }

    for(int i=0; i<n; i++){
        int tieneSalida = 0;
        int tieneLlegada = 0;
        for(int j=0; j<n; j++){
            if(mapa->matrizPortales[i][j] > 0){
                tieneSalida = 1;
            }
            if(mapa->matrizPortales[j][i] > 0){
                tieneLlegada = 1;
            }
        }

        if(tieneSalida==0){
            int destinoAzar= rand()%n;
            while(destinoAzar==i){
                destinoAzar= rand()%n;
        }
        //printf("DEBUG: El lugar %d no tenia salida. Creando portal al lugar %d\n", i, destinoAzar);

        mapa->matrizPortales[i][destinoAzar] = 1 + rand() % 50;
        }
        if(tieneLlegada==0){
            int origenAzar= rand()%n;
            while(origenAzar==i){
                origenAzar= rand()%n;
            }
            mapa->matrizPortales[origenAzar][i] = 1 + rand() % 50;
        }
    }
}

void crearLugares(struct mapa* mapa){

    FILE* archivo= fopen("lugares.txt", "r");
    if(archivo==NULL){
        printf("Error al abrir el archivo lugares.txt");
        printf("No se puede crear un mundo sin los lugares\n");
        mapa->cantidadDeLugares= 0;
        return;
    }


    mapa->listaLugares= NULL;
    struct lugar* ultimoLugar= NULL;
    char nombreLeido[50];
    int contador=0;

    while(fgets(nombreLeido, sizeof(nombreLeido), archivo) != NULL && contador < mapa->cantidadDeLugares){
        nombreLeido[strcspn(nombreLeido, "\n")] = 0;
        if(strlen(nombreLeido)==0){
            continue;
        } 
        struct lugar* nuevoLugar= calloc(1, sizeof(struct lugar));
        strcpy(nuevoLugar->nombre, nombreLeido);

        nuevoLugar->listaDeActores= NULL;
        nuevoLugar->listaDeProyectos= NULL;
        nuevoLugar->siguiente= NULL;

        if(mapa->listaLugares==NULL){
            mapa->listaLugares= nuevoLugar;
            ultimoLugar= nuevoLugar;
        } else {
            ultimoLugar->siguiente= nuevoLugar;
            ultimoLugar= nuevoLugar;
        }
        contador++;
    }
    fclose(archivo);
    if(contador < mapa->cantidadDeLugares){
        printf("Advertencia: No se encontraron suficientes lugares en el archivo lugares.txt. Ajustando cantidad a %d.\n", contador);
        mapa->cantidadDeLugares= contador;
    }
}

int leerCatalogoSecundarias(struct secundaria catalogo[], int capacidad){
    FILE* archivo=fopen("secundarias.txt", "r");
    if (archivo==NULL){
        printf("Error al abrir las secundarias, no se pudo crear el mundo\n");
        return 0;
    }
    int total=0;
    char linea[100];
    while(fgets(linea, 100, archivo)!=NULL){
        linea[strcspn(linea, "\n")]=0;
        if(strlen(linea)==0){
            continue;
        }
        if(total>= capacidad){
            break;
        }
        if(sscanf(linea,"%49[^,], %49[^,], %d, %d", 
            catalogo[total].nombre,
            catalogo[total].profesionRequerida,
            &catalogo[total].recompensaMental,
            &catalogo[total].recompensaFisica
        )==4){
            total++; 
        }
    }
    fclose(archivo);
    if(total==0){
        printf("No se encontraron secundarias validas.\n");
    }
    return total; 
}

void asignarSecundarias(struct mapa* mapa, struct banda* banda){
    struct secundaria catalogo[100];
    int total=leerCatalogoSecundarias(catalogo, 100);
    if(total==0){
        printf("No hay tareas en secundarias.txt\n");
        return;
    }
    int asignadas=0;
    struct lugar* lugarActual= mapa->listaLugares;
    while(lugarActual != NULL){
        if(rand()%100<50){
            int validos[100];
            int nv=0;
            for(int i=0; i<total; i++){
                struct persona* integrante= banda->integrantes;
                while(integrante!=NULL){
                    if(strcmp(integrante->profesion, catalogo[i].profesionRequerida)==0){
                        validos[nv]=i;
                        nv++;
                        break;
                    }
                    integrante=integrante->siguiente;
                }
            }
            if(nv>0){
                struct secundaria* elegido= &catalogo[validos[rand()%nv]];
                struct secundaria* nuevo = calloc(1, sizeof(struct secundaria));
                strcpy(nuevo->nombre, elegido->nombre);
                strcpy(nuevo->profesionRequerida, elegido->profesionRequerida);
                nuevo->recompensaMental = elegido->recompensaMental;
                nuevo->recompensaFisica = elegido->recompensaFisica;
                nuevo->siguiente= lugarActual->listaDeSecundarias;
                lugarActual->listaDeSecundarias= nuevo;
                asignadas++;
            }
        }
        lugarActual= lugarActual->siguiente;
    }
    printf("Se asignaron %d tareas secundarias en el mundo.\n", asignadas);
}

void mostrarResumenMundo(struct mapa* mapa){
    printf("Resumen del mundo generado:\n");
    printf("Cantidad de lugares: %d\n", mapa->cantidadDeLugares);
    printf("Densidad de portales: %d%%\n", mapa->densidadDePortales);

    printf("Primeros 20 lugares y sus portales de salida:\n");
    struct lugar* lugarActual= mapa->listaLugares;
    int i=0;
    while(lugarActual != NULL && i < 20){
        printf("Lugar %d: %s-> ", i, lugarActual->nombre);
        int portales=0;
        for(int j=0; j<mapa->cantidadDeLugares; j++){
            if(mapa->matrizPortales[i][j] > 0){
                printf("[Portal al indice %d, peso %d]", j, mapa->matrizPortales[i][j]);
                portales++;
            }
        }
        if(portales==0){
            printf("No hay portales de salida desde este lugar.");
        }
        printf("\n");
        lugarActual= lugarActual->siguiente;
        i++;
    }
    printf("... (y más lugares no mostrados)\n");
}

void recorrerMapa(struct mapa* mapa, int nodoInicio, int* visitados){
    int n= mapa->cantidadDeLugares;
    int cola[200];
    int frente=0; 
    int final=0;

    visitados[nodoInicio]=1;
    cola[final]= nodoInicio;
    final++;

    while(frente < final){
        int w= cola[frente];
        frente++;

        for(int j=0; j<n; j++){
            if(mapa->matrizPortales[w][j] > 0 && visitados[j]==0){
                visitados[j]=1;
                cola[final]= j;
                final++;
            }
        }
    }
}

void asegurarComponenteConexa(struct mapa* mapa){
    int n= mapa->cantidadDeLugares;
    int* visitados= calloc(n, sizeof(int));
    int portalesCreados=0;

    recorrerMapa(mapa, 0, visitados);
    for(int i = 1; i<n; i++){
        if(visitados[i]==0){
            mapa->matrizPortales[0][i] = 1 + rand() % 50;
            portalesCreados++;
        }
    }
    for(int i =1; i<n; i++){
        for(int k=0; k<n; k++){
            visitados[k]=0;
        }
        recorrerMapa(mapa, i, visitados);
        if(visitados[0]==0){
            mapa->matrizPortales[i][0] = 1 + rand() % 50;
            portalesCreados++;
        }
    }
    free(visitados);
    /**
     if(portalesCreados>0){
        printf("Se crearon %d portales adicionales para asegurar que el mapa sea conexo.\n", portalesCreados);
    } else {
        printf("El mapa ya era conexo. No se crearon portales adicionales.\n");
    }*/
}

void crearBanda(struct banda* banda){
    char nombreProfesion[10][50];
    int totalProfesiones=0;

    FILE* archivo= fopen("profesiones.txt", "r");
    if(archivo==NULL){
        printf("Error al abrir el archivo profesiones.txt");
        printf("No se puede crear una banda sin profesiones\n");
        banda->integrantes= NULL;
        return;
    }else{
        char linea[50];
        while(fgets(linea, 50, archivo) != NULL && totalProfesiones<10){
            linea[strcspn(linea, "\n")] = 0;
            if(strlen(linea)>0){
                strcpy(nombreProfesion[totalProfesiones], linea);
                totalProfesiones++;
            }
        }
        fclose(archivo);
    }

    if(totalProfesiones==0){
        printf("No se encontraron profesiones validas en el archivo profesiones.txt\n");
        banda->integrantes= NULL;
        return;
    }
    if(totalProfesiones<3){
        printf("Error: No hay suficientes profesiones para crear una banda completa.");
        banda->integrantes= NULL;
        return;
    }


    int profesionesUsadas[10] = {0};
    banda->integrantes= NULL;
    struct persona* ultimo= NULL;
    for(int i = 0; i<3; i++){
        struct persona* nuevo= calloc(1, sizeof(struct persona));
        sprintf(nuevo->nombre, "Integrante %d", i+1);
        int indiceProfesion;
        do{
            indiceProfesion= rand() % totalProfesiones;
        }while(profesionesUsadas[indiceProfesion]==1);

        profesionesUsadas[indiceProfesion]=1;
        strcpy(nuevo->profesion, nombreProfesion[indiceProfesion]);

        asignarEmociones(nuevo);

        nuevo->saludMental= calcularSaludMental(nuevo);
        nuevo->saludFisica= 50 + rand() % 51;
        nuevo->siguiente= NULL;

        if(banda->integrantes==NULL){
            banda->integrantes= nuevo;
            ultimo= nuevo;
        } else {
            ultimo->siguiente= nuevo;
            ultimo= nuevo;
        }
    }
    recalcularTotalesBanda(banda);
    banda->misionActual= 0;
    banda->listaSecundarias= NULL;

    printf("Banda creada con 3 integrantes:\n");
    struct persona* actual= banda->integrantes;
    while(actual != NULL){
        printf(" - %s (Profesión: %s) | Salud mental: %d | Salud Fisica: %d\n", actual->nombre, actual->profesion, actual->saludMental, actual->saludFisica);
        printf("Emociones: ");
        mostrarEmociones(actual);
        printf("\n");
        actual= actual->siguiente;
    }
}

void asignarEmociones(struct persona* persona){
    if(persona==NULL){
        return;
    }
    char nombreEmocion[5][30];
    int totalEmociones=0;

    FILE* archivo= fopen("emociones.txt", "r");
    if(archivo==NULL){
        printf("Error al abrir el archivo emociones.txt");
        printf("No se pueden asignar emociones sin el archivo\n");
        return;
    }
    char linea[30];
    while(fgets(linea, 30, archivo) != NULL && totalEmociones <5){
        linea[strcspn(linea, "\n")]=0;
        if(strlen(linea)>0){
            strcpy(nombreEmocion[totalEmociones], linea);
            totalEmociones++;
        }
    }
    fclose(archivo);

    if(totalEmociones==0){
        printf("No se encontraron emociones validas en el archivo emociones.txt\n");
        return;
    }
    for(int i=0; i <totalEmociones; i++){
        struct emocion* nueva= calloc(1, sizeof(struct emocion));
        strcpy(nueva->nombre, nombreEmocion[i]);
        nueva->valor= 5 + rand() % 16;
        if (strcmp(nueva->nombre, "Felicidad")==0 || strcmp(nueva->nombre, "Disciplina")==0){
            nueva->esNegativa= 0;
        } else {
            nueva->esNegativa= 1;
        }
        nueva->siguiente= persona->listaEmociones;
        persona->listaEmociones= nueva;
    }
}

int calcularSaludMental(struct persona* persona){
    int sumaPositivas=0;
    int sumaNegativas=0;
    
    struct emocion* actual=persona->listaEmociones;
    while(actual!=NULL){
        if(actual->esNegativa==0){
            sumaPositivas=sumaPositivas+actual->valor;
        }else{
            sumaNegativas=sumaNegativas+actual->valor;
        }
        actual=actual->siguiente;
    }
    int bono=0;
    if(strcmp(persona->profesion,"Programador")==0|| 
       strcmp(persona->profesion,"Filosofo")==0||
       strcmp(persona->profesion,"Contador")==0||
       strcmp(persona->profesion,"Profesor")==0||
       strcmp(persona->profesion,"Ingeniero")==0){
        bono=10;
    }else if(strcmp(persona->profesion,"Albañil")==0||
             strcmp(persona->profesion,"Carpintero")==0){
        bono=-5;
    }
    int salud=60+bono+sumaPositivas-(sumaNegativas/2);
    if(salud>150){
        salud=150;
    }
    if(salud<0){
        salud=0;
    }
    return salud;
}

void mostrarEmociones(struct persona* persona){
    struct emocion* actual = persona->listaEmociones;
    if(actual==NULL){
        printf("No hay emociones asignadas a %s\n", persona->nombre);
        return;
    }
    while(actual != NULL){
        printf("[%s: %d, %s]",
        actual->nombre,
        actual->valor,
        actual->esNegativa == 1 ? "Negativa" : "Positiva");
        actual=actual->siguiente;
    }
}

void calcularDijkstra(struct mapa* mapa, int origen, int distancia[], int anteriores[]){
    int n  = mapa->cantidadDeLugares;
    int visitado[200];
    for(int i=0; i<n; i++){
        distancia[i]= INT_MAX;
        visitado[i]= 0;
        anteriores[i]= -1;
    }
    distancia[origen]= 0;

    for(int i=0; i<n; i++){
        int W = -1;
        int minDistancia = INT_MAX;
        for(int j=0; j<n; j++){
            if(visitado[j]==0 && distancia[j]<minDistancia){
                minDistancia= distancia[j];
                W= j;
            }
        }
        if (W==-1 || distancia[W]== INT_MAX){
            break;
        }
        visitado[W]= 1;
        for(int V=0; V<n; V++){
            if(mapa->matrizPortales[W][V]>0 && visitado[V]==0){
                int nuevaDistancia= distancia[W] + mapa->matrizPortales[W][V];
                if(nuevaDistancia<distancia[V]){
                    distancia[V]= nuevaDistancia;
                    anteriores[V]= W;
                }
            }
        }
    }
}

int leerCatalogoActores(struct actor catalogo[], int capacidad){
    FILE* archivo = fopen("actores.txt", "r");
    if(archivo==NULL){
        printf("Error, no se pudo cargar actores. Se necesitan actores para poder crear el mapa.\n");
        return 0;
    }
    int total=0;
    char linea[100];
    while(fgets(linea, 100, archivo)!= NULL){
        linea[strcspn(linea, "\n")]= 0;
        if (strlen(linea)==0){
            continue;
        }
        if(total>=capacidad){
            break;
        }        
            
        if(sscanf(linea, "%49[^,], %d, %d",
            catalogo[total].nombre,
            &catalogo[total].dannoMental,
            &catalogo[total].dannoFisico
        )==3){
            total++;
        }
    }
    fclose(archivo);
    if(total==0){
        printf("No se encontraron actores validos.\n");
    }
    return total;
}

void asignarActores(struct mapa* mapa){
    struct actor catalogo[100];
    int total=leerCatalogoActores(catalogo, 100);
    if(total==0){
        printf("Sin catalogo, no se puede asignar los actores\n");
        return;
    }
    struct lugar* lugarActual=mapa->listaLugares;
    int indice=0;
    while(lugarActual!=NULL){
        if(indice!=mapa->posicionBanda){
        int cantidad= (rand()%100<65) ? 1:0;
        for(int k=0; k<cantidad; k++){
            struct actor* elegido =&catalogo[rand()%total];
            struct actor* nuevo =calloc(1, sizeof(struct actor));
            strcpy(nuevo->nombre, elegido->nombre);
            nuevo->dannoMental=elegido->dannoMental;
            nuevo->dannoFisico=elegido->dannoFisico;
            nuevo->siguiente=lugarActual->listaDeActores;
            lugarActual->listaDeActores=nuevo;
            }
        }    
        lugarActual=lugarActual->siguiente;
        indice++;
    }
}

void mostrarActores(struct mapa* mapa){
    if(mapa==NULL){
        printf("No hay mundo disponible\n");
        return;
    }
    struct lugar* lugarActual=mapa->listaLugares;
    int indice=0;
    while(lugarActual!=NULL){
       struct actor* actual=lugarActual->listaDeActores;
       if(actual!=NULL){
        printf("lugar %d (%s)\n", indice, lugarActual->nombre);
        while(actual!=NULL){
            printf("   - %s (M:%d F:%d)\n",
            actual->nombre, actual->dannoMental, actual->dannoFisico);
            actual=actual->siguiente;
            }
        }else{
            printf("Lugar %d (%s)    - no tiene actor\n", indice, lugarActual->nombre);
        }
        lugarActual=lugarActual->siguiente;
        indice++;
    }
}

int leerCatalogoProyectos(struct proyecto catalogo[], int capacidad){
    FILE* archivo=fopen("proyectos.txt", "r");
    if (archivo==NULL){
        printf("Error al abrir los proyectos, no se pudo crear el mundo\n");
        return 0;
    }
    int total=0;
    char linea[100];
    while(fgets(linea, 100, archivo)!=NULL){
        linea[strcspn(linea, "\n")]=0;
        if(strlen(linea)==0){
            continue;
        }
        if(total>= capacidad){
            break;
        }
        if(sscanf(linea,"%49[^,], %d, %d, %d", 
            catalogo[total].nombre,
            &catalogo[total].dannoBienestar,
            &catalogo[total].saludMentalRequerida,
            &catalogo[total].lugarDestino
        )==4){
            total++; 
        }
    }
    fclose(archivo);
    if(total==0){
        printf("No se encontraron proyectos validos.\n");
    }
    return total; 
}

void asignarProyectos(struct mapa* mapa){
    struct proyecto catalogo[100];
    int total= leerCatalogoProyectos(catalogo, 100);
    if (total==0){
        printf("Sin catalogo de proyectos, no se pudo crear el mundo\n");
        return;
    }
    struct lugar* lugarActual= mapa->listaLugares;
    while(lugarActual!=NULL){
        if(rand()%100<40){
            struct proyecto* elegido=&catalogo[rand()%total];
                struct proyecto* nuevo=calloc(1, sizeof(struct proyecto));
                strcpy(nuevo->nombre, elegido->nombre);
                nuevo->dannoBienestar=elegido->dannoBienestar;
                nuevo->saludMentalRequerida=elegido->saludMentalRequerida;
                nuevo->lugarDestino=rand()%mapa->cantidadDeLugares;
                nuevo->aceptado=0;
                lugarActual->pesoInicialProyectos=lugarActual->pesoInicialProyectos+elegido->dannoBienestar;

                nuevo->siguiente=lugarActual->listaDeProyectos;
                lugarActual->listaDeProyectos=nuevo;
        }
        lugarActual=lugarActual->siguiente;
    }
}

void mostrarProyectos(struct mapa* mapa){
    if(mapa==NULL){
        printf("No hay mundo disponible\n");
        return;
    }
    struct lugar* lugarActual=mapa->listaLugares;
    int indice=0;
    while(lugarActual!=NULL){
       struct proyecto* actual=lugarActual->listaDeProyectos;
       if(actual!=NULL){
        printf("lugar %d (%s)\n", indice, lugarActual->nombre);
        while(actual!=NULL){
            printf("   - %s (DB:%d S:%d Destino: %d)\n",
            actual->nombre, actual->dannoBienestar, actual->saludMentalRequerida, actual->lugarDestino);
            actual=actual->siguiente;
            }
        }else{
            printf("Lugar %d (%s)    - no tiene proyectos\n", indice, lugarActual->nombre);
        }
        lugarActual=lugarActual->siguiente;
        indice++;
    }
}

struct lugar* obtenerLugar(struct mapa* mapa, int posicion){
    struct lugar* lugar= mapa->listaLugares;
    
    for (int i=0; i<posicion;i++){
        if(lugar==NULL){
            break;
        }
        lugar= lugar->siguiente;
    }
    return lugar;
}

void llegarAlLugar(struct mapa* mapa, struct banda* banda){
    struct lugar* lugar= obtenerLugar(mapa, mapa->posicionBanda);
    if(lugar==NULL){
        printf("La banda esta en una posicion invalida del mundo\n");
        return;
    }
    printf("\n======================================\n");
    printf("Has llegado a %s\n", lugar->nombre);
    printf("======================================\n");
    atacarPorActores(mapa,banda);
    struct proyecto* proyectoActual=lugar->listaDeProyectos;

    while(proyectoActual!=NULL){
        if(proyectoActual->aceptado==1){
            printf("\n Mision(es) aceptada(s): %s\n", proyectoActual->nombre);
            printf("  Pendiente - viaja a %s para ejecutarla (opcion 1)\n", obtenerLugar(mapa, proyectoActual->lugarDestino)->nombre);
        }else{
            printf("\n Propuesta: %s\n", proyectoActual->nombre);
            printf("   Destino: %s | Requiere salud mental: %d | Daño causante: %d\n", obtenerLugar(mapa, proyectoActual->lugarDestino)->nombre, proyectoActual->saludMentalRequerida, proyectoActual->dannoBienestar);
            printf("   -> ¿Aceptar mision? (1 = si, 0 = no): ");
            int respuesta;
            if(scanf("%d", &respuesta)!=1){
                int c;
                while((c=getchar()) != '\n' && c!=EOF){}
                respuesta=0;
            }
            if(respuesta==1){
                proyectoActual->aceptado=1;
                printf("  Mision aceptada, viaja a %s para ejecutarla.\n", obtenerLugar(mapa, proyectoActual->lugarDestino)->nombre);
            }else{
                printf("  Mision rechazada, puedes volver a aceptarla cuando quieras.\n");
            }
        }
        proyectoActual=proyectoActual->siguiente; 
    }
    int hay=0;
    int aceptadas=0;
    struct lugar* lugarActual=mapa->listaLugares;
    while(lugarActual!=NULL){
        struct proyecto* proyectoActual=lugarActual->listaDeProyectos;
        while(proyectoActual!=NULL){
            if(proyectoActual->aceptado==1){
                aceptadas++;
                if(proyectoActual->lugarDestino==mapa->posicionBanda){
                    if(hay==0){
                        printf("\n Mision(es) que puedes ejecutar en el lugar actual: \n");
                        hay=1;
                    }
                    printf("    - %s (origen: %s, requiere salud mental: %d)\n", proyectoActual->nombre, lugarActual->nombre, proyectoActual->saludMentalRequerida);
                }
            }
            proyectoActual=proyectoActual->siguiente;
        }
        lugarActual=lugarActual->siguiente;
    }
    if(hay==0){
        if(aceptadas>0){
            printf(" Tienes mision(es) aceptadas, pero ninguna corresponde a este lugar.\n");
        }else{
            printf(" No tienes misiones aceptadas, busca proyectos en otros lugares.\n");
        }
    }
    mostrarBienestarLugar(lugar);
}

int calcularPesoProyectos(struct lugar* lugar){
    int peso=0;
    struct proyecto* actual=lugar->listaDeProyectos;
    while(actual!=NULL){
        peso=peso+actual->dannoBienestar;
        actual=actual->siguiente;
    }
    return peso;
}

int calcularPesoTotalMundo(struct mapa* mapa){
    int total=0;
    struct lugar* lugarActual=mapa->listaLugares;
    while(lugarActual!=NULL){
        total=total+calcularPesoProyectos(lugarActual);
        lugarActual=lugarActual->siguiente;
    }
    return total;
}

void mostrarBienestarMundo(struct mapa* mapa){
    if(mapa==NULL){
        printf("No hay mundo disponible\n");
        return;
    }
    if(mapa->pesoTotalProyectos==0){
        printf("Parece que no quedan mas proyectos, sin embargo no todo puede ser perfecto.\nEl mal prevalece con su 10%%\n");
        return;
    }
    int pesoActual=calcularPesoTotalMundo(mapa);
    int problemas= pesoActual *100/mapa->pesoTotalProyectos;
    if(problemas<10){
        problemas=10;
    }    
    printf("Indice de problemas del mundo: %d%%\n", problemas);
}

int calcularBienestarLugar(struct lugar* lugar){
    if(lugar->pesoInicialProyectos==0){
        return 100;
    }
    int pesoActual=0;
    struct proyecto* actual=lugar->listaDeProyectos;
    while(actual!=NULL){
        pesoActual=pesoActual+actual->dannoBienestar;
        actual=actual->siguiente;
    }
    int bienestar=100-(pesoActual*100/lugar->pesoInicialProyectos);
    return bienestar;
}

void mostrarBienestarLugar(struct lugar* lugar){
    int pct=calcularBienestarLugar(lugar);
    printf("Bienestar de este lugar: %d%%\n", pct);
    if(pct==100){
        printf("Este lugar esta decente.\n");
    }
    if(pct<100){
        printf("Aún quedan trabajos por hacer, busque proyectos.\n");
    }
}

struct persona* integranteAlAzar(struct banda* banda){
    int total= 0;
    struct persona* actual=banda->integrantes;
    while(actual!=NULL){
        total=total+1;
        actual=actual->siguiente;
    }
    if(total==0){
        return NULL;
    }
    int elegido= rand()%total;
    actual=banda->integrantes;
    for(int i=0; i<elegido;i++){
        actual=actual->siguiente;
    }
    return actual;
}

void atacarPorActores(struct mapa* mapa, struct banda* banda){
    struct lugar* lugar= obtenerLugar(mapa, mapa->posicionBanda);
    if(lugar==NULL){
        return;
    }
    struct actor* actorActual=lugar->listaDeActores;
    while(actorActual!=NULL){
        struct persona* victima=integranteAlAzar(banda);
        if(victima==NULL){
            break;
        }
        victima->saludMental=victima->saludMental-actorActual->dannoMental;
        victima->saludFisica=victima->saludFisica-actorActual->dannoFisico;

        if(victima->saludMental<0){
            victima->saludMental=0;
        }
        if(victima->saludFisica<0){
            victima->saludFisica=0;
        }
        printf("¡Ataque! %s golpea a %s\n", actorActual->nombre, victima->nombre);
        printf("Mental: %d | Fisica: %d\n", victima->saludMental, victima->saludFisica);
        actorActual=actorActual->siguiente;
    }
    recalcularTotalesBanda(banda);
}

void recalcularTotalesBanda(struct banda* banda){
    banda->saludMentalBanda=0;
    banda->saludFisicaBanda=0;
    struct persona* persona=banda->integrantes;
    while(persona!=NULL){
        banda->saludMentalBanda=banda->saludMentalBanda+persona->saludMental;
        banda->saludFisicaBanda=banda->saludFisicaBanda+persona->saludFisica;
        persona=persona->siguiente;
    }
}

void evaluarProyectos(struct mapa* mapa, struct banda* banda){
    int posActual=mapa->posicionBanda;

    /* Vuelta 1: buscar y mostrar los proyectos ejecutables aqui (en todo el mundo) */
    int total=0;
    struct lugar* l=mapa->listaLugares;
    while(l!=NULL){
        struct proyecto* pr=l->listaDeProyectos;
        while(pr!=NULL){
            if(pr->lugarDestino==posActual && pr->aceptado==1){
                total++;
                printf("%d) %s | origen: %s | requiere salud mental: %d | daño: %d\n",
                       total, pr->nombre, l->nombre, pr->saludMentalRequerida, pr->dannoBienestar);
            }
            pr=pr->siguiente;
        }
        l=l->siguiente;
    }

    if(total==0){
        printf("No hay misiones aceptadas que ejecutar aqui.\n");
        return;
    }

    printf("¿Cual proyecto ejecutas? (0 = saltar): ");
    int opcion;
    if(scanf("%d", &opcion)!=1){
        int c;
        while((c=getchar())!='\n' && c!=EOF){}
        printf("Entrada invalida.\n");
        return;
    }
    if(opcion<=0 || opcion>total){
        printf("Ninguno seleccionado.\n");
        return;
    }

    /* Vuelta 2: caminar hasta el elegido, guardando tambien su lugar de origen */
    int contador=0;
    struct proyecto* elegido=NULL;
    struct lugar* lugarOrigen=NULL;
    l=mapa->listaLugares;
    while(l!=NULL && elegido==NULL){
        struct proyecto* pr=l->listaDeProyectos;
        while(pr!=NULL && elegido==NULL){
            if(pr->lugarDestino==posActual && pr->aceptado==1){
                contador++;
                if(contador==opcion){
                    elegido=pr;
                    lugarOrigen=l;
                }
            }
            pr=pr->siguiente;
        }
        l=l->siguiente;
    }

    if(elegido!=NULL){
        ejecutarProyecto(mapa, banda, elegido, lugarOrigen);
    }
}

void evaluarSecundarias(struct mapa* mapa, struct banda* banda){
    struct lugar* lugar=obtenerLugar(mapa, mapa->posicionBanda);
    if(lugar==NULL){
        printf("La banda esta en una posicion invalida del mundo\n");
        return;
    }
    int total=0;
    struct secundaria* actual=lugar->listaDeSecundarias;
    while(actual!=NULL){
        total++;
        printf("%d) %s | requiere profesion: %s | recompensa mental: %d | recompensa fisica: %d\n",
               total, actual->nombre, actual->profesionRequerida, actual->recompensaMental, actual->recompensaFisica);
        actual=actual->siguiente;
    }
    if(total==0){
        printf("Aqui no hay tareas secundarias para hacer.\n");
        return;
    }
    printf("¿Cuales tareas haces? (0=ninguna): ");
    int opcion;
    if(scanf("%d", &opcion)!=1){
        int c;
        while((c=getchar())!='\n' && c!=EOF){}
        printf("Entrada invalida\n");
        return;
    }
    if(opcion<=0 || opcion>total){
        printf("Ninguna ha sido seleccionada.\n");
        return;
    }
    int contador=0;
    struct secundaria* elegida=NULL;
    actual=lugar->listaDeSecundarias;
    while(actual!=NULL && elegida==NULL){
        contador++;
        if(contador==opcion){
            elegida=actual;
        }
        actual=actual->siguiente;
    }
    if(elegida==NULL){
        return;
    }
    struct persona* trabajador=NULL;
    struct persona* persona=banda->integrantes;
    while(persona!=NULL){
        if(strcmp(persona->profesion, elegida->profesionRequerida)==0){
            trabajador=persona;
            break;
        }
        persona=persona->siguiente;
    }
    if(trabajador==NULL){
        printf("Ningun integrante sabe hacer '%s' (se necesita: %s)\n", elegida->nombre, elegida->profesionRequerida);
        return;
    }

    trabajador->saludMental=trabajador->saludMental+elegida->recompensaMental;
    if(trabajador->saludMental>150){
        trabajador->saludMental=150;
    }
    trabajador->saludFisica=trabajador->saludFisica+elegida->recompensaFisica;
    if(trabajador->saludFisica>150){
        trabajador->saludFisica=150;
    }

    printf("%s hizo '%s': +%d mental | +%d fisica (ahora: %d | %d)\n", trabajador->nombre, elegida->nombre,
            elegida->recompensaMental, elegida->recompensaFisica, trabajador->saludMental, trabajador->saludFisica);
    
    if(lugar->listaDeSecundarias==elegida){
        lugar->listaDeSecundarias=elegida->siguiente;
    }else{
        struct secundaria* anterior=lugar->listaDeSecundarias;
        while(anterior!=NULL && anterior->siguiente!=elegida){
            anterior=anterior->siguiente;
        }
        if(anterior!=NULL){
            anterior->siguiente=elegida->siguiente;
        }
    }
    free(elegida);
    recalcularTotalesBanda(banda);
}

void ejecutarProyecto(struct mapa* mapa, struct banda* banda, struct proyecto* proyecto, struct lugar* lugarOrigen){
    /* El lider es quien tiene mas salud mental */
    struct persona* lider=banda->integrantes;
    if(lider==NULL){
        return;
    }
    struct persona* p=lider->siguiente;
    while(p!=NULL){
        if(p->saludMental>lider->saludMental){
            lider=p;
        }
        p=p->siguiente;
    }

    if(lider->saludMental<proyecto->saludMentalRequerida){
        printf("Ningun integrante alcanza: se requieren %d, %s tiene solo %d.\n",
               proyecto->saludMentalRequerida, lider->nombre, lider->saludMental);
        return;
    }

    printf("¿Ejecutar %s? %s pagara %d de salud mental (1 = si, 0 = no): ",
           proyecto->nombre, lider->nombre, proyecto->saludMentalRequerida);
    int confirmar;
    if(scanf("%d", &confirmar)!=1){
        int c;
        while((c=getchar())!='\n' && c!=EOF){}
        confirmar=0;
    }
    if(confirmar!=1){
        printf("Proyecto cancelado.\n");
        return;
    }
    int bienestarAntes=calcularBienestarLugar(lugarOrigen);

    lider->saludMental=lider->saludMental-proyecto->saludMentalRequerida;

    /* Sacar el nodo de la lista del lugar de origen (unlink) y liberarlo */
    if(lugarOrigen->listaDeProyectos==proyecto){
        lugarOrigen->listaDeProyectos=proyecto->siguiente;
    }else{
        struct proyecto* anterior=lugarOrigen->listaDeProyectos;
        while(anterior!=NULL && anterior->siguiente!=proyecto){
            anterior=anterior->siguiente;
        }
        if(anterior!=NULL){
            anterior->siguiente=proyecto->siguiente;
        }
    }
    free(proyecto);

    recalcularTotalesBanda(banda);

    printf("¡Proyecto completado! %s quedo con %d de salud mental.\n", lider->nombre, lider->saludMental);
    printf("Saneamiento de %s (origen del proyecto) de %d%% a %d%%\n", lugarOrigen->nombre, bienestarAntes, calcularBienestarLugar(lugarOrigen));
    mostrarBienestarMundo(mapa);
}

void moverBanda(struct mapa* mapa, struct banda* banda){
    int n=mapa->cantidadDeLugares;
    int origen=mapa->posicionBanda;
    int hayPortales=0;

    printf("Portales de salida desde el lugar %d:\n", origen);
    for(int j=0; j<n; j++){
        if(mapa->matrizPortales[origen][j]>0){
            struct lugar* destino=obtenerLugar(mapa, j);
            printf("  %d) %s (costo de salud fisica: %d)\n", j, destino->nombre, mapa->matrizPortales[origen][j]);
            hayPortales=1;
        }
    }
    if(!hayPortales){
        printf("No hay portales de salida desde este lugar.\n");
        return;
    }

    printf("Indice del lugar al que viajar (-1 = cancelar): ");
    int destino;
    if(scanf("%d", &destino)!=1){
        int c;
        while((c=getchar())!='\n' && c!=EOF){}
        printf("Entrada invalida.\n");
        return;
    }
    if(destino<0 || destino>=n || mapa->matrizPortales[origen][destino]<=0){
        printf("Viaje cancelado o portal inexistente.\n");
        return;
    }

    /* Suposicion: el costo del portal se descuenta de la salud fisica de un integrante al azar */
    int costo=mapa->matrizPortales[origen][destino];
    struct persona* viajero=integranteAlAzar(banda);
    if(viajero!=NULL){
        viajero->saludFisica=viajero->saludFisica-costo;
        if(viajero->saludFisica<0){
            viajero->saludFisica=0;
        }
        printf("El viaje cuesta %d de salud fisica a %s (le quedan %d).\n", costo, viajero->nombre, viajero->saludFisica);
    }
    recalcularTotalesBanda(banda);
    mapa->posicionBanda=destino;
}

int estadoJuego(struct mapa* mapa, struct banda* banda){
    if(banda->integrantes==NULL || banda->saludFisicaBanda<=0 || banda->saludMentalBanda<=0){
        return -1;   /* derrota: la banda no tiene salud fisica */
    }
    if(calcularPesoTotalMundo(mapa)==0){
        return 1;    /* victoria: no quedan proyectos */
    }
    return 0;
}

void mostrarBanda(struct banda* banda){
    printf("Banda -> Mental: %d | Fisica: %d\n", banda->saludMentalBanda, banda->saludFisicaBanda);
    struct persona* p=banda->integrantes;
    while(p!=NULL){
        printf("  - %s (%s) | Mental: %d | Fisica: %d\n", p->nombre, p->profesion, p->saludMental, p->saludFisica);
        p=p->siguiente;
    }
}

void liberarMundo(struct mapa* mapa){
    struct lugar* l=mapa->listaLugares;
    while(l!=NULL){
        struct actor* a=l->listaDeActores;
        while(a!=NULL){
            struct actor* sigA=a->siguiente;
            free(a);
            a=sigA;
        }
        struct proyecto* pr=l->listaDeProyectos;
        while(pr!=NULL){
            struct proyecto* sigP=pr->siguiente;
            free(pr);
            pr=sigP;
        }
        struct secundaria* se = l->listaDeSecundarias;
        while(se!=NULL){
            struct secundaria* sigS=se->siguiente;
            free(se);
            se=sigS;
        }
        struct lugar* sigL=l->siguiente;
        free(l);
        l=sigL;
    }
    mapa->listaLugares=NULL;
}

void liberarBanda(struct banda* banda){
    struct persona* p=banda->integrantes;
    while(p!=NULL){
        struct emocion* e=p->listaEmociones;
        while(e!=NULL){
            struct emocion* sigE=e->siguiente;
            free(e);
            e=sigE;
        }
        struct persona* sigP=p->siguiente;
        free(p);
        p=sigP;
    }
    banda->integrantes=NULL;
}


/* Devuelve el indice del k-esimo lugar (k desde 0) que tiene proyectos, sin contar el lugar 'excluir'. */
static int indiceLugarConProyectos(struct mapa* mapa, int k, int excluir){
    struct lugar* l=mapa->listaLugares;
    int idx=0;
    int contador=0;
    while(l!=NULL){
        if(l->listaDeProyectos!=NULL && idx!=excluir){
            if(contador==k){
                return idx;
            }
            contador++;
        }
        l=l->siguiente;
        idx++;
    }
    return -1;
}

int eventoConductor(struct mapa* mapa){
    /* 1. Tirada de probabilidad */
    if(rand()%100 >= PROB_EVENTO_CONDUCTOR){
        return 0;
    }

    /* 2. Contar lugares con proyectos (menos donde estamos) */
    int actual=mapa->posicionBanda;
    int total=0;
    struct lugar* l=mapa->listaLugares;
    int idx=0;
    while(l!=NULL){
        if(l->listaDeProyectos!=NULL && idx!=actual){
            total++;
        }
        l=l->siguiente;
        idx++;
    }
    if(total==0){
        return 0;
    }

    /* 3. Elegir hasta 3 destinos distintos al azar */
    int cantidad=(total<3) ? total : 3;
    int ofertas[3];
    int n=0;
    while(n<cantidad){
        int candidato=indiceLugarConProyectos(mapa, rand()%total, actual);
        int repetido=0;
        for(int i=0; i<n; i++){
            if(ofertas[i]==candidato){
                repetido=1;
            }
        }
        if(!repetido){
            ofertas[n]=candidato;
            n++;
        }
    }

    /* 4. Ofrecer el viaje */
    printf("\nAmedr el conductor ha llegado a visitarte \"tengo estos lugares, y he escuchado que en cada uno hay asuntos pendientes. Diganme y los llevo\".\n");
    for(int i=0; i<cantidad; i++){
        struct lugar* destino=obtenerLugar(mapa, ofertas[i]);
        printf("  %d) %s (lugar %d) - tiene proyectos\n", i+1, destino->nombre, ofertas[i]);
    }
    printf("Elige un destino (0 = rechazar): ");
    int opcion;
    if(scanf("%d", &opcion)!=1){
        int c;
        while((c=getchar())!='\n' && c!=EOF){}
        opcion=0;
    }
    if(opcion<1 || opcion>cantidad){
        printf("Le dices al conductor que no, gracias, y el carro se aleja.\n");
        return 0;
    }

    /* 5. Mover a la banda (el viaje en carro no cuesta salud) */
    mapa->posicionBanda=ofertas[opcion-1];
    printf("El conductor los deja en %s.\n", obtenerLugar(mapa, mapa->posicionBanda)->nombre);
    return 1;
}

void verificarMuertes(struct banda* banda){
    struct persona* actual=banda->integrantes;
    struct persona* anterior= NULL;
    while(actual!=NULL){
        if(actual->saludMental<=0 || actual->saludFisica<=0){
            printf("%s ha muerto debido a falta de salud.\n", actual->nombre);
            struct persona* siguiente=actual->siguiente;
            if (anterior==NULL){
                banda->integrantes=siguiente;
            }else{
                anterior->siguiente=siguiente;
            }
            free(actual);
            actual=siguiente;
        }else{
            anterior=actual;
            actual=actual->siguiente;
        }
    }
    recalcularTotalesBanda(banda);
} 

void viajar(struct mapa* mapa, struct banda* banda){
    int origen=mapa->posicionBanda;
    int n = mapa->cantidadDeLugares;

    if(banda->integrantes==NULL){
        printf("No queda nadie en la banda\n");
        return;
    }
    int distancia[200];
    int anterior[200];
    calcularDijkstra(mapa, origen, distancia, anterior);
    int indices[200];
    for(int i=0; i<n; i++){
        indices[i]=i;
    }
    for(int k=0; k<n-1; k++){
        int min=k;
        for(int j=k+1; j<n; j++){
            if(distancia[indices[j]]<distancia[indices[min]]){
                min=j;
            }
        }
        int temp=indices[k];
        indices[k]=indices[min];
        indices[min]=temp;
    }
    int mostrados=0;
    int listaMostrados[16];
    for(int k=0; k<n && mostrados<15; k++){
        int i=indices[k];
        if(i==origen){
            continue;
        }     
        if(distancia[i]==INT_MAX){
            continue;
        }
        mostrados++;
        listaMostrados[mostrados]=i;
        printf("%d) %s (costo de viaje: %d)\n",mostrados, obtenerLugar(mapa,i)->nombre, distancia[i]);
    }
    if(mostrados==0){
        printf("No hay lugares accesibles desde este lugar.\n");
        return;
    }

    printf("¿A donde viajas?\n0=Cancelar\n");
    int opcion;
    scanf("%d", &opcion);
    if(opcion==0){
        return;
    }
    if(opcion<1||opcion>mostrados){
        printf("Opción inválida.\n");
        return;
    }
    int destino=listaMostrados[opcion];

    int pasos=0;
    int actual=destino;
    int caminos[200];
    while(actual!=-1){
        caminos[pasos]=actual;
        pasos++;
        actual=anterior[actual];
    }
    printf("Ruta: \n");
    for(int i=pasos-1; i>=0; i--){
        printf("%s", obtenerLugar(mapa, caminos[i])->nombre);
        if(i>0){
            printf(" -> ");
        }
    }
    printf("\n");
    int costo=distancia[destino];
    int cantidad= contarIntegrantes(banda);
    int pago= costo/cantidad;
    struct persona* persona=banda->integrantes;
    while(persona!=NULL){
        persona->saludFisica=persona->saludFisica-pago;
        persona->saludMental=persona->saludMental-pago;
        if(persona->saludFisica<0){
            persona->saludFisica=0;
        }
        if(persona->saludMental<0){
            persona->saludMental=0;
        }
        persona=persona->siguiente;
    }
    recalcularTotalesBanda(banda);
    if(pago==0){
        printf("Costo Total de salud: %d - el viaje fue tan corto que no hubo un desgaste por nadie de la banda\n", costo);
    }else{
    printf("Costo Total de salud: %d - cada integrante pago %d de mental y fisica\n", costo, pago);
    }
    verificarMuertes(banda);
    if(banda->integrantes==NULL){
        printf("La banda se ha perdido y no volvieron a saber nada de ellos...\n");
        return;
    }
    mapa->posicionBanda=destino;
    llegarAlLugar(mapa, banda);
}

int contarIntegrantes(struct banda* banda){
    int total=0;
    struct persona* actual=banda->integrantes;
    while(actual!=NULL){
        total++;
        actual=actual->siguiente;
    }
    return total;
}

void configurarMundo(struct mapa* mapa){
    mapa->cantidadDeLugares=100+rand()%101;
    int densidad[5]={2, 5, 10, 20, 35};
    mapa->densidadDePortales=densidad[rand()%5];
    printf("\nMundo configurado con %d lugares y una densidad de portales de %d.\n", mapa->cantidadDeLugares, mapa->densidadDePortales);

}

void guardarPartida(struct mapa* mapa, struct banda* banda){
    FILE* archivo =fopen("partida.txt", "w");
    if(archivo==NULL){
        printf("Error al guardar la partida\n");
        return;
    }
    fprintf(archivo, "PORTALCRAFT1\n");
    fprintf(archivo, "%d %d %d %d\n", mapa->cantidadDeLugares, mapa->densidadDePortales, mapa->posicionBanda, mapa->pesoTotalProyectos);
    for(int i=0; i<mapa->cantidadDeLugares; i++){
        for(int j=0; j<mapa->cantidadDeLugares; j++){
            fprintf(archivo, "%d ", mapa->matrizPortales[i][j]);
        }
        fprintf(archivo, "\n");
    }
    struct lugar* actual=mapa->listaLugares;
    while(actual!=NULL){
        fprintf(archivo, "%s|%d\n", actual->nombre, actual->pesoInicialProyectos);
        int k=0;
        struct actor* actorActual=actual->listaDeActores;
        while(actorActual!=NULL){
            k++;
            actorActual=actorActual->siguiente;
        }
        fprintf(archivo, "%d\n", k);
        actorActual=actual->listaDeActores;
        while(actorActual!=NULL){
            fprintf(archivo, "%s|%d|%d\n", actorActual->nombre, actorActual->dannoMental, actorActual->dannoFisico);
            actorActual=actorActual->siguiente;
        }
        k=0;
        struct proyecto* proyectoActual=actual->listaDeProyectos;
        while(proyectoActual!=NULL){
            k++;
            proyectoActual=proyectoActual->siguiente;
        }
        fprintf(archivo, "%d\n", k);
        proyectoActual=actual->listaDeProyectos;
        while(proyectoActual!=NULL){
            fprintf(archivo, "%s|%d|%d|%d|%d\n", proyectoActual->nombre, proyectoActual->dannoBienestar, proyectoActual->saludMentalRequerida, 
                proyectoActual->lugarDestino, proyectoActual->aceptado);
            proyectoActual=proyectoActual->siguiente;
        }
        k=0;
        struct secundaria* secundariaActual=actual->listaDeSecundarias;
        while(secundariaActual!=NULL){
            k++;
            secundariaActual=secundariaActual->siguiente;
        }
        fprintf(archivo, "%d\n", k);
        secundariaActual=actual->listaDeSecundarias;
        while(secundariaActual!=NULL){
            fprintf(archivo, "%s|%s|%d|%d\n", secundariaActual->nombre, secundariaActual->profesionRequerida, 
                secundariaActual->recompensaMental, secundariaActual->recompensaFisica);
            secundariaActual=secundariaActual->siguiente;
        }
        actual=actual->siguiente;
    }
    int m=0;
    struct persona* personaActual=banda->integrantes;
    while(personaActual!=NULL){
        m++;
        personaActual=personaActual->siguiente;
    }
    fprintf(archivo, "%d\n", m);
    personaActual=banda->integrantes;
    while(personaActual!=NULL){
        fprintf(archivo, "%s|%s|%d|%d|%d\n", personaActual->nombre, personaActual->profesion, personaActual->saludMental, personaActual->saludFisica, personaActual->esTemporal);
        int e=0;
        struct emocion* emocionActual=personaActual->listaEmociones;
        while(emocionActual!=NULL){
            e++;
            emocionActual=emocionActual->siguiente;
        }
        fprintf(archivo, "%d\n", e);
        emocionActual=personaActual->listaEmociones;
        while(emocionActual!=NULL){
            fprintf(archivo, "%s|%d|%d\n", emocionActual->nombre, emocionActual->valor, emocionActual->esNegativa);
            emocionActual=emocionActual->siguiente;
        }
        personaActual=personaActual->siguiente;
    }
    fprintf(archivo, "%d\n", banda->misionActual);
    fprintf(archivo, "%d\n", banda->turnosTemporal);
    fclose(archivo);
    printf("Partida guardada correctamente en partida.txt.\n");
}

int cargarPartida(struct mapa* mapa, struct banda* banda){
    liberarMundo(mapa);
    liberarBanda(banda);
    mapa->cantidadDeLugares=0;
    mapa->posicionBanda=0;
    banda->misionActual=0;
    
    FILE* archivo=fopen("partida.txt", "r");
    if(archivo==NULL){
        printf("No hay partida guardada.\n");
        return 0;
    }
    char cabecera[20];
    if(fscanf(archivo, "%19s\n", cabecera)!=1){
        printf("Archivo de partida corrupto.\n");
        fclose(archivo);
        return 0;
    }
    if(strcmp(cabecera, "PORTALCRAFT1")!=0){
        printf("Archivo de partida corrupto.\n");
        fclose(archivo);
        return 0;
    }
    int n;
    fscanf(archivo, " %d", &n);
    if(n<1 || n>200){
        printf("Archivo de partida corrupto.\n");
        fclose(archivo);
        return 0;
    }
    mapa->cantidadDeLugares=n;
    fscanf(archivo, " %d", &mapa->densidadDePortales);
    fscanf(archivo, " %d", &mapa->posicionBanda);
    fscanf(archivo, " %d", &mapa->pesoTotalProyectos);
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            fscanf(archivo, " %d", &mapa->matrizPortales[i][j]);
        }
    }
    struct lugar* ultimoLugar=NULL;
    for(int paso=0; paso<n; paso++){
        struct lugar* nuevoLugar=calloc(1, sizeof(struct lugar));
        fscanf(archivo, " %49[^|]|%d\n", nuevoLugar->nombre, &nuevoLugar->pesoInicialProyectos);
        int k;
        fscanf(archivo, " %d", &k);
        for(int j=0; j<k; j++){
            struct actor* nuevoActor=calloc(1, sizeof(struct actor));
            fscanf(archivo, " %49[^|]|%d|%d\n", nuevoActor->nombre, &nuevoActor->dannoMental, &nuevoActor->dannoFisico);
            nuevoActor->siguiente=nuevoLugar->listaDeActores;
            nuevoLugar->listaDeActores=nuevoActor;
        }
        fscanf(archivo, " %d", &k);
        for(int j=0; j<k; j++){
            struct proyecto* nuevoProyecto=calloc(1, sizeof(struct proyecto));
            fscanf(archivo, " %49[^|]|%d|%d|%d|%d\n", nuevoProyecto->nombre, &nuevoProyecto->dannoBienestar, &nuevoProyecto->saludMentalRequerida,
                 &nuevoProyecto->lugarDestino, &nuevoProyecto->aceptado);
            nuevoProyecto->siguiente=nuevoLugar->listaDeProyectos;
            nuevoLugar->listaDeProyectos=nuevoProyecto;
        }
        fscanf(archivo, " %d", &k);
        for(int j=0; j<k; j++){
            struct secundaria* nuevaSecundaria=calloc(1, sizeof(struct secundaria));
            fscanf(archivo, " %49[^|]|%49[^|]|%d|%d\n", nuevaSecundaria->nombre, nuevaSecundaria->profesionRequerida, &nuevaSecundaria->recompensaMental, 
                &nuevaSecundaria->recompensaFisica);
            nuevaSecundaria->siguiente=nuevoLugar->listaDeSecundarias;
            nuevoLugar->listaDeSecundarias=nuevaSecundaria;
        }
        if(ultimoLugar==NULL){
            mapa->listaLugares=nuevoLugar;
        }else{
            ultimoLugar->siguiente=nuevoLugar;
        }
        ultimoLugar=nuevoLugar;
        nuevoLugar->siguiente=NULL;
    }
    int m;
    fscanf(archivo, " %d", &m);
    for(int paso=0; paso<m; paso++){
        struct persona* nuevaPersona=calloc(1, sizeof(struct persona));
        fscanf(archivo, " %49[^|]|%49[^|]|%d|%d|%d\n", nuevaPersona->nombre, nuevaPersona->profesion, 
            &nuevaPersona->saludMental, &nuevaPersona->saludFisica, &nuevaPersona->esTemporal);
        nuevaPersona->listaEmociones=NULL;
        int e;
        fscanf(archivo, " %d", &e);
        for(int j=0; j<e; j++){
            struct emocion* nuevaEmocion=calloc(1, sizeof(struct emocion));
            fscanf(archivo, " %29[^|]|%d|%d\n", nuevaEmocion->nombre, &nuevaEmocion->valor, &nuevaEmocion->esNegativa);
            nuevaEmocion->siguiente=nuevaPersona->listaEmociones;
            nuevaPersona->listaEmociones=nuevaEmocion;
        }
        nuevaPersona->siguiente=banda->integrantes;
        banda->integrantes=nuevaPersona;
    }
    fscanf(archivo, " %d", &banda->misionActual);
    fscanf(archivo, " %d", &banda->turnosTemporal);
    fclose(archivo);
    recalcularTotalesBanda(banda);
    printf("Partida cargada correctamente desde partida.txt.\n");
    return 1;
}

void eventoCuartoIntegrante(struct banda* banda){
    struct persona* temporal=banda->integrantes;
    while(temporal!=NULL && temporal->esTemporal!=1){
        temporal=temporal->siguiente;
    }
    if(temporal!=NULL){
        banda->turnosTemporal=banda->turnosTemporal-1;
        if(banda->turnosTemporal<=0){
            printf("\n%s se despide de la banda. See you later!\n", temporal->nombre );
            if(banda->integrantes==temporal){
                banda->integrantes=temporal->siguiente;
            }else{
                struct persona* anterior=banda->integrantes;
                while(anterior!=NULL && anterior->siguiente!=temporal){
                    anterior=anterior->siguiente;
                }
                if(anterior!=NULL){
                    anterior->siguiente=temporal->siguiente;
                }
            }
            struct emocion* emocion=temporal->listaEmociones;
            while(emocion!=NULL){
                struct emocion* sigEmocion=emocion->siguiente;
                free(emocion);
                emocion=sigEmocion;
            }
            free(temporal);
            recalcularTotalesBanda(banda);
        }else{
            printf("\n%s (temporal) se ira en %d turno(s).\n", temporal->nombre, banda->turnosTemporal);
        }
        return;
    }
    if(contarIntegrantes(banda)!=3){
        return;
    }
    if(rand()%100>=10){
        return;
    }
    struct persona* nuevo = calloc(1, sizeof(struct persona));
    strcpy(nuevo->nombre, "Viajero");
    char nombreProfesion[10][50];
    int totalProfesiones=0;
    FILE* archivo = fopen("profesiones.txt", "r");
    if(archivo!=NULL){
        char linea[50];
        while(fgets(linea, 50, archivo)!=NULL &&totalProfesiones<10){
            linea[strcspn(linea, "\n")]=0;
            if(strlen(linea)>0){
                strcpy(nombreProfesion[totalProfesiones], linea);
                totalProfesiones++;
            }
        }
        fclose(archivo);
    }
    if(totalProfesiones>0){
        strcpy(nuevo->profesion, nombreProfesion[rand()%totalProfesiones]);
    }else{
        strcpy(nuevo->profesion, banda->integrantes->profesion);
    }
    asignarEmociones(nuevo);
    nuevo->saludMental=calcularSaludMental(nuevo);
    nuevo->saludFisica=50+rand()%51;
    nuevo->esTemporal=1;
    nuevo->siguiente=banda->integrantes;
    banda->integrantes=nuevo;

    printf("\n Ha llegado un viajero! %s (%s) quiere unirse a la trillada por un tiempo.\n", nuevo->nombre, nuevo->profesion);
    printf("¿Aceptar a %s? (1= si, 0 = no): ", nuevo->nombre);
    int respuesta;
    if(scanf("%d", &respuesta)!=1){
        int c;
        while((c=getchar())!='\n'&&c!=EOF){}
        respuesta=0;
    }
    if(respuesta!=1){
        printf("Siguio su camino ninja\n");
        struct emocion* emocion=nuevo->listaEmociones;
        while(emocion!=NULL){
            struct emocion* sigEmocion=emocion->siguiente;
            free(emocion);
            emocion=sigEmocion;
        }
        banda->integrantes=nuevo->siguiente;
        free(nuevo);
    }else{
        banda->turnosTemporal=5;
        recalcularTotalesBanda(banda);
        printf("Bienvenido al team, se ira en algun momento.\n");
    }
}

