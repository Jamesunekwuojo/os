
// synchronization

#include <stdio.h>
#include<pthread.h>

pthread_mutex_t myMutex; //keyword for the data type, myMutex is variable my
static volatile int balance = 0;

void *deposit(void * parameter){
    
    char * who = parameter;
    int i;
    
    printf("%s deposits money %d \n", who, balance );
    for (i = 0; i<10000; i++){
        pthread_mutex_lock(&myMutex);
        balance = balance + 1;
        pthread_mutex_unlock(&myMutex);
        printf("%s saved money %d \n", who, balance);
    }
    printf("%s saved money %d \n", who, balance);
}

void print_name(){
    printf("NAME: ABAH JAMES UNEKWUOJO \n");
    printf("MATRIC NO: AUL/CMP/22/090 \n");
    printf("LEVEL: 400 \n");
}

int main(){
    
    pthread_t P1,P2;
    //pthread_t is data type like int and float 
    
    pthread_mutex_init(&myMutex, 0);
    // to initialize it

    
    pthread_create (&P1, NULL, deposit, "bintu");
    pthread_create (&P2, NULL, deposit, "bello");
    
    pthread_join(P1, NULL);
    pthread_join(P2, NULL);
    
    pthread_mutex_destroy(&myMutex); //we destroy the mutext after we're done 

    
    
    
    printf("total deposit for both threads is %d\n", balance);
    print_name();
    
    return 0;
}