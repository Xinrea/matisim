#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "op.h"

// Create a new matrix
Mat* mat_new(uint64_t row, uint64_t col) {
	assert(row > 0);
	assert(col > 0);

	Mat* ret = (Mat*)malloc(sizeof(Mat));
	ret->col = col;
	ret->row = row;
	ret->data = calloc(row * col, sizeof(float));

	return ret;
}

Mat* mat_from(float* data, uint64_t m, uint64_t n) {
	Mat* ret = (Mat*)malloc(sizeof(Mat));
	ret->col = n;
	ret->row = m;
	ret->data = data;

	return ret;
}

void mat_set(Mat* m, uint64_t x, uint64_t y, float value) {
	assert(x < m->row && y < m->col);
	m->data[x + y * m->row] = value;
}

float mat_get(Mat* m, uint64_t x, uint64_t y) {
	assert(x < m->row && y < m->col);
	return m->data[x + y * m->row];
}

// Print matrix for debugging
void mat_print(Mat* m) {
	for (uint64_t i = 0; i < m->row; i++) {
		fprintf(stdout, "|\t");
		for (uint64_t j = 0; j < m->col; j++) {
			fprintf(stdout, "%f\t", mat_get(m, i, j));			
		}
		fprintf(stdout, "|\n");
	}
}

// Reinit a matrix with zeros
void mat_zero(Mat* m) {
	assert(m != NULL);
	assert(m->col > 0);
	assert(m->row > 0);

	if (m->data != NULL) {
		memset(m->data, 0, m->col * m->row * sizeof(float));
		return;
	}

	m->data = calloc(m->row * m->col, sizeof(float));
	return;
}



// Add matrix v with u
void mat_add(Mat* u, Mat* v) {
	assert(u->col == v->col);
	assert(u->row == v->row);

	for (uint64_t i = 0; i < u->col; i++) {
		for (uint64_t j = 0; j < u->row; j++) {
			uint64_t index = i * u->row + j;
			u->data[index] += v->data[index];
		}
	}

	return;
}

// Scale matrix with a constant s
void mat_scale(Mat* u, float s) {
	assert(u != NULL);
	assert(u->data != NULL);

	for (uint64_t i = 0; i < u->col; i++) {
		for (uint64_t j = 0; j < u->row; j++) {
			uint64_t index = i * u->row + j;
			u->data[index] *= s;
		}
	}

	return;
}

// Multiply matrix u and v
Mat* mat_mul(Mat* u, Mat* v) {
	assert(u != NULL && u->data != NULL);
	assert(v != NULL && u->data != NULL);
	assert(u->col == v->row);
	// New mat size: u->row, v->col
	Mat* ret = mat_new(u->row, v->col);

	for (uint64_t i = 0; i < ret->col; i++) {
		for (uint64_t j = 0; j < ret->row; j++) {
			uint64_t index_ret = i * ret->row + j;
			float ret_value = 0;
			for (uint64_t k = 0; k < u->col; k++) {
				uint64_t index_u = k * ret->row + j;
				uint64_t index_v = i * ret->row + k;
				ret_value += u->data[index_u] * v->data[index_v];
			}
			ret->data[index_ret] = ret_value;
		}
	}

	return ret;
}











