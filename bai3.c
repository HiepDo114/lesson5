#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>


int signal_count = 0;
void child_signal_handler(int signum) {
    signal_count++;
    printf("Process con (PID=%d): Nhận tín hiệu SIGUSR1 lần %d từ process cha\n", 
           getpid(), signal_count);
}

int main() {
    pid_t pid;
    pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }
    else if (pid == 0) {
        signal(SIGUSR1, child_signal_handler);
        printf("Process con đang chờ nhận tín hiệu...\n");
        while(1) {
            pause(); 
        }
    }
    else {
    
        sleep(2);
        
        // Gửi tín hiệu SIGUSR1 cho process con 5 lần
        for(int i = 1; i <= 5; i++) {
            printf("\nProcess cha gửi tín hiệu SIGUSR1 lần %d đến process con (PID=%d)\n", 
                   i, pid);
            kill(pid, SIGUSR1);
            sleep(1); 
        }
        
        sleep(1);
    
        kill(pid, SIGKILL);
        
        wait(NULL);
    }
    
    return 0;
}