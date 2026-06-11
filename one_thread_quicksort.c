#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int arr[10000];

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
    quick_sort(start,a);
    quick_sort(a+2,end);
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