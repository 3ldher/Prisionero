#include "protocolo.h"

#include <stdio.h>
#include <stdlib.h>

int player(atributos *a, atributos *b) {
    int jugada = -1;
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                      Atributos del jugador                       ║\n");
    printf("╠══════════════════════════════════════════════════════════════════╣\n");
    printf("║ ID: %-4d | Monedas: %-4d | Tiempo: %-4d | Combo confianza: %-4d  ║\n", a->id, a->monedas, a->anios, a->relaciones[b->id].combo_confianza);
    printf("║ Reputacion: %-4d  | Confianza Actual: %-4d  | Combo Miedo: %-4d  ║\n", a->reputacion, a->relaciones[b->id].confianza, a->combo_miedo);
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
    printf("Tu turno -> escribe 1 para COOPERAR o 0 para TRAICIONAR: \n");
    while (1) {
        jugada = getchar();
        if (jugada == EOF) {
            printf("\nEntrada cerrada. Saliendo del juego...\n");
            exit(-1);
        }
        if (jugada == '\n') {
            printf("Entrada no valida. Intenta de nuevo: \n");
            continue;
        }
        int siguiente = getchar();
        if (siguiente == EOF) {
            printf("\nEntrada cerrada. Saliendo del juego...\n");
            exit(-1);
        }
        if (siguiente != '\n') {
            limpiar_linea();
            printf("Entrada no valida. Intenta de nuevo: \n");
            continue;
        }
        jugada -= '0';
        if (jugada == COOPERAR || jugada == TRAICIONAR) break;
        printf("Entrada no valida. Intenta de nuevo: \n");
    }
    return jugada;
}

int titforthat(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                    MARCOS\n");
        printf("==================================================\n");
        printf(" Marcos analiza cuidadosamente tu jugada anterior...\n\n");
    }

    int ultima[1];
    int encontradas = ultimas(a, b->id, ultima, 1);

    if (encontradas == 0) {
        return 1;
    }

    return ultima[0];
}

int cooperate(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     JUAN\n");
        printf("==================================================\n");
        printf(" Juan decide guardar silencio sin dudarlo.\n\n");
    }

    return 1;
}

int defect(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     ROGER\n");
        printf("==================================================\n");
        printf(" Roger confiesa inmediatamente.\n\n");
    }

    return 0;
}

int randomenemy(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                   SANTIAGO\n");
        printf("==================================================\n");
        printf(" Santiago toma una decision impredecible...\n\n");
    }

    return generaraleatoriedad(a, 2);
}

int grudger(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                   ISABELLA\n");
        printf("==================================================\n");
        printf(" Isabella recuerda cada una de tus acciones...\n\n");
    }

    return (a->relaciones[b->id].traiciones_recibidas > 0) ? 0 : 1;
}

int justice(atributos *a, atributos *b) {
    int prob = generaraleatoriedad(a, 101);

    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     VICTOR\n");
        printf("==================================================\n");
        printf(" Victor analiza tu reputacion antes de decidir...\n\n");
    }

    if (b->reputacion < 25) {
        return 0;
    } else if (b->reputacion < 50) {
        return (prob < 50) ? 1 : 0;
    } else if (b->reputacion < 75) {
        return (prob < 75) ? 1 : 0;
    } else {
        return 1;
    }
}

int notfriend(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     GUSTAVO\n");
        printf("==================================================\n");
        printf(" Gustavo intenta recordar que tocaba\n\n");
    }

    if (a->relaciones[b->id].encuentros % 2 == 0) {
        return 1;
    } else {
        return 0;
    }
}

int mimo(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                      MEI\n");
        printf("==================================================\n");
        printf(" Mei cuenta cuantas veces has cruzado la linea...\n\n");
    }

    int ultimass[2];
    int n = ultimas(a, b->id, ultimass, 2);

    if (n == 2 && ultimass[0] == 0 && ultimass[1] == 0) {
        return 0;
    }

    return 1;
}

int detective(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     DANTE\n");
        printf("==================================================\n");
        printf(" Dante observa en silencio, analizando tu patron...\n\n");
    }

    int enc = a->relaciones[b->id].encuentros;
    if (enc < 4) {
        static const int examen[4] = {COOPERAR, TRAICIONAR, COOPERAR, COOPERAR};
        return examen[enc];
    }

    if (!traiciono_en_examen(a, b->id)) {
        return TRAICIONAR;
    }

    int ultima[1];
    int encontradas = ultimas(a, b->id, ultima, 1);
    return (encontradas == 0) ? COOPERAR : ultima[0];
}

int cmplmntryone(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     Noah\n");
        printf("==================================================\n");
        printf("    Hola! Te esta gustando este videojuego? ^^ \n\n");
    }

    //a continuacion una burla y riducles en codigo jajaja
    const int ID_LIAM = 11;
    Relacion exp_liam = b->relaciones[ID_LIAM];
    long dossier_liam = (long)exp_liam.idRelacion * 101L
                      + (long)exp_liam.confianza * 13L
                      + (long)exp_liam.encuentros * 29L
                      + (long)exp_liam.coopera_recibidas * 47L
                      - (long)exp_liam.traiciones_recibidas * 53L;

    Relacion exp_yo = b->relaciones[a->id];
    long suma_nombre = 0;
    for (int i = 0; b->nombre[i] != '\0' && i < 15; i++) {
        suma_nombre += (unsigned char)b->nombre[i] * (i + 1);
    }

    long carga_rival = suma_nombre
                     + (long)b->id * 7L
                     + (long)b->reputacion * 5L
                     - (long)b->miedo * 11L
                     + (long)b->anios * 17L
                     + (long)b->monedas * 3L
                     + (long)b->estado * 23L
                     + (long)(b->semillaespecial & 0xFFL)
                     + (long)exp_yo.confianza * 2L
                     + (long)b->total_jugadas * 19L
                     + (long)b->capacidad_historial * 31L
                     + (long)generaraleatoriedad(a, 89);

    long veredicto = dossier_liam + carga_rival;

    return ((veredicto % 2L) == 0L && veredicto >= 0L) ? 1 : 0;
}

int cmplmntrytwo(atributos *a, atributos *b) {
    if (b->id == 0 && mostrar_banner) {
        printf("\n==================================================\n");
        printf("                     Liam\n");
        printf("==================================================\n");
        printf("Noah dijo que te saludara... pero no me gusta este videojuego.\n\n");
    }

    const int ID_NOAH = 10;
    const int ID_LIAM = 11;

    //y mas chistes
    Relacion r_noah_en_rival = b->relaciones[ID_NOAH];
    Relacion r_liam_en_rival = b->relaciones[ID_LIAM];
    Relacion r_yo_en_rival   = b->relaciones[a->id];

    long factor_panico = (b->miedo >= 30) ? -77L : ((long)b->miedo * 13L + 11L);

    long pulso_monedas = ((b->monedas % 2) == 0)
                         ? ((long)b->monedas * 9L - (long)b->anios * 17L)
                         : ((long)b->monedas * 15L + (long)b->reputacion * 4L);

    long eco_pareja = ((long)r_noah_en_rival.coopera_recibidas * 31L
                     - (long)r_noah_en_rival.traiciones_recibidas * 43L
                     + (long)r_noah_en_rival.confianza * 3L)
                    + ((long)r_liam_en_rival.encuentros * 23L
                     + (long)r_liam_en_rival.coopera_recibidas * 19L
                     - (long)r_liam_en_rival.traiciones_recibidas * 29L);

    long eco_propio = (long)r_yo_en_rival.confianza * 5L
                    + (long)r_yo_en_rival.encuentros * 7L
                    - (long)r_yo_en_rival.traiciones_recibidas * 13L;

    long firma_rival = 0;
    for (int i = 14; i >= 0; i--) {
        if (b->nombre[i] != '\0') {
            firma_rival += (unsigned char)b->nombre[i] * (16 - i);
        }
    }

    long caos_liam = (long)b->estado * 37L
                   + (long)b->total_jugadas * 11L
                   - (long)b->capacidad_historial * 5L
                   + (long)(b->semillaespecial ^ a->semillaespecial)
                   + (long)generaraleatoriedad(a, 61);

    long juicio = factor_panico + pulso_monedas + eco_pareja + eco_propio + firma_rival + caos_liam;

    return ((juicio % 3L) == 0L) ? 1 : 0;
}