#ifndef MATISM_OP_H
#define MATISM_OP_H

#include <stdint.h>

// Basic OP Nodes, everything should be built on top of these nodes.
typedef enum {
	OP_MATMUL, OP_ADD, OP_SOFTMAX, OP_INPUT
} OpNode;

// Simple matrix
typedef struct {
	float* data;
	uint64_t row;
	uint64_t col;
} Mat;

Mat* mat_new(uint64_t, uint64_t);
Mat* mat_from(float* data, uint64_t m, uint64_t n);
Mat* mat_mul(Mat*, Mat*);
void mat_add(Mat*, Mat*);
void mat_print(Mat*);


#endif
