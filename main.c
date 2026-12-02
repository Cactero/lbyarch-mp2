#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
static double get_time_ms(void) {
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER counter;
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart * 1000.0 / (double)freq.QuadPart;
}
static double get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
}

extern void imgCvtGrayFloatToInt(int height, int width, const float* src, uint8_t* dst);

static void run_benchmark(int height, int width, int runs) {
    size_t total = (size_t)height * (size_t)width;
    size_t i;
    int r;
    double total_ms = 0.0;
    double start, end, avg_ms;
    float* floatImg = (float*)malloc(total * sizeof(float));
    uint8_t* intImg = (uint8_t*)malloc(total * sizeof(uint8_t));

    if (!floatImg || !intImg) {
        fprintf(stderr, "Memory allocation failed for %dx%d\n", height, width);
        free(floatImg);
        free(intImg);
        return;
    }

    for (i = 0; i < total; i++) {
        floatImg[i] = (float)rand() / (float)RAND_MAX;
    }

    for (r = 0; r < runs; r++) {
        start = get_time_ms();
        imgCvtGrayFloatToInt(height, width, floatImg, intImg);
        end = get_time_ms();
        total_ms += (end - start);
    }

    avg_ms = total_ms / runs;
    printf("Size %4d x %-4d | Runs: %d | Avg Time: %.6f ms (%.3f us)\n",
           height, width, runs, avg_ms, avg_ms * 1000.0);

    free(floatImg);
    free(intImg);
}

int main(void) {
    int height = 0, width = 0;
    int r, c;
    const int RUNS = 30;
    size_t total, i;
    float* floatImg;
    uint8_t* intImg;

    srand((unsigned int)time(NULL));

    printf("Enter height and width: ");
    if (scanf("%d %d", &height, &width) != 2 || height <= 0 || width <= 0) {
        fprintf(stderr, "Invalid dimensions.\n");
        return 1;
    }

    total = (size_t)height * (size_t)width;
    floatImg = (float*)malloc(total * sizeof(float));
    intImg = (uint8_t*)malloc(total * sizeof(uint8_t));

    if (!floatImg || !intImg) {
        fprintf(stderr, "Memory allocation failed.\n");
        free(floatImg);
        free(intImg);
        return 1;
    }

    printf("Enter %lu float pixel values (0.0 to 1.0):\n", (unsigned long)total);
    for (i = 0; i < total; i++) {
        if (scanf("%f", &floatImg[i]) != 1) {
            fprintf(stderr, "Invalid pixel input.\n");
            free(floatImg);
            free(intImg);
            return 1;
        }
    }

    imgCvtGrayFloatToInt(height, width, floatImg, intImg);

    printf("\nOutput (uint8 grayscale):\n");
    for (r = 0; r < height; r++) {
        for (c = 0; c < width; c++) {
            printf("%u", intImg[r * width + c]);
            if (c < width - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }

    free(floatImg);
    free(intImg);

    printf("\n--- Assembly Function Benchmark ---\n");
    run_benchmark(10, 10, RUNS);
    run_benchmark(100, 100, RUNS);
    run_benchmark(1000, 1000, RUNS);

    return 0;
}
