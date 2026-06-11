#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/socket.h>     // socket 사용 헤더파일
#include <netinet/in.h>     // 통신을 위한 헤더파일
#include <unistd.h>

// 공유할 좌표 구조체 
typedef struct {
    int x;
    int y;
    int player_id;
} Point;

int client_socks[2]; // PC1, PC2의 소켓 저장
pthread_mutex_t lock; // 데이터 보호용 자물쇠

void* handle_client(void* arg) {
    int my_id = *(int*)arg;
    int my_sock = client_socks[my_id];
    int other_sock = client_socks[1 - my_id]; // 상대방 소켓
    Point p;
    // 클라이언트로부터 좌표를 계속 기다림 (recv)
    while (recv(my_sock, &p, sizeof(Point), 0) > 0) {
        // [공유 자원 접근] 뮤텍스로 잠금
        pthread_mutex_lock(&lock);
        printf("플레이어 %d가 좌표 (%d, %d)를 보냈습니다.\n", p.player_id, p.x, p.y);
        
        // 상대방에게 받은 좌표를 그대로 전달 (Relay)
        send(other_sock, &p, sizeof(Point), 0);
        pthread_mutex_unlock(&lock);
    }

    printf("플레이어 %d 접속 종료\n", my_id + 1);
    close(my_sock);
    return NULL;
}

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(8080), INADDR_ANY};
    
    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 2);
    pthread_mutex_init(&lock, NULL);

    printf("서버 가동 중... 두 명의 플레이어를 기다립니다.\n");

    for (int i = 0; i < 2; i++) {
        client_socks[i] = accept(server_fd, NULL, NULL);
        printf("플레이어 %d 연결됨!\n", i + 1);
        
        int* id = malloc(sizeof(int));
        *id = i;
        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, id);
    }

    // 메인 함수는 죽지 않고 대기
    while(1) sleep(1);
    return 0;
}