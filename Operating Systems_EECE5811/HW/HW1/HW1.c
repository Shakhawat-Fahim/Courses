#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 5

int buffer = 0;
int produced = 0;
int turn = 0; // 0 = producer's turn, 1 = consumer's turn

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
/*
lock
if not my turn → wait
produce/consume
change turn
signal consumer
unlock
*/


/* Producer thread */
void* producer(void* arg) {

    for (int i = 1; i <= MAX; i++) {

        pthread_mutex_lock(&mutex);

        while (turn != 0)
            pthread_cond_wait(&cond, &mutex);

        buffer = i;
        printf("Producer: %d\n", i);
        fflush(stdout);

        turn = 1;
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

/* Consumer thread */
void* consumer(void* arg) {

    for (int i = 1; i <= MAX; i++) {

        pthread_mutex_lock(&mutex);

        while (turn != 1)
            pthread_cond_wait(&cond, &mutex);

        printf("Consumer: %d\n", buffer);
        fflush(stdout);

        turn = 0;
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {

    pthread_t t1, t2;

    pthread_create(&t1, NULL, producer, NULL);
    pthread_create(&t2, NULL, consumer, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
