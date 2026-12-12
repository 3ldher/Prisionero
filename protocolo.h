#ifndef PROTOCOLO_H
#define PROTOCOLO_H

#include <stdint.h>

#define jugadoresmaximos 12
#if (jugadoresmaximos % 2) != 0
#error "jugadoresmaximos debe ser par: enfrentamiento() empareja de dos en dos"
#endif

enum { TRAICIONAR = 0, COOPERAR = 1 };

extern int semilla;
extern int partidas;
extern int mostrar_banner;

typedef struct RegistroJugada {
    int ronda;
    int id_rival;
    int jugada_rival;
} RegistroJugada;

typedef struct Relacion {
    int idRelacion;
    int confianza;
    int combo_confianza;
    int encuentros;
    int coopera_recibidas;
    int traiciones_recibidas;
} Relacion;

typedef struct atributos {
    char nombre[15];
    int id;

    int reputacion;
    int miedo;
    int combo_miedo;
    int anios;
    int monedas;
    int estado;
    int semillaespecial;

    int (*mifuncion)(struct atributos *a, struct atributos *b);

    Relacion relaciones[jugadoresmaximos];

    RegistroJugada *historial;
    int total_jugadas;
    int capacidad_historial;
} atributos;

void limpiar_linea(void);
void salir_si_eof(void);
void prepararseed(void);
void titulo(void);
void inicializar_participante(atributos *p, const char *nombre, int id);
void barajear(atributos **arrply);
void enfrentamiento(atributos **arrply, int ronda);
void evaluar(atributos *A, atributos *B, int ronda);
void registrar(atributos *p, int ronda, int id_rival, int jugada_rival);
int ultimas(const atributos *yo, int id_rival, int *out_jugadas, int n);
int traiciono_en_examen(const atributos *a, int id_rival);
int generaraleatoriedad(atributos *a, int max);
int calcular_score(const atributos *p);
const char *destino_nullsent(int score);

int player(atributos *a, atributos *b);
int titforthat(atributos *a, atributos *b);
int cooperate(atributos *a, atributos *b);
int defect(atributos *a, atributos *b);
int randomenemy(atributos *a, atributos *b);
int grudger(atributos *a, atributos *b);
int justice(atributos *a, atributos *b);
int notfriend(atributos *a, atributos *b);
int mimo(atributos *a, atributos *b);
int detective(atributos *a, atributos *b);
int cmplmntryone(atributos *a, atributos *b);
int cmplmntrytwo(atributos *a, atributos *b);

#endif