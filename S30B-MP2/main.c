#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

const int RUNS = 20;

extern void asm_dot_product(int n, const double *A, const double *B, double *sdot);

// C_Kernel: Computes Dot Product
void c_dot_product(int n, const double *A, const double *B, double *sdot) {
	double sum = 0;
	for (int i = 0; i < n; i++) {
		sum += A[i] * B[i];
	}
	*sdot = sum;
}


// Get the current time in ms using high-res performance counter
double now_ms(void) {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
}

// Verifies correctness of the two kernels
int verify_correctness(double sdot_c, double sdot_asm) {
	double difference = fabs(sdot_c - sdot_asm);
	return difference <= 1e-9 * fabs(sdot_c);
}


// Runs Kernel at exponent size
void run_kernel(int exponent) {
	// Calculate vector size n = 2^exponent
	int n = (int)pow(2, exponent);
	size_t bytes = (size_t)n * sizeof(double);

	// Allocate memory for vectors A and B
	double* A = (double*)malloc(bytes);
	double* B = (double*)malloc(bytes);

	// Initialize vectors
	double valA = (double)rand() / (RAND_MAX + 1.0);
	double valB = (double)rand() / (RAND_MAX + 1.0);
	for (int j = 0; j < n; j++) {
		A[j] = valA;
		B[j] = valB;
	}

	// Stores results and timing
	double sdot_c = 0.0;
	double sdot_asm = 0.0;
	double total_time_c = 0.0;
	double total_time_asm = 0.0;

	// Run dot product kernels 20 times & calculate average time
	for (int run = 0; run < RUNS; run++) {
		// C Kernel
		double t0 = now_ms();
		c_dot_product(n, A, B, &sdot_c);
		total_time_c += now_ms() - t0;

		// Asm Kernel
		t0 = now_ms();
		asm_dot_product(n, A, B, &sdot_asm);
		total_time_asm += now_ms() - t0;
	}

	// Print results
	printf("========================================\n");
	printf("Vector Size n = 2^%d (%d)\n", exponent, n);
	printf("> C sdot   = %.6f   avg time = %.4f ms\n", sdot_c, total_time_c / RUNS);
	printf("> Asm sdot = %.6f   avg time = %.4f ms\n\n", sdot_asm, total_time_asm / RUNS);

	// Verify correctness of the two kernels
	if (verify_correctness(sdot_c, sdot_asm)) {
		printf("[Correctness Verified]: Both Kernels' results match.\n");
	}
	else {
		printf("[Correctness Failed]: Kernel results do not match.\n");
	}
	printf("\n");

	free(A);
	free(B);
}


// Main Program
int main(void) {
	#ifdef _DEBUG
		printf("Debug mode is enabled.\n");
	#else
		printf("Release mode is enabled.\n");
	#endif

	printf("\n");

	srand(12345);
	int exponents[] = { 20, 24, 28 };

	// Run the kernel for each exponent
    for (int i = 0; i < 3; i++) {
		run_kernel(exponents[i]);
    }

	return 0;
}