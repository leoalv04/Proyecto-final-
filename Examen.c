#include <stdio.h>

#define MAX_OYENTES 100
#define CANCIONES 10

int leerVotos(int votos[][3]);
void contarVotosCanciones(int votos[][3], int nOyentes, int conteo[]);
void encontrarTop2(int conteo[], int *primera, int *segunda);
void asignarPuntosOyentes(int votos[][3], int nOyentes, int primera, int segunda, int puntos[]);
int encontrarGanador(int puntos[], int nOyentes);

int main() {
    int votos[MAX_OYENTES][3];
    int conteo[CANCIONES] = {0};
    int puntos[MAX_OYENTES] = {0};
    int nOyentes;
    int top1, top2;
    int ganador;

    nOyentes = leerVotos(votos);

    contarVotosCanciones(votos, nOyentes, conteo);
    encontrarTop2(conteo, &top1, &top2);

    asignarPuntosOyentes(votos, nOyentes, top1, top2, puntos);

    ganador = encontrarGanador(puntos, nOyentes);
  
    printf("\nResultados finales:\n");
    printf("Canción más votada: %d\n", top1);
    printf("2da canción más votada: %d\n\n", top2);

    for (int i = 0; i < nOyentes; i++) {
        printf("Oyente %d: %d puntos\n", i, puntos[i]);
    }

    printf("\nGanador: el oyente número %d\n", ganador);

    return 0;
}


int leerVotos(int votos[][3]) {
    int a, b, c;
    int contador = 0;

    printf("Introduce los votos de cada oyente en forma de tres números.\n");
    printf("Coloca -1 como primer número para terminar.\n\n");

    while (contador < MAX_OYENTES) {
        printf("Oyente %d: ", contador);
        scanf("%d", &a);

        if (a == -1) {
            break;
        }

        scanf("%d %d", &b, &c);

        votos[contador][0] = a;
        votos[contador][1] = b;
        votos[contador][2] = c;

        contador++;
    }

    return contador;
}


void contarVotosCanciones(int votos[][3], int nOyentes, int conteo[]) {
    for (int i = 0; i < nOyentes; i++) {
        conteo[votos[i][0]] += 3;
        conteo[votos[i][1]] += 2;
        conteo[votos[i][2]] += 1;
    }
}


void encontrarTop2(int conteo[], int *primera, int *segunda) {
    int max1 = -1, max2 = -1;

    for (int i = 0; i < CANCIONES; i++) {
        if (conteo[i] > max1) {
            max2 = max1;
            *segunda = *primera;

            max1 = conteo[i];
            *primera = i;
        } else if (conteo[i] > max2) {
            max2 = conteo[i];
            *segunda = i;
        }
    }
}


void asignarPuntosOyentes(int votos[][3], int nOyentes, int primera, int segunda, int puntos[]) {
    for (int i = 0; i < nOyentes; i++) {

        
        if (votos[i][0] == primera) {
            puntos[i] += 30;
        }

        if (votos[i][1] == segunda) {
            puntos[i] += 20;
        }

     
        if (votos[i][0] == primera && votos[i][1] == segunda) {
            puntos[i] += 10;
        }
    }
}


int encontrarGanador(int puntos[], int nOyentes) {
    int max = -1, ganador = 0;

    for (int i = 0; i < nOyentes; i++) {
        if (puntos[i] > max) {
            max = puntos[i];
            ganador = i;
        }
    }

    return ganador;
}
