#include "gauss.h"
#include <math.h>

int eliminate(Matrix *mat, Matrix *b) {

    int n = mat->r;
    int i, j, k;
    int max_wiersz;
    double max_wartosc;
    double mnoznik;
    double temp;

    if (mat->r != mat->c || b->r != n || b->c != 1) {
        return 1;
    }

    for (k = 0; k < n; k++) {

        max_wiersz = k;
        max_wartosc = fabs(mat->data[k][k]);

        // Szukanie największego elementu w kolumnie
        for (i = k + 1; i < n; i++) {

            if (fabs(mat->data[i][k]) > max_wartosc) {
                max_wartosc = fabs(mat->data[i][k]);
                max_wiersz = i;
            }
        }

        if (max_wartosc == 0.0) {
            return 1;
        }

        // Zamiana wierszy
        if (max_wiersz != k) {

            for (j = 0; j < n; j++) {

                temp = mat->data[k][j];
                mat->data[k][j] = mat->data[max_wiersz][j];
                mat->data[max_wiersz][j] = temp;
            }

            temp = b->data[k][0];
            b->data[k][0] = b->data[max_wiersz][0];
            b->data[max_wiersz][0] = temp;
        }

        // Eliminacja Gaussa
        for (i = k + 1; i < n; i++) {

            mnoznik = mat->data[i][k] / mat->data[k][k];

            for (j = k; j < n; j++) {
                mat->data[i][j] -= mnoznik * mat->data[k][j];
            }

            b->data[i][0] -= mnoznik * b->data[k][0];
        }
    }

    return 0;
}