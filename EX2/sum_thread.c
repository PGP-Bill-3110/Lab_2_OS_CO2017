#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    long long start;
    long long end;
    long long partial_sum;
} ThreadData;

void *partial_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    long long sum = 0;
    for (long long i = data->start; i <= data->end; i++) {
        sum += i;
    }
    data->partial_sum = sum;
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <numThreads> <n>\n", argv[0]);
        return 1;
    }

    int numThreads = atoi(argv[1]);
    long long n = atoll(argv[2]);

    pthread_t threads[numThreads];
    ThreadData data[numThreads];

    long long chunk = n / numThreads;
    long long total = 0;

    printf("Calculating sum(1..%lld) using %d threads...\n", n, numThreads);

    for (int i = 0; i < numThreads; i++) {
        data[i].start = i * chunk + 1;
        data[i].end = (i == numThreads - 1) ? n : (i + 1) * chunk;
        pthread_create(&threads[i], NULL, partial_sum, &data[i]);
    }

    =
    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
        total += data[i].partial_sum;
    }

    printf("Result = %lld\n", total);
    return 0;
}
