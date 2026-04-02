#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int semilla=0;
int habitaciones=0;
int habitacion=0;
int *enemigos=NULL;
int anios=0;
int decisionmarcos=0;

void titforthat();
void randomenemy();
void cooperate();
void defect();

void seed();
void enemy();
void roomss();
void order();
void evaluacion(int usuario, int complice);

//Funcion principal, ejecuta la funcion de los bots y explica dinamica del juego, ademas de ejecutar funciones basicas
int main(){
    char ready;
    printf("\n                         __ __ ___ _____ _ _ ___ __  _ \n");
    printf("                         |_)|_) | (_- | / \\|\\||_ |_)/ \\\n");
    printf("                          |  |\\_|___)_|_\\_/| ||__|\\\\_/ \n");
    printf("                                                       \n\n");

    printf("------------------------------------------------------------\n\n");

    printf("Este juego esta inspirado en el famoso problema de teoria\n");
    printf("de juegos conocido como \"El dilema del prisionero\".\n\n");
    printf("Eres un prisionero atrapado en un pasillo con entre 3 y 10\n");
    printf("habitaciones (el numero se genera aleatoriamente segun la semilla).\n");
    printf("En cada habitacion te encontraras con uno de cuatro complices:\n\n");
    printf("1) Marcos  -> Coopera mientras tu cooperes. Si lo traicionas,\n");
    printf("              te respondera con la misma accion en la siguiente ronda.\n\n");
    printf("2) Juan    -> Nunca te traicionara. Siempre guardara silencio.\n\n");
    printf("3) Roger   -> Siempre te traicionara, sin importar lo que hagas.\n\n");
    printf("4) Santiago-> Su comportamiento es impredecible.\n");
    printf("              Puede cooperar o traicionar al azar.\n\n");
    printf("REGLAS:\n");
    printf("------------------------------------------------------------\n");
    printf("En cada encuentro debes elegir:\n");
    printf("1) Cooperar (guardar silencio)\n");
    printf("2) Traicionar (confesar)\n\n");
    printf("Resultados posibles:\n");
    printf("- Si ambos cooperan: nadie recibe castigo.\n");
    printf("- Si ambos traicionan: ambos reciben 2 anios de prision.\n");
    printf("- Si tu traicionas y el coopera: se te restan dos anios y el recibe 5 anios.\n");
    printf("- Si tu cooperas y el traiciona: tu recibes 5 anios.\n\n");
    printf("OBJETIVO:\n");
    printf("Salir del pasillo con un maximo de 7 anios acumulados.\n\n");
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
    roomss();
    order();

    for(habitacion ; habitacion < habitaciones ; habitacion ++){
        printf("Habitacion numero %d: ", habitacion+1);
        switch (enemigos[habitacion])
        {
            case 0:
                printf("Marcos\n");
                titforthat();
                break;

            case 1:
                printf("Juan\n");
                cooperate();
                break;
           
            case 2:
                printf("Roger\n");
                defect();
                break;

            case 3:
                printf("Santiago\n");
                randomenemy();
                break;
        }
    }

    if(anios<=7){
        printf("Haz salido de la habitaciones con menos de 7 anios de prision, felicidades.\n\n");
    } else printf("Perdiste, pues tienes %d anios de prision, una lastima.\n\n", anios);

    printf("Gracias por jugar, se vendran mejoras :D.\n");

    printf("Semilla: %d", semilla);
    free(enemigos);
    return 0;
}

//Solicita una semilla para generar una partida diferente todo el tiempo, o genera una aleatoriamente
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
}

//En base a la semilla, genera la cantidad de habitaciones en la partida
void roomss(){
    habitaciones=(rand() % 8) + 3;
    printf("Habitaciones en la partida: %d\n", habitaciones);

    enemigos = malloc(habitaciones * sizeof(int));

    if (enemigos == NULL) {
        printf("Error al reservar memoria.\n");
        exit(1);
    }
}

void order(){
    for (int i = 0; i < habitaciones; i++) {
    enemigos[i] = rand() % 4;
    }
}

//Se llama la funcion para arrojar los resultados de la partida
void evaluacion(int usuario, int complice){

    if (usuario==0 && complice==0){
        printf("\nAmbos libres. \n");
    }else if (usuario==0 && complice==1){
        printf("\nEl jugador se va con cinco anios de condena.\n");
        anios+=5;
    } else if(usuario==1 && complice==1){
        printf("\nAmbos se van con dos anios de condena. \n");
    } else{
        printf("\nAl jugador se le restan dos anios de prision.\n");
        anios-=2;
    }
}

//Funcion del bot Marcos
void titforthat() {
    int dec0=0, dec1=0;

    printf("Marcos esta analizando tu jugada anterior...\n\n");
    if (decisionmarcos==0){
        dec1=0;
    } else{
        dec1=1;
    }

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    printf("\nResultado de la ronda: \n");

    if(dec1==0) printf("Marcos guardo silencio.\n");
    else printf("Marcos confeso.\n");

    if (dec0==0){
        decisionmarcos=0;
        printf("Jugador guardo silencio.\n");
    } else {
        decisionmarcos=1;
        printf("Jugador confeso.\n");
    }

    evaluacion(dec0, dec1);
    printf("\n--- Siguiente ronda ---\n");
}

//Funcion del bot carlos
void cooperate(){
    int dec0=0, dec1=0;

    printf("Juan acaba de tomar una decision. \n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    printf("\nResultado de la ronda: \n");

    printf("Juan guardo silencio.\n");

    if (dec0==0){
        printf("Jugador guardo silencio.\n");
    } else {
        printf("Jugador confeso.\n");
    }

    evaluacion(dec0, dec1);
    printf("\n--- Siguiente ronda ---\n");
}

//Funcion del bot Roger
void defect(){
    int dec0=0, dec1=1;

    printf("Roger acaba de tomar una decision muy cruel. \n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    printf("\nResultado de la ronda: \n");

    printf("Roger confeso todo.\n");

    if (dec0==0){
        printf("Jugador guardo silencio.\n");
    } else {
        printf("Jugador confeso.\n");
    }

    evaluacion(dec0, dec1);
    printf("\n--- Siguiente ronda ---\n");
}

//Funcion del bot carlos
void randomenemy(){
    int dec0=0, dec1=0;

    dec1= rand() % 2;
    printf("Santiago termino de tomar su decision.");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    if(dec1==0) printf("Santiago guardo silencio.\n");
    else printf("Santiago confeso.\n");

    if (dec0==0){
        printf("Jugador guardo silencio.\n");
    } else {
        printf("Jugador confeso.\n");
    }

    evaluacion(dec0, dec1); 
    printf("\n--- Siguiente ronda ---\n");
}