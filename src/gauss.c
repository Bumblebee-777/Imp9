#include "gauss.h"

int eliminate(Matrix *mat, Matrix *b){

    int n = mat->r;
    int i, j, k, p;
    double mnoznik, temp;

    if (mat->r != mat->c || b->r != n || b->c != 1) {
        return 1;
    }

    for (k = 0; k < n - 1; k++) {

        p = k;
        for (i = k + 1; i < n; i++) {
            if (mat->data[i][k] * mat->data[i][k] > mat->data[p][k] * mat->data[p][k]) {
                p = i;
            }
        }

        if (p != k) {
            for (j = 0; j < n; j++) {
                temp = mat->data[k][j];
                mat->data[k][j] = mat->data[p][j];
                mat->data[p][j] = temp;
            }
            temp = b->data[k][0];
            b->data[k][0] = b->data[p][0];
            b->data[p][0] = temp;
        }

        if (mat->data[k][k] == 0.0) {
            return 1;
        }

        for (i = k + 1; i < n; i++) {

            mnoznik = mat->data[i][k] / mat->data[k][k];

            for (j = k; j < n; j++) {
                mat->data[i][j] -= mnoznik * mat->data[k][j];
            }

            b->data[i][0] -= mnoznik * b->data[k][0];
        }
    }

    if (n > 0 && mat->data[n - 1][n - 1] == 0.0) {
        return 1;
    }

    return 0;
}