#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define SHM_KEY 0x1234
#define FILE1 "movie-100k_1.txt"
#define FILE2 "movie-100k_2.txt"

float compute_average(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("Cannot open file");
        exit(1);
    }

    int userID, movieID, rating;
    long timestamp;
    long sum = 0;
    long count = 0;

    while (fscanf(f, "%d\t%d\t%d\t%ld", &userID, &movieID, &rating, &timestamp) == 4) {
        sum += rating;
        count++;
    }
    fclose(f);

    if (count == 0) return 0.0;
    return (float)sum / count;
}

int main() {
    int shmid;
    float *avg;

    shmid = shmget(SHM_KEY, 2 * sizeof(float), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    avg = (float *) shmat(shmid, NULL, 0);
    if (avg == (float *) -1) {
        perror("shmat");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        avg[0] = compute_average(FILE1);
        printf("Child 1 (PID %d): average of %s = %.2f\n", getpid(), FILE1, avg[0]);
        shmdt(avg);
        exit(0);
    }
    pid_t pid2 = fork();
    if (pid2 == 0) {
        avg[1] = compute_average(FILE2);
        printf("Child 2 (PID %d): average of %s = %.2f\n", getpid(), FILE2, avg[1]);
        shmdt(avg);
        exit(0);
    }

   
    wait(NULL);
    wait(NULL);

   
    printf("\nAverage rating from %s: %.2f\n", FILE1, avg[0]);
    printf("Average rating from %s: %.2f\n", FILE2, avg[1]);
    printf("Overall average rating: %.2f\n", (avg[0] + avg[1]) / 2.0);

    
    shmdt(avg);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}
