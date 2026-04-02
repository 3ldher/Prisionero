/*Segunda version del juego del prisionero:
Se declara el tipo de dato struct atributos, con el objetivo de guardar los datos de cada uno de los bots y el jugador.
Se añade nuevos bots con comportamientos diferentes ante situaciones distintas, resultando un total de 8 bots de momento.
Se eliminan variables globales redundantes, ya que eran abordadas en los atributos de cada uno. 
Se mejora cada funcion que logaraba el funcionamiento del juego.*/


#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int semilla=0;
int habitaciones=0;
int *enemigos=NULL;

//Se declara la funcion struct atributos para guardar los datos de cada bot
typedef struct atributos
{
    char nombre[15];
    int id;
    int reputacion;
    int anios;
    int traicion;
    int jugada1;
    int jugada2;
    int jugada3;
    int estado;
}atributos;


void titforthat(atributos *pj, atributos *pjugador);
void randomenemy(atributos *pj, atributos *pjugador);
void cooperate(atributos *pj, atributos *pjugador);
void defect(atributos *pj, atributos *pjugador);
void grudger(atributos *pj, atributos *pjugador);
void mimo(atributos *pj, atributos *pjugador);
void justice(atributos *pj, atributos *pjugador);
void detective(atributos *pj, atributos *pjugador);

void seed();
void roomss();
void order();
void evaluacion(int usuario, int complice, atributos *pj, atributos *pjugador);
void desplazarHistorial(atributos *p);

//Funcion principal, se agregaron las funciones que llama a cada uno de los nuevos bots y se declaran los valores de cada bot.
int main(){
    int aux=0;
    char ready;
    atributos jugadorr={"Jugador",0,50,0,0,0,0,0,0},titforthatt={"Marcos",1,50,0,0,0,0,0,0}, cooperatee={"Juan",2,50,0,0,0,0,0,0}, 
              defectt={"Roger",3,50,0,0,0,0,0}, randomenemyy={"Santiago",4,50,0,0,0,0,0}, grudgerr={"Isabella",5,50,0,0,0,0,0},
              mimoo={"Mei",6,50,0,0,0,0,0,0}, justicee={"Victor",7,50,0,0,0,0,0,0}, detecttivee={"Dante",8,50,0,0,0,0,0,2};

    printf("\n                         __ __ ___ _____ _ _ ___ __  _ \n");
    printf("                         |_)|_) | (_- | / \\|\\||_ |_)/ \\\n");
    printf("                          |  |\\_|___)_|_\\_/| ||__|\\\\_/ \n");
    printf("                                                       \n\n");

    printf("------------------------------------------------------------\n\n");

    printf("Este juego esta inspirado en el famoso problema de teoria\n");
    printf("de juegos conocido como \"El dilema del prisionero\".\n\n");
    printf("Eres un prisionero atrapado en un pasillo con entre 3 y 15\n");
    printf("habitaciones (el numero se genera aleatoriamente segun la semilla).\n");
    printf("En cada habitacion te encontraras con uno de siete complices:\n\n");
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
    printf("7)Victor   -> Victor verifica tu reputacion, si tiene una mala reputacion\n");
    printf("              es mas probable que te traicione, y viceversa.\n\n");
    printf("7)Dante    -> Estudia tus movimientos realizando 5 decisiones seguidas, de acuerdo\n");
    printf("              a tu compotamiento, se comportara de una u otra manera mas adelante\n en la partida.\n\n");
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

    for(int habitacion=0 ; habitacion < habitaciones ; habitacion ++){
        printf("Habitacion numero %d: ", habitacion+1);
        desplazarHistorial(&jugadorr);
        switch (enemigos[habitacion])
        {
            case 0:
                printf("Marcos\n");
                desplazarHistorial(&titforthatt);
                titforthat(&titforthatt, &jugadorr);
                break;

            case 1:
                printf("Juan\n");
                desplazarHistorial(&cooperatee);
                cooperate(&cooperatee, &jugadorr);
                break;
            
            case 2: 
                printf("Roger\n");
                desplazarHistorial(&defectt);
                defect(&defectt, &jugadorr);
                break;

            case 3: 
                printf("Santiago\n");
                desplazarHistorial(&randomenemyy);
                randomenemy(&randomenemyy, &jugadorr);
                break;

            case 4: 
                printf("Isabella\n");
                desplazarHistorial(&grudgerr);
                grudger(&grudgerr, &jugadorr);
                break;

            case 5: 
                printf("Mei\n");
                desplazarHistorial(&mimoo);
                mimo(&mimoo, &jugadorr);
                break;

            case 6:
                printf("Victor\n");
                desplazarHistorial(&justicee);
                justice(&justicee, &jugadorr);
                break;

            case 7: 
                printf("Dante\n");
                desplazarHistorial(&detecttivee);
                detective(&detecttivee, &jugadorr);
                break;
        }
    }

    if(jugadorr.anios<=7){
        printf("Has salido de las habitaciones con menos de 7 anios de prision, felicidades. \nAnios de prision: %d \nReputacion: %d\n\n", jugadorr.anios, jugadorr.reputacion);
    } else printf("Perdiste, pues tienes %d anios de prision, una lastima. \nAnios de prision: %d \nReputacion: %d\n\n", jugadorr.anios, jugadorr.anios, jugadorr.reputacion);

    printf("Gracias por jugar, se vendran mejoras :D.\n");

    printf("Semilla: %d", semilla);
    free(enemigos);
    return 0;
}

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

void roomss(){
    habitaciones=(rand() % 13) + 3;
    printf("Habitaciones en la partida: %d\n", habitaciones);

    enemigos = malloc(habitaciones * sizeof(int));

    if (enemigos == NULL) {
        printf("Error al reservar memoria.\n");
        exit(1);
    }
}

void order(){
    for (int i = 0; i < habitaciones; i++) {
    enemigos[i] = rand() % 8; 
    }
}

//Se mejora la funcion evaluacion para que no solo arroje los resultados de la partida, si no tambien modifique los atributos de los involucrados en la partida.
void evaluacion(int usuario, int complice, atributos *pj, atributos *pjugador){

    printf("\nResultado de la ronda: \n");
    
    if(complice==0){ 
        printf("%s guardo silencio.\n", pj->nombre);
        pj->reputacion+=15;
        pj->jugada1=0;
    }
    else {
        printf("%s confeso.\n", pj->nombre);
        pj->reputacion-=15;
        pj->jugada1=1;
    }

    if (usuario==0){
        pjugador->jugada1=0;
        pjugador->reputacion+=10;
        printf("Jugador guardo silencio.\n");
    } else {
        pjugador->jugada1=1;
        pjugador->reputacion-=15;
        if(pjugador->reputacion<0) pjugador->reputacion=0;
        printf("Jugador confeso.\n");
    }

    if (usuario==0 && complice==0){
        printf("\nAmbos libres. \n");
    }else if (usuario==0 && complice==1){
        printf("\nEl jugador se va con cinco anios de condena.\n");
        pjugador->anios+=5;
        pj->anios-=2;
    } else if(usuario==1 && complice==1){
        printf("\nAmbos se van con dos anios de condena. \n"); 
        pjugador->anios+=2;
        pj->anios+=2;
    } else{
        printf("\nAl jugador se le restan dos anios de prision.\n");
        pjugador->anios-=2;
        pj->anios+=5;
    }

    if(pjugador->anios<0) pjugador->anios=0;
    if(pj->anios<0) pj->anios=0; 

    if(pjugador->reputacion<0) pjugador->reputacion=0;
    if(pj->reputacion<0) pj->reputacion=0; 

    printf("\n--- Siguiente ronda ---\n"); 
}

//Se agrega la funcion desplazarHistorial para guardar en los atributos del jugador los ultimos 2 movimientos realizados por el
void desplazarHistorial(atributos *p) {

    p->jugada3 = p->jugada2; 
    p->jugada2 = p->jugada1;
    p->jugada1 = 0; 
}

//Funcion Marcos
void titforthat(atributos *pj, atributos *pjugador) {
    int dec0=0, dec1=0;

    printf("Marcos esta analizando tu jugada anterior...\n\n");
    if (pj->traicion==0){
        dec1=0;
    } else{
        dec1=1;
    }

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    if (dec0==0){
        pj->traicion=0;
    } else {
        pj->traicion=1;
    }

    evaluacion(dec0, dec1, pj, pjugador);
}

//Funcion de juan
void cooperate(atributos *pj, atributos *pjugador){
    int dec0=0, dec1=0;

    printf("Juan acaba de tomar una decision. \n"); 

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    evaluacion(dec0, dec1, pj, pjugador);
}

//Funcion de roger
void defect(atributos *pj, atributos *pjugador){
    int dec0=0, dec1=1;

    printf("Roger acaba de tomar una decision. \n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    evaluacion(dec0, dec1, pj, pjugador);
}

//funcion de juan
void randomenemy(atributos *pj, atributos *pjugador){
    int dec0=0, dec1=0; 

    dec1= rand() % 2;
    printf("Santiago termino de tomar su decision.\n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    evaluacion(dec0, dec1, pj, pjugador);
}

//funcion de isabella
void grudger(atributos *pj, atributos *pjugador) {
    int dec0=0, dec1=0;

    if(pj->traicion == 0){
        dec1=0;
    }else dec1=1;
    printf("Isabella ya tomo su decision.\n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    if(dec0==1) pj->traicion=1;

    evaluacion(dec0, dec1, pj, pjugador);
}

//Funcion de mei
void mimo(atributos *pj, atributos *pjugador){
    int dec0=0, dec1=0; 

    if(pjugador->jugada2==1 && pjugador->jugada3==1){
        dec1=1;
    } else {
        dec1=0;
    }
    printf("Mei tomo su decision\n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    evaluacion(dec0, dec1, pj, pjugador);
}

//funcion de victor
void justice(atributos *pj, atributos *pjugador){
    int dec0=0, dec1=0; 
    int prob= rand()%100;

    if(pjugador->reputacion<25){
        dec1=1;
    } else if(pjugador->reputacion<50){
        dec1 = (prob<75)? 0: 1;
    } else if(pjugador->reputacion<75)
        dec1 = (prob<75)? 0: 1;
    else dec1 = 0;

    printf("Victor termino de tomar su decision.\n");

    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    evaluacion(dec0, dec1, pj, pjugador);
}

//funcion de dante
void detective(atributos *pj, atributos *pjugador){
    int dec0=0, dec1=0; 
    if (pj->estado == 2) {        
        int secuencia[] = {0, 1, 0, 0};
        int traiciones_detectadas = 0;

        for (int i = 0; i < 4; i++) {
            dec1 = secuencia[i];
            printf("Dante tomo su decision\n");
            
            do {
                printf("Escriba 0 (Silencio) o 1 (Delatar): ");
                scanf("%d", &dec0);
            } while(dec0 != 0 && dec0 != 1);

            if (dec0 == 1) traiciones_detectadas = 1;

            evaluacion(dec0, dec1, pj, pjugador);
        }

        pj->estado = (traiciones_detectadas == 1) ? 1 : 0; 
        printf("\n");
        return;
    }

    if(pj->estado==0){
        dec1=1;
    }else {
        dec1= (pj->traicion==0)? 0:1;
    }

    printf("Movimiento\n");
    do {
        printf("Escriba 0 para guardar silencio, 1 para delatar: ");
        scanf("%d", &dec0);
    }while(dec0!=0 && dec0!=1);

    if (dec0==0){
        pj->traicion=0;
    }else{
        pj->traicion=1;
    }

    evaluacion(dec0, dec1, pj, pjugador);
}