#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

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
		arr[i] = ((float)rand() / (float)RAND_MAX) * 20.0 - 10.0;
		//printf("number arr[%lld] = %f\n", i, arr[i]);
	}

	return arr;
}

int main() {
	clock_t start, end;
	int n = pow(2,24);
	float c_sdot_time;
	float s_sdot_time;
	float *A = get_array(n);
	float *B = get_array(n);
	float c_sdot = 0.0;
	float s_sdot = 0.0;

	//for (int i = 0; i < 30; i++) {
	start = clock();
	c_sdot = c_sdotfunc(A, B, n);
	end = clock();
	c_sdot_time = (float)(end - start) / CLOCKS_PER_SEC;
	printf("The sum for c kernel is %f\n", c_sdot);
	printf("Total time for c kernel is %f\n", c_sdot_time);
	//}

	start = clock();
	s_sdot = s_sdotfunc(A, B, n);
	end = clock();
	s_sdot_time = (float)(end - start) / CLOCKS_PER_SEC;
	printf("The sum for x86-64 kernel is %f\n", s_sdot);
	printf("Total time for x86-6 kernel is %f\n", s_sdot_time);

	if (c_sdot == s_sdot)
		printf("\nEQUAL BAYBEE!!\n");
	else
		printf("\nnot equal..!\n");

	free(A);
	free(B);

	return 0;
}
