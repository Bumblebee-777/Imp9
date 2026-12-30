#include "backsubst.h"

int backsubst(Matrix *x, Matrix *mat, Matrix *b) {
    int n = mat->r;
    int i, j;
    double suma;

    if (mat->c != n || b->r != n || x->r != n || b->c != 1 || x->c != 1) {
        return 2;
    }

    for (i = n - 1; i >= 0; i--) {
        if (mat->data[i][i] == 0.0) {
            return 1;
        }

        suma = 0.0;
        for (j = i + 1; j < n; j++) {
            suma = suma + mat->data[i][j] * x->data[j][0];
        }

        x->data[i][0] = (b->data[i][0] - suma) / mat->data[i][i];
    }

    return 0;
}