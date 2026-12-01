#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern void saxpy_asm(int n, float A, float* X, float* Y, float* Z);
extern void saxpy_c(int n, float A, float* X, float* Y, float* Z);

int main() {
	double avg_time_c = 0.0;
	double avg_time_asm = 0.0;

	int runs = 30;
	int sanity_check = 1;

	int n;				// Array length
	float A;			// Multiplier

	printf("N: ");
	scanf_s("%d", &n);

	printf("A: ");
	scanf_s("%f", &A);

	int display = (n < 10 ? n : 10);

	// Dynamically allocate memory for arrays X, Y, Z_c, and Z_asm

	float* X = malloc(n * sizeof(float));
	float* Y = malloc(n * sizeof(float));
	float* Z_c = malloc(n * sizeof(float));
	float* Z_asm = malloc(n * sizeof(float));

	// Check if allocation is successful

	if (!X || !Y || !Z_c || !Z_asm) {
		fprintf(stderr, "ERROR: Memory allocation failed\n");
		return 1;
	}

	// Random float numbers for X[] and Y[]
	for (int i = 0; i < n; i++) {
		X[i] = (float)rand() / RAND_MAX;
		Y[i] = (float)rand() / RAND_MAX;
	}
	// Runs 30 times
	// Run the C implementation and measure the time taken

	clock_t clockC_start = clock();

	for (int i = 0; i < runs; i++) {
		saxpy_c(n, A, X, Y, Z_c);
	}

	clock_t clockC_end = clock();

	avg_time_c = (clockC_end - clockC_start) / (double) runs / CLOCKS_PER_SEC * 1000000;


	// Run the ASM implementation and measure the time taken

	clock_t clockASM_start = clock();

	for (int i = 0; i < runs; i++) {
		saxpy_asm(n, A, X, Y, Z_asm);
	}

	clock_t clockASM_end = clock();

	avg_time_asm = (clockASM_end - clockASM_start) / (double) runs / CLOCKS_PER_SEC * 1000000;

	printf("\nSanity Check for first %d elements of the arrays:\n\n", display);

	for (int i = 0; i < display; i++) {
		printf("Z_c[%d] = %f, Z_asm[%d] = %f\n", i, Z_c[i], i, Z_asm[i]);
	}

	printf("\nAverage time in C = %lf microseconds\n", avg_time_c);
	printf("Average time in ASM = %lf microseconds\n", avg_time_asm);

	// Full sanity check Z_c and Z_asm for equality

	for (int i = 0; i < n; i++) {
		if (Z_c[i] != Z_asm[i]) {
			sanity_check = 0;
			break;
		}
	}

	printf("\n");

	if (sanity_check) {
		printf("All elements are equal.\n");
	} else {
		printf("ERROR: Arrays Z_c and Z_asm are not equal\n");
	}

	// Release memory

	free(X);
	free(Y);
	free(Z_c);
	free(Z_asm);

	X = NULL;
	Y = NULL;
	Z_c = NULL;
	Z_asm = NULL;

	return 0;
}