/*Se separa el codigo de los bots para hacer mas facil su manipulacion
Las funciones los bots pasaron de ser funciones que no regresan nada a funciones que devueven valores enteros, esto se hace para que la funcion 
que los llama, sepa la decision que han tomado
se agrega la funcion del jugador, con el objetivo de que tambien participe 
se agrega la funcion notfriend, funcion correspondiente a gustavo, donde, gracias a un ranking en base a los anios, toma su decision*/


#include"bots.h"
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//Funcion Marcos
int titforthat(atributos *me, atributos *enemy){

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                    MARCOS\n");
        printf("==================================================\n");
        printf(" Marcos analiza cuidadosamente tu jugada anterior...\n\n");
    }

    return (enemy->jugada2 == 0) ? 0 : 1;
}

//Funcion de Juan
int cooperate(atributos *me, atributos *enemy){

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                     JUAN\n");
        printf("==================================================\n");
        printf(" Juan decide guardar silencio sin dudarlo.\n\n");
    }

    return 0;
}

//Funcion de Roger
int defect(atributos *me, atributos *enemy){

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                     ROGER\n");
        printf("==================================================\n");
        printf(" Roger confiesa inmediatamente.\n\n");
    }

    return 1;
}

//Funcion de Santiago
int randomenemy(atributos *me, atributos *enemy){

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                   SANTIAGO\n");
        printf("==================================================\n");
        printf(" Santiago toma una decision impredecible...\n\n");
    }

    return rand() % 2;
}

//Funcion de Isabella
int grudger(atributos *me, atributos *enemy){

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                   ISABELLA\n");
        printf("==================================================\n");
        printf(" Isabella recuerda cada una de tus acciones...\n\n");
    }

    return (me->traicion == 0)? 0:1;
}

//Funcion de Mei
int mimo(atributos *me, atributos *enemy){

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                      MEI\n");
        printf("==================================================\n");
        printf(" Mei revisa tu comportamiento reciente...\n\n");
    }

    return (enemy->jugada2==1 && enemy->jugada3==1)? 1:0;
}

//Funcion de Victor
int justice(atributos *me, atributos *enemy){
    int prob= rand()%100;

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                     VICTOR\n");
        printf("==================================================\n");
        printf(" Victor analiza tu reputacion antes de decidir...\n\n");
    }

    if(enemy->reputacion<25){
        return 1;
    } else if(enemy->reputacion<50){
        return (prob<75)? 0: 1;
    } else if(enemy->reputacion<75){
        return (prob<75)? 0: 1;
    } else return 0;
}

//Funcion de Dante
int detective(atributos *me, atributos *enemy) {

    if (enemy->id == 0){
        printf("\n==================================================\n");
        printf("                     DANTE\n");
        printf("==================================================\n");
        printf(" Dante observa en silencio, analizando tu patron...\n\n");
    }

    if (me->estado < 4) {
        int examen[] = {0, 1, 0, 0}; 
        int decision = examen[me->estado];

        if (enemy->jugada2 == 1) {
            me->traicion = 1; 
        }
        me->estado++;
        return decision;
    }

    if (me->traicion == 0) {
        return 1; 
    } else {
        return (enemy->jugada2 == 1) ? 1 : 0;
    }
}

//Funcion para el jugador
int player(){
    int dec=0;
    do{
        printf("\n======================================================\n");
        printf("                  TURNO DEL JUGADOR\n");
        printf("======================================================\n");
        printf(" Escribe 0 si colaboras\n");
        printf(" Escribe 1 si decides traicionar\n\n");
        scanf("%d", &dec);
        printf("======================================================\n\n");
    }while (dec!=1 && dec!=0);
    
    return dec;
}

//Funcion Gustavo
int notfriend(atributos *me, atributos *enemy, atributos **participantes, int n) {

    int rank_me = 0, rank_enemy = 0;

    if(enemy->id==0){
        printf("\n==================================================\n");
        printf("                     GUSTAVO\n");
        printf("==================================================\n");
        printf(" Gustavo evalua la jerarquia del grupo antes de actuar...\n\n");
    }

    for (int i = 0; i < n; i++) {
        if (participantes[i]->anios < me->anios) rank_me++;
        if (participantes[i]->anios < enemy->anios) rank_enemy++;
    }

    if (enemy->anios < me->anios) return 1;
    if (rank_enemy == rank_me + 1) return 1;

    return rand() % 2;
}