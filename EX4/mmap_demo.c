#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define FILEPATH "shared.txt"
#define SIZE 1024

int main() {
    int fd;
    char *map;

    fd = open(FILEPATH, O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    ftruncate(fd, SIZE);

    map = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    pid_t pid = fork();

    if (pid == 0) {
       
        sleep(1);
        printf("Child read: %s\n", map);
        strcpy(map, "Child has updated the message!");
        munmap(map, SIZE);
        close(fd);
        exit(0);
    } else {
     
        strcpy(map, "Hello from parent!");
        printf("Parent wrote message.\n");
        wait(NULL);
        printf("Parent read back: %s\n", map);
    }

    
    munmap(map, SIZE);
    close(fd);
    unlink(FILEPATH); 

    return 0;
}
