#include <stdio.h>

#define MAX_OYENTES 100
#define NUM_CANCIONES 10

int LeerVotos(int votos[][3], int max_oyentes);
void CalcularPuntosCanciones(int votos[][3], int nOyentes, int puntosCanciones[]);
void EncontrarTopDos(int puntosCanciones[], int *top1, int *top2);
void CalcularPuntosOyentes(int votos[][3], int nOyentes, int top1, int top2, int puntosOyente[]);
void ImprimirResultados(int puntosCanciones[], int top1, int top2, int votos[][3], int nOyentes, int puntosOyente[]);

int main(void) {
    int votos[MAX_OYENTES][3];
    int puntosCanciones[NUM_CANCIONES] = {0};
    int puntosOyente[MAX_OYENTES] = {0};
    int nOyentes;
    int top1, top2;

    nOyentes = LeerVotos(votos, MAX_OYENTES);
    CalcularPuntosCanciones(votos, nOyentes, puntosCanciones);
    EncontrarTopDos(puntosCanciones, &top1, &top2);
    CalcularPuntosOyentes(votos, nOyentes, top1, top2, puntosOyente);
    ImprimirResultados(puntosCanciones, top1, top2, votos, nOyentes, puntosOyente);

    return 0;
}

int LeerVotos(int votos[][3], int max_oyentes) {
    int i = 0;
    int a, b, c;

    printf("Ingrese los votos en trios (3 numeros 0..9) por oyente.\n");
    printf("Para terminar ingrese -1 como primer valor del trio.\n");

    while (i < max_oyentes) {
        printf("Oyente %d: ", i);
        if (scanf("%d %d %d", &a, &b, &c) != 3) {
            printf("Entrada invalida. Intente de nuevo.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        if (a == -1) {
            break;
        }

        if (a < 0 || a > 9 || b < 0 || b > 9 || c < 0 || c > 9) {
            printf("Valores fuera de rango (deben ser 0..9). Ingrese el trio nuevamente.\n");
            continue;
        }

        votos[i][0] = a;
        votos[i][1] = b;
        votos[i][2] = c;
        i++;
    }

    printf("Registro finalizado. Oyentes leidos: %d\n\n", i);
    return i;
}

void CalcularPuntosCanciones(int votos[][3], int nOyentes, int puntosCanciones[]) {
    int i;
    for (i = 0; i < NUM_CANCIONES; i++) puntosCanciones[i] = 0;

    for (i = 0; i < nOyentes; i++) {
        int c1 = votos[i][0];
        int c2 = votos[i][1];
        int c3 = votos[i][2];
        puntosCanciones[c1] += 3;
        puntosCanciones[c2] += 2;
        puntosCanciones[c3] += 1;
    }
}

void EncontrarTopDos(int puntosCanciones[], int *top1, int *top2) {
    int i;
    int max1 = -1, max2 = -1;
    int ind1 = -1, ind2 = -1;

    for (i = 0; i < NUM_CANCIONES; i++) {
        if (puntosCanciones[i] > max1) {
            max2 = max1;
            ind2 = ind1;
            max1 = puntosCanciones[i];
            ind1 = i;
        } else if (puntosCanciones[i] > max2) {
            max2 = puntosCanciones[i];
            ind2 = i;
        }
    }

    if (ind1 == -1) ind1 = 0;
    if (ind2 == -1) {
        ind2 = (ind1 == 0) ? 1 : 0;
    }

    *top1 = ind1;
    *top2 = ind2;
}

void CalcularPuntosOyentes(int votos[][3], int nOyentes, int top1, int top2, int puntosOyente[]) {
    int i;
    for (i = 0; i < nOyentes; i++) {
        int tieneTop1 = 0, tieneTop2 = 0;
        int j;
        for (j = 0; j < 3; j++) {
            if (votos[i][j] == top1) tieneTop1 = 1;
            if (votos[i][j] == top2) tieneTop2 = 1;
        }

        puntosOyente[i] = 0;
        if (tieneTop1) puntosOyente[i] += 30;
        if (tieneTop2) puntosOyente[i] += 20;
        if (tieneTop1 && tieneTop2) puntosOyente[i] += 10;
    }
}

void ImprimirResultados(int puntosCanciones[], int top1, int top2, int votos[][3], int nOyentes, int puntosOyente[]) {
    int i;
    printf("Puntos por cancion:\n");
    for (i = 0; i < NUM_CANCIONES; i++) {
        printf("Cancion %d: %d puntos\n", i, puntosCanciones[i]);
    }
    printf("\n");

    printf("1ra cancion (mas votada): %d con %d puntos\n", top1, puntosCanciones[top1]);
    printf("2da cancion (segunda mas votada): %d con %d puntos\n\n", top2, puntosCanciones[top2]);

    int ganador = -1;
    int maxPuntos = -1;
    for (i = 0; i < nOyentes; i++) {
        if (puntosOyente[i] > maxPuntos) {
            maxPuntos = puntosOyente[i];
            ganador = i;
        }
    }

    printf("Puntos por oyente:\n");
    for (i = 0; i < nOyentes; i++) {
        printf("Oyente %d: %d puntos\n", i, puntosOyente[i]);
    }
    printf("\n");

    if (ganador != -1) {
        printf("Ganador (mas puntos): Oyente %d con %d puntos\n", ganador, maxPuntos);
    } else {
        printf("No hay ganador (no se registraron oyentes).\n");
    }
}
