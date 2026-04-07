//Prefix sum project
//Yomna Mohamed - 221005448
//Toqa Hossam - 221004061
//Ledia Joseph - 221005568

#include <stdio.h>
#include <math.h>
#include <time.h>
#include <windows.h>
#include <stdlib.h>
#include <omp.h>

double get_time_diff(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER frequency) {
    return (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;//divide freq 3ashan ne7awelha le seconds
}


int main() {

    int size = pow(2, 4);
    int* arr = (int*)malloc(sizeof(int) * size);

    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }


    LARGE_INTEGER freq, start_seq, end_seq;
    QueryPerformanceFrequency(&freq);   // number of ticks per second
    QueryPerformanceCounter(&start_seq);// number of ticks in the hardware at this moment

    //Sequential
    for (int i = 1; i < size; i++)
        arr[i] += arr[i - 1];


    QueryPerformanceCounter(&end_seq); // number of ticks in the hardware at this moment
    double time_seq = get_time_diff(start_seq, end_seq, freq); // seconds

    printf("Sequential results: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");


    //Reset the array
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }


    //Blelloch scan

    LARGE_INTEGER start_blelloch, end_blelloch;
    QueryPerformanceCounter(&start_blelloch);

    int n = 0, s = 1;
    while (pow(2, n) < size) {
        #pragma omp parallel for
        for (int i = pow(2, s) - 1; i <= size; i += pow(2, s)) {
            int y = i - pow(2, n);
            arr[i] = arr[i] + arr[y];
        }
        n++;
        s++;
    }

    n = log2(size) - 1;

    while (n) {
        #pragma omp parallel for
        for (int y = pow(2, n) - 1; y < size - 1; y += 2 * (pow(2, (n - 1)))) {
            int x = pow(2, (n - 1));
            arr[x + y] = arr[x + y] + arr[y];
        }
        n--;
    }

    QueryPerformanceCounter(&end_blelloch);
    double time_blelloch = get_time_diff(start_blelloch, end_blelloch, freq);

    printf("\nBelolloch scan results:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");


    printf("Time for Sequential Prefix Sum: %f seconds\n", time_seq);
    printf("Time for parallel Prefix Sum: %f seconds\n", time_blelloch);


    // Speedup Calculation
    if (time_blelloch > 0) {
        printf("Speedup: %.2f\n", time_seq / time_blelloch);
    }
    else {
        printf("Blelloch time too fast to measure accurately.\n");
    }

    free(arr);

    return 0;
}