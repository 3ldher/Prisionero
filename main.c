/*Se ha cambio por completo el funcionamiento de los bots: 
Se ha agregado un nuevo bot, en el cual identifica a los jugadores con menos anios para tomar su decision
la forma en el que se ejecuta el juego ha cambiado, ya no solo es el jugador pasadon por salas, si no es mas como un torneo de todos contra todos
la generacion de batalla ha cambiado, no genera un enemigo por sala, si no "barajea" a los bots y los enfrenta
los bots ahora tienen la capacidad de identificarse entre ellos para reconocer al jugador y solo hablar cuando este el presente 
la forma de ganar se ha modificado, ahora obtiene tus puntos de reputacion y resta 5 veces la cantidad de anios*/

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include"bots.h"

int semilla=0;
int habitaciones=0;
int *enemigos=NULL;

void seed();
void order(atributos *participantess[], int n);
void imprimir_pares(atributos **participantes, int n);
int ranking(const void *a, const void *b);

//La funcion main cambio mas en la parte del swicht, esta funcion ya no se encarga de repartir las batallas, solo de imprimir las reglas, contener las variables "importantes" realizar algunas funciones basicas y llamar a las funciones fundamentales
int main(){
    int aux=0;
    char ready;
    atributos jugadorr={"Jugador",0,50,0,0,0,0,0,0,0},titforthatt={"Marcos",1,50,0,0,0,0,0,0}, cooperatee={"Juan",2,50,0,0,0,0,0,0}, 
              defectt={"Roger",3,50,0,0,0,0,0,0}, randomenemyy={"Santiago",4,50,0,0,0,0,0,0}, grudgerr={"Isabella",5,50,0,0,0,0,0,0},
              mimoo={"Mei",6,50,0,0,0,0,0,0}, justicee={"Victor",7,50,0,0,0,0,0,0}, detecttivee={"Dante",8,50,0,0,0,0,0,0},
              notfriendd={"Gustavo",9,50,0,0,0,0,0,0};
    atributos *participantes[]={&jugadorr, &titforthatt, &cooperatee, &defectt, &randomenemyy,&grudgerr, &mimoo, &justicee, &detecttivee, &notfriendd};

    printf("\n                         __ __ ___ _____ _ _ ___ __  _ \n");
    printf("                         |_)|_) | (_- | / \\|\\||_ |_)/ \\\n");
    printf("                          |  |\\_|___)_|_\\_/| ||__|\\\\_/ \n");
    printf("                                                       \n\n");

    printf("------------------------------------------------------------\n\n");

    printf("Este juego esta inspirado en el famoso problema de teoria\n");
    printf("de juegos conocido como \"El dilema del prisionero\".\n\n");
    printf("Eres un prisionero atrapado en un pasillo con entre 3 y 15\n");
    printf("habitaciones (el numero se genera aleatoriamente segun la semilla).\n");
    printf("En cada habitacion te encontraras con uno de nueve complices:\n\n");
    printf("1) Marcos  -> Coopera mientras tu cooperes. Si lo traicionas,\n");
    printf("              te respondera con la misma accion en la siguiente ronda.\n\n");
    printf("2) Juan    -> Nunca te traicionara. Siempre guardara silencio.\n\n");
    printf("3) Roger   -> Siempre te traicionara, sin importar lo que hagas.\n\n");
    printf("4) Santiago-> Su comportamiento es impredecible.\n");
    printf("              Puede cooperar o traicionar al azar.\n\n");
    printf("5) Isabella-> Ella nunca te traicionara, hasta que la traiciones solo\n");
    printf("              una vez, de ahi siempre lo hara.\n\n");
    printf("6) Mei     -> Solo hay una forma para que ella te traicione, tener\n");
    printf("              que haber traicionado dos veces anteriormente.\n\n");
    printf("7) Victor  -> Victor verifica tu reputacion, si tiene una mala reputacion\n");
    printf("              es mas probable que te traicione, y viceversa.\n\n");
    printf("8) Dante   -> Estudia tus movimientos realizando 5 decisiones seguidas, de acuerdo\n");
    printf("              a tu compotamiento, se comportara de una u otra manera mas adelante\n en la partida.\n\n");
    printf("9) Gustavo -> Gustavo sera apatico en sus decisiones siempre que estes muy por\n debajo de el, de lo contrario, tambien te traicionara.");
    printf("REGLAS:\n");
    printf("------------------------------------------------------------\n");
    printf("En cada encuentro debes elegir:\n");
    printf("1) Cooperar (guardar silencio)\n");
    printf("2) Traicionar (confesar)\n\n");
    printf("Resultados posibles:\n");
    printf("- Si ambos cooperan: nadie recibe castigo.\n");
    printf("- Si ambos traicionan: ambos reciben 2 anios de prision.\n");
    printf("- Si tu traicionas y el coopera: el recibe 5 anios.\n");
    printf("- Si tu cooperas y el traiciona: tu recibes 5 anios.\n\n");
    printf("OBJETIVO:\n");
    printf("Ser la persona con mas puntos de la partida.\n\n");
    printf("¿Estas listo para jugar (Y / N)\n");
    printf("------------------------------------------------------------\n");
    do{     
        scanf(" %c", &ready);
    }while(ready!='Y' && ready!='N');

    if (ready=='N'){
        printf("Saliendo del juego... ");
        return 1;
    }

    seed();

    for(int habitacion=0 ; habitacion < habitaciones ; habitacion ++){
        order(participantes, 10);
        if(habitacion % 5 == 0) imprimir_pares(participantes, 10);     
        evaluacion(participantes, 10);
    }


    qsort(participantes, 10, sizeof(atributos *), ranking);

    printf("\n======================================================\n");
    printf("              RANKING FINAL DEL TORNEO\n");
    printf("======================================================\n");
    printf("%-3s %-15s %-10s %-10s %-10s\n", "Pos", "Nombre", "Score", "Rep.", "Años");
    
    for(int i = 0; i < 10; i++) {
        int score = participantes[i]->reputacion - (participantes[i]->anios * 5);
        printf("%-3d %-15s %-10d %-10d %-10d\n", 
               i + 1, participantes[i]->nombre, score, 
               participantes[i]->reputacion, participantes[i]->anios);
    }
    printf("======================================================\n\n");

    printf("Semilla: %d", semilla);
    return 0;
}

//la generacion se semilla no ha cambiado, practicmanete es lo mismo
//se ha eliminado la funcion roomss, ahora es seed quien realiza el trabajo de esa semilla
//tambien se ha elimiado la modificacion de memoria dinamica
void seed(){
    int opcion=0;

    printf("0) Escribir semilla. \n1) Generar semilla aleatoria\n");
    scanf("%d", &opcion);

    while(opcion!=0 && opcion !=1){
        printf("Opcion no reconocida, introduzca un valor valido por favor.\n");
        scanf("%d", &opcion);
    }

    if (opcion==0){
        printf("Escriba la semilla por favor:\n");
        scanf("%d", &semilla);
    } else {
        semilla=time(NULL);
    }

    srand(semilla);

    habitaciones=(rand() % 13) + 3;
    printf("Habitaciones en la partida: %d\n", habitaciones);
}

//esta funcion "barajea" a los jugadores y bots para enfrntar contra oponentes diferentes todo el tiempo entre ellos, se ejecuta al incio de cada partida
void order(atributos *participantess[], int n) {

    for (int i = n - 1; i > 0; i--) {

        int j = rand() % (i + 1);
        atributos *temp = participantess[i];
        participantess[i] = participantess[j];
        participantess[j] = temp;
    }
}

//esta funcion selecciona de dos en dos para enfrentar a los bots y jugadores, llama a las funciones de cada uno de ellos, compara sus resultados y hace modificaciones a sus atributos de acuerdo a su decision
void evaluacion(atributos **participantes, int n){

    for (int i = 0; i < n - 1; i += 2) {
        atributos *a = participantes[i];
        atributos *b = participantes[i + 1];

        if(a->id==0 || b->id==0) printf("\n=== %s vs %s ===\n", a->nombre, b->nombre);

        int jugada_a = 0;
        int jugada_b = 0;

        switch(a->id){
            case 0: jugada_a = player(); break;
            case 1: jugada_a = titforthat(a,b); break;
            case 2: jugada_a = cooperate(a,b); break;
            case 3: jugada_a = defect(a,b); break;
            case 4: jugada_a = randomenemy(a,b); break;
            case 5: jugada_a = grudger(a,b); break;
            case 6: jugada_a = mimo(a,b); break;
            case 7: jugada_a = justice(a,b); break;
            case 8: jugada_a = detective(a,b); break;
            case 9: jugada_a= notfriend(a, b, participantes, n);
        }
            
        if(jugada_a==0){
            a->reputacion+=10;
            a->jugada1=0;
            if((b->id==8 || b->id==5) && b->traicion==1) b->traicion=1;
            else b->traicion=0;
        }else{
            a->reputacion-=15;
            a->jugada1=1;
            if((b->id==8 || b->id==5) && b->traicion==1) b->traicion=1;
            else b->traicion=1;
        }
        desplazarHistorial(a);

        switch(b->id){
            case 0: jugada_b = player(); break;
            case 1: jugada_b = titforthat(b,a); break;
            case 2: jugada_b = cooperate(b,a); break;
            case 3: jugada_b = defect(b,a); break;
            case 4: jugada_b = randomenemy(b,a); break;
            case 5: jugada_b = grudger(b,a); break;
            case 6: jugada_b = mimo(b,a); break;
            case 7: jugada_b = justice(b,a); break;
            case 8: jugada_b = detective(b,a); break;
            case 9: jugada_b= notfriend(b, a, participantes, n);
        }

        if(jugada_b==0){
            b->reputacion+=10;
            b->jugada1=0;
            if((a->id==8 || a->id==5) && a->traicion==1) a->traicion=1;
            else a->traicion=0;
        }else{
            b->reputacion-=15;
            b->jugada1=1;
            if((a->id==8 || a->id==5) && a->traicion==1) a->traicion=1;
            else a->traicion=1;
        }
        desplazarHistorial(b);

        if(jugada_a==0 && jugada_b==0){
            if(a->id==0 || b->id==0) printf("=== %s y %s han colaborado, ambos se van libres ===\n", a->nombre, b->nombre);
        } else if(jugada_a==0 && jugada_b==1){
            if(a->id==0 || b->id==0) printf("=== %s ha colaborado, pero no %s ===\n", a->nombre, b->nombre);
            a->anios+=5;
        }else if(jugada_a==1 && jugada_b==0){
            if(a->id==0 || b->id==0) printf("=== %s no colaborado, pero %s si lo ha hecho ====\n", a->nombre, b->nombre);;
            b->anios+=5;
        }else if(a->id==0 || b->id==0) {
            printf("=== Ninguno a colaborado, ambos reciben sentencia ====\n");
            a->anios+=2;
            b->anios+=2;
        }

                if(a->anios<0) a->anios=0;
        if(b->anios<0) b->anios=0;
        if(a->reputacion<0) a->reputacion=0;
        if(b->reputacion<0) b->reputacion=0;
        if(a->reputacion>100) a->reputacion=100;
        if(b->reputacion>100) b->reputacion=100;
    }

}

//apenas presenta cambios la funcion desplzarHistorial, su objetivo sigue siendo el mismo
void desplazarHistorial(atributos *p) {

    p->jugada3 = p->jugada2; 
    p->jugada2 = p->jugada1;
}

//imprime los emparejamientos cada 5 partidas comenzando con en la primera
void imprimir_pares(atributos **participantes, int n) {

    printf("\n=========== EMPAREJAMIENTOS ===========\n\n");

    int i;
    for (i = 0; i < n - 1; i += 2) {

        printf("%-15s  vs  %-15s\n",
               participantes[i]->nombre,
               participantes[i+1]->nombre);
    }

    // Si el numero es impar, queda uno libre
    if (n % 2 != 0) {
        printf("\n%-15s  (LIBRE)\n", participantes[n-1]->nombre);
    }

    printf("\n=======================================\n");
}

//esta funcion es "auxiliar" al nuevo bot, hace un ranking en base a los anios 
int ranking(const void *a, const void *b) {
    atributos *p1 = *(atributos **)a;
    atributos *p2 = *(atributos **)b;
    int score1 = p1->reputacion - (p1->anios * 5);
    int score2 = p2->reputacion - (p2->anios * 5);
    return score2 - score1; 
}