#include <stdio.h>
#include <pthread.h>    // 리눅스 사용
#include <stdlib.h>
#include <time.h>

int arr[10000];
void* quick_sort_bridge(void* arg);

typedef struct {    // typedef 사용시 int 처럼 하나의 타입으로 받아들여짐
    int start;
    int end;
}Data;

void swap(int *a,int *b){
    int tmp;
    tmp=*a;
    *a=*b;
    *b=tmp;
    return;
}

void quick_sort(int start,int end){
    if(start>=end)
        return;
    int key_last=arr[end];   // 기준 키
    int a=start-1;       // 검사하는 키
    // a - 기준 키보다 작은값들을 모아놓은곳의 마지막 인덱스표시
    for(int i=start;i<end;i++){
        if(key_last>arr[i]){
            a+=1;   // 데이터량 증가
            swap(arr+i,arr+a);
        }
    }
    // 수행하면 a까지 인덱스는 모두 key_last 보다 작다
    swap(arr+a+1,arr+end);
    if (start < a) {        // 왼쪽부분을 스레드 생성할것임
        pthread_t pid1;
        Data *front = malloc(sizeof(Data));
        front->start = start;
        front->end = a;

        pthread_create(&pid1, NULL, quick_sort_bridge, front);
        
        // 오른쪽은 현재 스레드에서 직접 수행
        quick_sort(a + 2, end);
        
        pthread_join(pid1, NULL);
    } else {
        // 왼쪽이 정렬할 게 없으면 오른쪽만 수행
        quick_sort(a + 2, end);
    }
}

void* quick_sort_bridge(void* arg) {        //gemini
    // 만능 상자(void*)를 열어서 구조체로 다시 해석(Casting)
    Data* data = (Data*)arg;
    // 진짜 함수 호출
    quick_sort(data->start, data->end);
    free(data);
    return NULL; // void* 반환 규격을 맞추기 위해 NULL 반환
}


int main(){
    srand(time(NULL)); 
    for (int i = 0; i < 10000; i++) {
        arr[i] = rand() % 10000; // 0 ~ 9999 사이의 난수
    }
    quick_sort(0,9999);
    for(int i=0;i<10;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    return 0;
}