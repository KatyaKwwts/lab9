#include <math.h>
#include "gauss.h"

int eliminate(Matrix *mat, Matrix *b) {
	int i, j, k, p;
	int n = mat->r;
	double m, *tmp;

	if (mat->c != n || b->r != n || b->c != 1)
		return 1;

	for (k = 0; k < n; k++) {
		/* wybor elementu glownego */
		p = k;
		for (i = k + 1; i < n; i++)
			if (fabs(mat->data[i][k]) > fabs(mat->data[p][k]))
				p = i;

		if (mat->data[p][k] == 0)
			return 1;

		tmp = mat->data[k]; mat->data[k] = mat->data[p]; mat->data[p] = tmp;
		tmp = b->data[k]; b->data[k] = b->data[p]; b->data[p] = tmp;

		/* eliminacja */
		for (i = k + 1; i < n; i++) {
			m = mat->data[i][k] / mat->data[k][k];
			for (j = k; j < n; j++)
				mat->data[i][j] -= m * mat->data[k][j];
			b->data[i][0] -= m * b->data[k][0];
		}
	}

	return 0;
}
