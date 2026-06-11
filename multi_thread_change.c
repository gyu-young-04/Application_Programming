#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <pthread.h>

int num=0;
void* change(void* a){
    for(int i=0;i<1000000;i++){
        num++;
    }
    return NULL;
}

int main(){
    pthread_t pid1,pid2;
    pthread_create(&pid1,NULL,change,NULL);
    pthread_create(&pid2,NULL,change,NULL);
    pthread_join(pid1,NULL);
    pthread_join(pid2,NULL);
    printf("%d\n",num);
    return 0;
}