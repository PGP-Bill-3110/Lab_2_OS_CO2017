#include <pthread.h>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define QUEUE_NAME "/two_way_queue"
#define MAX_SIZE 100

mqd_t mq;
pthread_mutex_t print_mutex = PTHREAD_MUTEX_INITIALIZER;


void* sender(void* arg) {
    char msg[MAX_SIZE];
    while (1) {
        pthread_mutex_lock(&print_mutex);
        printf("Sender: ");
        fflush(stdout);
        pthread_mutex_unlock(&print_mutex);

        if (fgets(msg, MAX_SIZE, stdin) == NULL)
            continue;

        msg[strcspn(msg, "\n")] = 0;  

        if (mq_send(mq, msg, strlen(msg) + 1, 0) == -1) {
            perror("mq_send");
            exit(1);
        }

        if (strcmp(msg, "exit") == 0)
            break;

        usleep(100000); 
    }
    return NULL;
}


void* receiver(void* arg) {
    char msg[MAX_SIZE];
    while (1) {
        ssize_t bytes = mq_receive(mq, msg, MAX_SIZE, NULL);
        if (bytes >= 0) {
            msg[bytes] = '\0';
            if (strcmp(msg, "exit") == 0)
                break;

            pthread_mutex_lock(&print_mutex);
            printf("Receiver got: %s\n", msg);
            fflush(stdout);
            pthread_mutex_unlock(&print_mutex);
        } else {
            perror("mq_receive");
            exit(1);
        }
    }
    return NULL;
}

int main() {
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_SIZE;
    attr.mq_curmsgs = 0;

   
    mq_unlink(QUEUE_NAME);
    mq = mq_open(QUEUE_NAME, O_CREAT | O_RDWR, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        exit(1);
    }

    pthread_t t1, t2;
    pthread_create(&t1, NULL, sender, NULL);
    pthread_create(&t2, NULL, receiver, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    mq_close(mq);
    mq_unlink(QUEUE_NAME);
    pthread_mutex_destroy(&print_mutex);

    return 0;
}
