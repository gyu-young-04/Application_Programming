#include <stdio.h>
#include <pthread.h>        // 리눅스 환경이라 존재
#include <stdlib.h>


void *howdy(void * a){  // 매개변수와 리턴값이 정해지지않았다는 규격
    printf("hello world!");
    return NULL;
}

int main(){
    pthread_t tid;      // 스레드 아이디 저장할곳
    pthread_create(&tid,NULL,howdy,NULL);      
// 스레드 생성 (어디에,어떤정보들(기본값-null),어떤함수,함수에 전달할 매개변수)
    pthread_join(tid, NULL);
    // 지금있는 함수에서 tid 함수가 끝날때까지 기다려주겠다 (연결)
    exit(0);    // 어떤 스레드에서 사용하더라도 모든 작업 강제종료시킴
}