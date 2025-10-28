#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>


int sigint_count = 0;

void sigint_handler(int sig) {
    sigint_count++;
    printf("\nSIGINT received\n");
    
    if (sigint_count >= 3) {
        printf("Đã nhận SIGINT 3 lần. Thoát chương trình...\n");
        exit(0);
    }
    
  
}

int main() {
    
    signal(SIGINT, sigint_handler);
    printf("Nhấn Ctrl+C để gửi tín hiệu SIGINT\n");
    
    while (1) {
        printf("Đang chờ tín hiệu (đã nhận %d/3 SIGINT)\n", sigint_count);
        sleep(2); 
    }
    
    return 0;
}