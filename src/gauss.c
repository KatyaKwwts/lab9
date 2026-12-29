

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */


#include "gauss.h"
#include <math.h>

static void swap_rows(Matrix *mat, Matrix *b, int r1, int r2) {
    double *tmp_row = mat->data[r1];
    mat->data[r1] = mat->data[r2];
    mat->data[r2] = tmp_row;

    double tmp_b = b->data[r1][0];
    b->data[r1][0] = b->data[r2][0];
    b->data[r2][0] = tmp_b;
}

int eliminate(Matrix *mat, Matrix *b) {
    int i, j, k, max_row;
    int n = mat->r;

    if (mat->r != mat->c || b->r != n || b->c != 1)
        return 1;

    for (k = 0; k < n - 1; k++) {
        max_row = k;
        for (i = k + 1; i < n; i++) {
            if (fabs(mat->data[i][k]) > fabs(mat->data[max_row][k]))
                max_row = i;
        }

        if (max_row != k)
            swap_rows(mat, b, k, max_row);

        if (fabs(mat->data[k][k]) < 1e-12)
            return 1;

        for (i = k + 1; i < n; i++) {
            double factor = mat->data[i][k] / mat->data[k][k];
            mat->data[i][k] = 0.0;
            for (j = k + 1; j < n; j++) {
                mat->data[i][j] -= factor * mat->data[k][j];
            }
            b->data[i][0] -= factor * b->data[k][0];
        }
    }

    if (fabs(mat->data[n - 1][n - 1]) < 1e-12)
        return 1;

    return 0;
}

