// NAME : ABAH JAMES UNEKWUOJO
// MATRIC NO: AUL/CMP/22/090
// LEVEL: 400L

// producer_consumer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h> //like mutex to lock and unlock



#define SHARED 1

#define BUFFER_SIZE 5

int buffer [BUFFER_SIZE];
int count = 0;

sem_t mutex;

void * producer(void *arg){
    int item, i;
    
    for (i=0; i<20; i++){
        item = i;
        sem_wait(&mutex);
        buffer[count++] = item;
        sem_post(&mutex);
        printf("Producer produces item of %d \n", item);
    }
    
    return NULL;
}


void * consumer(void *arg){
    int i, item;
    for (i=0; i<20; i++){
        sem_wait(&mutex);
        item = buffer[count--];
        sem_post(&mutex);
        printf("Consumer consumes item of %d \n", item);
    }
    
    return NULL;
}

void print_name(){
    printf("NAME: ABAH JAMES UNEKWUOJO \n");
    printf("MATRIC NO: AUL/CMP/22/090 \n");
    printf("LEVEL: 400 \n");
}


int main()
{
    pthread_t prod, cons;
    
    sem_init(&mutex, SHARED, 1);

    print_name();
    
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);
    
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);
    
    sem_destroy(&mutex);

    return 0;
}