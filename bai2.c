#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int counter = 0;


void alarm_handler(int sig) {
    counter++;
    printf("Timer: %d seconds\n", counter);
    alarm(1);
}
int main() {
    printf("Chương trình sẽ đếm thời gian và dừng sau 10 giây\n\n");
    
    signal(SIGALRM, alarm_handler);
    
    alarm(1);
    
    while(counter < 10) {
        pause(); 
    }
    return 0;
}