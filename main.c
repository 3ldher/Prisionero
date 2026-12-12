/*Sexta version del dilema del prisionero... 
si, despues de 238 dias de inactividad, aqui los cambios 
Reescripcion de titulo e historia a un contenido con mejor sentido y coherencia. Creacion de nuevos tipos de puntaje para nuevas mecanicas
y recreacion de las estructuras de cada bot para mejora de cada algoritmo; guardado de historial completo de cada jugador.
Se sigue manteniendo la dinamica de torneo, de todos contra todos. Dejo de usarse switch para bajarajear directamente el arreglo 
de punteros de jugadores, y ejecutar los pares directamente. Tambien los algoritmos guardan una "tarjetas" para si mismas, en representacion 
de relacion con los otros. Se han creado nuevos archivos: motor y protocolo, para un mejor manejo en la programacion. NUevo metodo para calcular score(lo se, es mejorable, muy mejorable).
Ahora se guarda el historial completo de los jugadiores.Se han agregado dos nuevos algoritmos, complementary uno y dos! :D*/


#include "protocolo.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    atributos jugadorr, titforthatt, cooperatee, defectt, randomenemyy, grudgerr, mimoo, justicee, detecttivee, notfriendd, cmplmntryonee, cmplmntrytwoo;
    atributos *p[jugadoresmaximos] = {
        &jugadorr, &titforthatt, &cooperatee, &defectt,
        &randomenemyy, &grudgerr, &mimoo, &justicee,
        &detecttivee, &notfriendd, &cmplmntryonee, &cmplmntrytwoo
    };
    const char *nombre[jugadoresmaximos] = {
        "Jugador", "Marcos", "Juan", "Roger",
        "Santiago", "Isabella", "Mei", "Victor",
        "Dante", "Gustavo", "Noah", "Liam"
    };

    char ready = 0;
    char readyx=0;
    int ronda = 0;

    titulo();

    while(1){
        ready = getchar();

        if(ready==EOF) {
            printf("\nEntrada cerrada. Saliendo del juego...\n");
            return -1;
        }
    
        if(ready == '\n') continue;

        readyx=getchar();
        if(readyx=='\n' ||readyx==EOF) break;

        while((readyx=getchar())!='\n' && readyx!=EOF);
        printf("Entrada no reconocida, presione cualquier tecla para continuar o 0 para salir\n");
    }

    if(ready == '0') {
        printf("Saliendo del juego...\n");
        return 0;
    }

    prepararseed();

    for (int i = 0; i < jugadoresmaximos; i++) {
        inicializar_participante(p[i], nombre[i], i);
    }

    jugadorr.mifuncion = &player;
    titforthatt.mifuncion = &titforthat;
    cooperatee.mifuncion = &cooperate;
    grudgerr.mifuncion = &grudger;
    justicee.mifuncion = &justice;
    notfriendd.mifuncion = &notfriend;
    defectt.mifuncion = &defect;
    randomenemyy.mifuncion = &randomenemy;
    mimoo.mifuncion = &mimo;
    detecttivee.mifuncion = &detective;
    cmplmntryonee.mifuncion = &cmplmntryone;
    cmplmntrytwoo.mifuncion = &cmplmntrytwo;

    for (int i = 0; i < partidas; i++) {
        ronda = i + 1;
        barajear(p);
        enfrentamiento(p, ronda);
    }

    printf("\n==================================================\n");
    printf("        REPORTE FINAL - PROTOCOLO NULLSENT\n");
    printf("==================================================\n");

    for (int i = 0; i < jugadoresmaximos; i++) {
        int score = calcular_score(p[i]);
        printf("%-10s | Score: %4d | Monedas: %3d | Rep: %4d | Anios: %3d | Miedo: %3d -> %s\n",
                p[i]->nombre,
                score,
                p[i]->monedas,
                p[i]->reputacion,
                p[i]->anios,
                p[i]->miedo,
                destino_nullsent(score));
    }

    printf("%d\n", semilla);

    for (int i = 0; i < jugadoresmaximos; i++) {
        free(p[i]->historial);
        p[i]->historial = NULL;
    }

    return 0;
}