#include <stdio.h>

#include "op.h"

int main(void) {
	Mat* m = mat_from((float[]){1,1,1,1},2, 2);
	Mat* n = mat_from((float[]){2,3,1,1},2, 2);
	mat_print(mat_mul(m, n));

	mat_add(m, n);
	mat_print(m);

	return 0;
}
