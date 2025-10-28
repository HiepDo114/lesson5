#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/select.h>


void sigint_handler(int sig) {
    printf("\nSIGINT received.\n");
    fflush(stdout);
}

void sigterm_handler(int sign) {
    printf("\nSIGTERM received. Thoát chương trình.\n");
    exit(0);
}

int main() {
    signal(SIGINT, sigint_handler);
    signal(SIGTERM, sigterm_handler);
    
    printf("Chương trình đang chạy...\n");
    printf("Hướng dẫn:\n");
    printf("- Nhấn Ctrl+C để gửi tín hiệu SIGINT\n");
    printf("- Gõ lệnh 'kill -TERM %d' từ terminal khác để gửi SIGTERM\n", getpid());
    printf("- Nhập dữ liệu và nhấn Enter để hiển thị trên console\n\n");
    
    fd_set readfds;
    struct timeval tv;
    char buffer[256];
    
    while(1) {
        // Khởi tạo fd_set
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        
        // Thiết lập timeout
        tv.tv_sec = 1;
        tv.tv_usec = 0;
        
        // Sử dụng select() để kiểm tra input từ bàn phím
        int ret = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);
        
        if (ret == -1) {
            // Lỗi xảy ra (có thể do tín hiệu ngắt)
            continue;
        } else if (ret) {
            // Có dữ liệu từ stdin
            if (FD_ISSET(STDIN_FILENO, &readfds)) {
                if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                    printf("Nội dung nhập: %s", buffer);
                }
            }
        }
        // Nếu ret == 0, timeout xảy ra, tiếp tục vòng lặp
    }
    
    return 0;
}