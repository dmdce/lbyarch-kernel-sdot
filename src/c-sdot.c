#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define iteration 30

extern float s_sdotfunc(float *a, float *b, int n);

float c_sdotfunc(float *a, float *b, int n) {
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
		// printf("arr[%d] = %f \n", i, arr[i]);
	}

	return arr;
}

float calculateAverage(float *arr, int n) {
	if (n <= 0) return 0;

	float sum = 0;
	for (int i = 0; i < n; i++) {
		sum += arr[i];
	}

	return sum / n;
}

int main() {
	// srand((unsigned)time(NULL)); // Unseeded randomization

	clock_t start, end;
	float c_sdot_time[iteration] = {0};
	float s_sdot_time[iteration] = {0};
	float ave_c_time;
	float ave_s_time;

	int n[] = {pow(2, 20), pow(2, 24), pow(2, 28)};
	size_t len = sizeof(n) / sizeof(n[0]);
	float c_sdot[iteration] = {0};
	float s_sdot[iteration] = {0};

	for (int j = 0; j < len; j++) {
		float* A = get_array(n[j]);
		float* B = get_array(n[j]);

		printf("Number of vectors: 2^%.0f\n", log2(n[j]));
		printf("----------------------------------------------------------------------------------------------------------------------------\n");
		printf("| %12s | %20.20s | %20.20s | %20.20s | %20.20s | %12s |\n", "Iteration #", "C Kernel Output", "C Kernel Time", "x86-64 Kernel Output", "x86-64 Kernel Time", "Equal?");

		for (int i = 0; i < iteration; i++) {
			printf("| %12d ", i + 1);
			start = clock();
			c_sdot[i] = c_sdotfunc(A, B, n[j]);
			end = clock();
			c_sdot_time[i] = (float)(end - start) / CLOCKS_PER_SEC;
			printf("| %20.4f ", c_sdot[i]);
			printf("| %20.4f ", c_sdot_time[i]);

			start = clock();
			s_sdot[i] = s_sdotfunc(A, B, n[j]);
			end = clock();
			s_sdot_time[i] = (float)(end - start) / CLOCKS_PER_SEC;
			printf("| %20.4f ", s_sdot[i]);
			printf("| %20.4f ", s_sdot_time[i]);

			if (c_sdot[i] == s_sdot[i])
				printf("| %12s |\n", "Yes");
			else
				printf("| %12s |\n", "! No");
		}

		printf("----------------------------------------------------------------------------------------------------------------------------\n");

		ave_c_time = calculateAverage(c_sdot_time, iteration);
		ave_s_time = calculateAverage(s_sdot_time, iteration);

		printf("Average C Kernel Time: %.4f\n", ave_c_time);
		printf("Average x86-64 Kernel Time: %.4f\n\n", ave_s_time);

		free(A);
		free(B);
	}

	return 0;
}