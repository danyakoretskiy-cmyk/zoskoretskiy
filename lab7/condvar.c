#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <string.h>

#define READERS 10
#define RECORDS 10

char shared_text[100] = "Record 0";
int number = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *writer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= RECORDS; i++) {
        sleep(1);
        pthread_mutex_lock(&mutex);
        number = i;
        snprintf(shared_text, sizeof(shared_text), "Record %d", number);
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *reader(void *arg)
{
    int id = *(int *)arg;
    int last = 0;
    while (1) {
        char text[100];
        int current;
        pthread_mutex_lock(&mutex);
        while (number == last)
            pthread_cond_wait(&cond, &mutex);
        current = number;
        strcpy(text, shared_text);
        pthread_mutex_unlock(&mutex);
        printf("Reader %d | TID %ld | %s\n", id,
               (long)syscall(SYS_gettid), text);
        last = current;
        if (current == RECORDS)
            break;
    }
    return NULL;
}

int main(void)
{
    pthread_t w, r[READERS];
    int ids[READERS];
    for (int i = 0; i < READERS; i++) {
        ids[i] = i + 1;
        if (pthread_create(&r[i], NULL, reader, &ids[i]) != 0)
            return 1;
    }
    if (pthread_create(&w, NULL, writer, NULL) != 0)
        return 1;
    pthread_join(w, NULL);
    for (int i = 0; i < READERS; i++)
        pthread_join(r[i], NULL);
    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&mutex);
    return 0;
}
