#ifndef BOTS_H
#define BOTS_H

#include <stdio.h>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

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


int titforthat(atributos *me, atributos *enemy);
int randomenemy(atributos *me, atributos *enemy);
int cooperate(atributos *me, atributos *enemy);
int defect(atributos *me, atributos *enemy);
int grudger(atributos *me, atributos *enemy);
int mimo(atributos *me, atributos *enemy);
int justice(atributos *me, atributos *enemy);
int detective(atributos *me, atributos *enemy);
int notfriend(atributos *me, atributos *enemy, atributos **participantes, int n);
int player();

void evaluacion(atributos **participantes, int n);
void desplazarHistorial(atributos *p);

#endif