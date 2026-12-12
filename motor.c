#include "protocolo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int semilla = 0;
int partidas = 0;
int mostrar_banner = 0;

static int repeticiones(atributos *A, atributos *B);

void limpiar_linea(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void salir_si_eof(void) {
    if (feof(stdin)) {
        printf("\nEntrada cerrada. Saliendo del juego...\n");
        exit(1);
    }
}

static const char *nombre_jugada(int jugada) {
    return (jugada == COOPERAR) ? "COOPERAR" : "TRAICIONAR";
}

static void mostrar_resultado(const atributos *A, const atributos *B, int jugadaA, int jugadaB) {
    const atributos *rival = (A->id == 0) ? B : A;
    int mia  = (A->id == 0) ? jugadaA : jugadaB;
    int suya = (A->id == 0) ? jugadaB : jugadaA;

    printf("  Tu: %-10s | %s: %-10s -> ", nombre_jugada(mia), rival->nombre, nombre_jugada(suya));
    if (mia == COOPERAR && suya == COOPERAR)        printf("ambos cooperaron\n");
    else if (mia == COOPERAR && suya == TRAICIONAR) printf("%s te traiciono\n", rival->nombre);
    else if (mia == TRAICIONAR && suya == COOPERAR) printf("traicionaste a %s\n", rival->nombre);
    else                                            printf("ambos traicionaron\n");
}

int traiciono_en_examen(const atributos *a, int id_rival) {
    int vistos = 0;
    for (int i = 0; i < a->total_jugadas && vistos < 4; i++) {
        if (a->historial[i].id_rival == id_rival) {
            if (a->historial[i].jugada_rival == TRAICIONAR) return 1;
            vistos++;
        }
    }
    return 0;
}

void prepararseed(void) {
    int opcion = -1;
    int c=0;
    int cuenta=0;

    printf("Escriba enter o escribra la semilla de la partida.\n");

    while(1){
        c=getchar();

        if(c==EOF){
            opcion=-1;
            break;
        }

        if(c=='\n'){
            opcion=0;
            semilla=(int)time(NULL);
            break;
        }

        if(c>='0' && c<='9'){
            opcion=1;
            
            while(c>='0' && c<='9'){
                int digito=c-'0';
                if(semilla>=(2147483647-digito)/10){
                    opcion=-2;
                    break;
                }

                semilla=semilla*10+digito;
                c=getchar();
                cuenta++;
            }
            break;
        }
    }

    if(opcion==-1){
        exit(-2);
    }

    if(opcion==0){
        srand((unsigned int)semilla);
    }

    if(opcion==1){
        printf("╭");
        for(int i=0; i<cuenta+21; i++){
            printf("─");
        }
        printf("╮");
        printf("\n│ Semilla ingresada: %d │\n│ Comenzando partida... ", semilla);
        for(int i=0; i<cuenta-2; i++){
            printf(" ");
        }
        printf("│\n╰");
        for(int i=0; i<cuenta+21; i++){
            printf("─");
        }
        printf("╯\n");
    }

    partidas = (rand() % 13) + 3;
    printf("Ciclos en la partida: %d\n", partidas);
}

void inicializar_participante(atributos *p, const char *nombre, int id) {
    memset(p, 0, sizeof *p);
    snprintf(p->nombre, sizeof(p->nombre), "%s", nombre);
    p->id = id;

    p->reputacion = 50;
    p->miedo = 0;
    p->combo_miedo = 0;
    p->anios = 0;
    p->monedas = 20;
    p->estado = 0;
    p->semillaespecial = rand();

    p->total_jugadas = 0;
    p->capacidad_historial = 16;
    p->historial = malloc((size_t)p->capacidad_historial * sizeof(RegistroJugada));
    if (!p->historial) {
        perror("Error al reservar el historial");
        exit(1);
    }

    for (int i = 0; i < jugadoresmaximos; i++) {
        p->relaciones[i].idRelacion = i;
        p->relaciones[i].confianza = 50;
        p->relaciones[i].combo_confianza = 0;
        p->relaciones[i].encuentros = 0;
        p->relaciones[i].coopera_recibidas = 0;
        p->relaciones[i].traiciones_recibidas = 0;
    }
}

void barajear(atributos **arrply) {
    for (int i = jugadoresmaximos - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        atributos *aux = arrply[i];
        arrply[i] = arrply[j];
        arrply[j] = aux;
    }
}

void enfrentamiento(atributos **arrply, int ronda) {
    for (int i = 0; i < jugadoresmaximos; i += 2) {
        evaluar(arrply[i], arrply[i + 1], ronda);
    }
}

void evaluar(atributos *A, atributos *B, int ronda) {
    if (!A || !B || !A->mifuncion || !B->mifuncion) return;

    int reps = repeticiones(A, B);
    int hay_jugador = (A->id == 0 || B->id == 0);

    if (hay_jugador) {
        const atributos *rival = (A->id == 0) ? B : A;
        printf("\n------ Ciclo %d | Jugador vs %s | %d encuentros ------\n", ronda, rival->nombre, reps);
    }

    for (int k = 0; k < reps; k++) {
        int jugadaA, jugadaB;
        mostrar_banner = (k == 0);

        if (A->id == 0) {
            jugadaB = B->mifuncion(B, A);
            jugadaA = A->mifuncion(A, B);
        } else {
            jugadaA = A->mifuncion(A, B);
            jugadaB = B->mifuncion(B, A);
        }

        if (hay_jugador) mostrar_resultado(A, B, jugadaA, jugadaB);

        if (jugadaA == TRAICIONAR) {
            if (jugadaB == COOPERAR) {
                A->miedo += 15;
                A->monedas += 5;
                A->anios -= 2;
                A->reputacion -= 15;
                B->reputacion += 15;
                B->anios += 5;
                B->monedas += 1;
                A->relaciones[B->id].confianza -= 10;
                A->relaciones[B->id].encuentros += 1;
                A->relaciones[B->id].coopera_recibidas += 1;
                B->relaciones[A->id].confianza -= 20;
                B->relaciones[A->id].encuentros += 1;
                B->relaciones[A->id].traiciones_recibidas += 1;
            } else {
                A->monedas += 2;
                A->anios += 2;
                A->reputacion -= 15;
                B->reputacion -= 15;
                B->anios += 2;
                B->monedas += 2;
                A->relaciones[B->id].confianza -= 10;
                A->relaciones[B->id].encuentros += 1;
                A->relaciones[B->id].traiciones_recibidas += 1;
                B->relaciones[A->id].confianza -= 10;
                B->relaciones[A->id].encuentros += 1;
                B->relaciones[A->id].traiciones_recibidas += 1;
            }
        } else {
            if (jugadaB == COOPERAR) {
                A->monedas += 2;
                A->reputacion += 15;
                B->reputacion += 15;
                B->monedas += 2;
                A->relaciones[B->id].confianza += 15;
                A->relaciones[B->id].encuentros += 1;
                A->relaciones[B->id].coopera_recibidas += 1;
                B->relaciones[A->id].confianza += 15;
                B->relaciones[A->id].encuentros += 1;
                B->relaciones[A->id].coopera_recibidas += 1;
            } else {
                B->miedo += 15;
                B->monedas += 5;
                B->anios -= 2;
                B->reputacion -= 15;
                A->reputacion += 15;
                A->anios += 5;
                A->monedas += 1;
                B->relaciones[A->id].confianza -= 10;
                B->relaciones[A->id].encuentros += 1;
                B->relaciones[A->id].coopera_recibidas += 1;
                A->relaciones[B->id].confianza -= 20;
                A->relaciones[B->id].encuentros += 1;
                A->relaciones[B->id].traiciones_recibidas += 1;
            }
        }

        if (A->anios < 0) A->anios = 0;
        if (A->reputacion < 0) A->reputacion = 0;
        if (A->reputacion > 100) A->reputacion = 100;
        if (A->relaciones[B->id].confianza < 0) A->relaciones[B->id].confianza = 0;
        if (A->relaciones[B->id].confianza > 100) A->relaciones[B->id].confianza = 100;
        if (A->miedo < 0) A->miedo = 0;
        if (A->miedo > 100) A->miedo = 100;

        if (B->anios < 0) B->anios = 0;
        if (B->reputacion < 0) B->reputacion = 0;
        if (B->reputacion > 100) B->reputacion = 100;
        if (B->relaciones[A->id].confianza < 0) B->relaciones[A->id].confianza = 0;
        if (B->relaciones[A->id].confianza > 100) B->relaciones[A->id].confianza = 100;
        if (B->miedo < 0) B->miedo = 0;
        if (B->miedo > 100) B->miedo = 100;

        registrar(A, ronda, B->id, jugadaB);
        registrar(B, ronda, A->id, jugadaA);
    }
}

int generaraleatoriedad(atributos *a, int max) {
    if (!a || max <= 0) return 0;
    a->semillaespecial = (int)(((uint32_t)a->semillaespecial * 1103515245u + 12345u) & 0x7fffffffu);
    return a->semillaespecial % max;
}

void registrar(atributos *p, int ronda, int id_rival, int jugada_rival) {
    if (!p) return;

    if (p->total_jugadas >= p->capacidad_historial) {
        int nueva_cap = (p->capacidad_historial > 0) ? p->capacidad_historial * 2 : 16;
        RegistroJugada *tmp = realloc(p->historial, (size_t)nueva_cap * sizeof(RegistroJugada));
        if (!tmp) {
            perror("Error al redimensionar el historial");
            return;
        }
        p->historial = tmp;
        p->capacidad_historial = nueva_cap;
    }

    p->historial[p->total_jugadas].ronda = ronda;
    p->historial[p->total_jugadas].id_rival = id_rival;
    p->historial[p->total_jugadas].jugada_rival = jugada_rival;
    p->total_jugadas++;
}

int ultimas(const atributos *yo, int id_rival, int *out_jugadas, int n) {
    if (!yo || !yo->historial || !out_jugadas || n <= 0) return 0;

    int encontradas = 0;
    for (int i = yo->total_jugadas - 1; i >= 0 && encontradas < n; i--) {
        if (yo->historial[i].id_rival == id_rival) {
            out_jugadas[encontradas] = yo->historial[i].jugada_rival;
            encontradas++;
        }
    }
    return encontradas;
}

static int repeticiones(atributos *A, atributos *B) {
    int rA = generaraleatoriedad(A, 4);
    int rB = generaraleatoriedad(B, 4);

    unsigned int mix = ((unsigned int)rA + (unsigned int)rB + (unsigned int)(A->semillaespecial ^ B->semillaespecial));
    return (int)(mix % 4U) + 2;
}

int calcular_score(const atributos *p) {
    if (!p || p->total_jugadas <= 0) return 0;

    double jugadas = (double)p->total_jugadas;

    double ganancia_neta = (double)(p->monedas - 20);
    double pts_monedas = (ganancia_neta / jugadas) * 14.0;

    double rep_media = (double)(p->reputacion - 50) / jugadas;
    double pts_reputacion = rep_media * 2.2;

    double tasa_anios = (double)p->anios / jugadas;
    double tasa_miedo = (double)p->miedo / jugadas;
    double penalizacion = (tasa_anios * 7.5) + (tasa_miedo * 1.4);

    double suma_confianza = 0.0;
    int rivales = 0;
    for (int i = 0; i < jugadoresmaximos; i++) {
        if (i != p->id) {
            suma_confianza += p->relaciones[i].confianza;
            rivales++;
        }
    }
    double promedio_confianza = (rivales > 0) ? (suma_confianza / rivales) : 50.0;
    double pts_relaciones = (promedio_confianza - 50.0) * 0.45;

    double score_final = 50.0 + pts_monedas + pts_reputacion + pts_relaciones - penalizacion;

    return (int)(score_final + (score_final >= 0 ? 0.5 : -0.5));
}

const char *destino_nullsent(int score) {
    if (score >= 95) return "LIBERACION";
    if (score >= 75) return "MEJORA";
    if (score >= 50) return "REUTILIZACION";
    return "BORRADO";
}

void titulo(void) {
    printf("\n");
    printf("          ▖ ▖  ▜ ▜       ▗ \n");
    printf("          ▛▖▌▌▌▐ ▐ ▛▘█▌▛▌▜▘\n");
    printf("          ▌▝▌▙▌▐▖▐▖▄▌▙▖▌▌▐▖\n\n");
    printf("==============================================\n\n");

    printf("Este juego esta inspirado en el famoso problema de teoria\n");
    printf("de juegos conocido como \"El dilema del prisionero\".\n\n");
    printf("  Eres uno de los algoritmos creados por el Protocolo Nullsent.\n\n");
    printf("  No busca al mas cumplidor.\n");
    printf("  Busca al mas valioso bajo presion.\n\n");
    printf("  Ciclo tras ciclo te enfrentas a los demas.\n");
    printf("  Solo tienes dos opciones: Cooperar o Traicionar.\n");
    printf("  Tus puntos determinaran tu destino final:\n");
    printf("  Liberacion, Borrado, Mejora o Reutilizacion.\n\n");

    printf("REGLAS:\n");
    printf("------------------------------------------------------------\n");
    printf("En cada encuentro debes elegir:\n");
    printf("- Cooperar (guardar silencio)\n");
    printf("- Traicionar (confesar)\n\n");
    printf("Resultados posibles:\n");
    printf("- Si ambos cooperan: ninguno recibe castigo y se premia.\n");
    printf("- Si ambos traicionan: se entrega castigo a ambos.\n");
    printf("- la traicion y cooperacion simultanea, se apremia y castiga respectivamente.\n");
    printf("OBJETIVO:\n");
    printf("Terminar la partida con el mejor puntaje.\n\n");
    printf("Presione cualquier tecla para comenzar, o 0 para salir\n");
    printf("------------------------------------------------------------\n");
}