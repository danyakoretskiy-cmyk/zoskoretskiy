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
pthread_rwlock_t lock = PTHREAD_RWLOCK_INITIALIZER;

void *writer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= RECORDS; i++) {
        sleep(1);
        pthread_rwlock_wrlock(&lock);
        number = i;
        snprintf(shared_text, sizeof(shared_text), "Record %d", number);
        pthread_rwlock_unlock(&lock);
    }
    return NULL;
}

void *reader(void *arg)
{
    int id = *(int *)arg;
    int last = -1;
    while (1) {
        char text[100];
        int current;
        pthread_rwlock_rdlock(&lock);
        current = number;
        strcpy(text, shared_text);
        pthread_rwlock_unlock(&lock);
        if (current != last) {
            printf("Reader %d | TID %ld | %s\n", id,
                   (long)syscall(SYS_gettid), text);
            last = current;
        }
        if (current == RECORDS)
            break;
        usleep(100000);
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
    pthread_rwlock_destroy(&lock);
    return 0;
}
