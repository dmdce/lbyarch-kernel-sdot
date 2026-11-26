#include <stdio.h>
#include <math.h>
#include <stdlib.h>

extern float s_sdotfunc(float *a, float *b, int n);

float c_sdotfunc(float *a, float*b, int n) {
	float sum = 0.0;
	for (int i = 0; i < n; i++) {
		sum += a[i] * b[i];
	}
	return sum;
}

float *get_array(int n) {
	float *arr = (float*)calloc((size_t)n, sizeof(float));

	for (int i = 0; i < n; i++) {
		arr[i] = ((float)rand() / (float)RAND_MAX) * 10.0 - 5.0;
		//printf("number arr[%lld] = %f\n", i, arr[i]);
	}

	return arr;
}

int main() {
	int n = pow(2,20);
	float *A = get_array(n);
	float *B = get_array(n);
	float c_sdot = 0.0;
	float s_sdot = 0.0;
	

	c_sdot = c_sdotfunc(A, B, n);
	printf("The sum for c kernel is %f\n", c_sdot);

	s_sdot = s_sdotfunc(A, B, n);
	printf("The sum for x86-64 kernel is %f\n", s_sdot);

	if (c_sdot == s_sdot)
		printf("\nEQUAL BAYBEE!!\n");
	else
		printf("\nnot equal..!\n");

	free(A);
	free(B);

	return 0;
}
