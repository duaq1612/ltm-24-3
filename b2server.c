#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>

#define PATTERN "0123456789"
#define PAT_LEN 10

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Sử dụng: %s <Port>\n", argv[0]);
        return 1;
    }

    // Tạo socket
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) {
        perror("Không tạo được socket");
        return 1;
    }

    // Cấu hình địa chỉ
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(argv[1]));
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(s, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Bind failed (Cổng có thể đang bị chiếm)");
        return 1;
    }

    // Listen
    listen(s, 5);
    printf("Server đang đợi kết nối tại cổng %s...\n", argv[1]);

    // Accept
    struct sockaddr_in caddr;
    socklen_t clen = sizeof(caddr);
    int c = accept(s, (struct sockaddr*)&caddr, &clen);
    printf("Đã có client kết nối từ: %s\n", inet_ntoa(caddr.sin_addr));

    char buf[1024];
    char leftover[PAT_LEN] = ""; // lưu phần dư
    while (1) {
        int n = recv(c, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;

        buf[n] = '\0';

        // 🔥 reset mỗi lần nhận
        int count = 0;

        // ghép leftover + dữ liệu mới
        char *temp = (char*)malloc(strlen(leftover) + n + 1);
        sprintf(temp, "%s%s", leftover, buf);

        // đếm chuỗi
        char *ptr = temp;
        while ((ptr = strstr(ptr, PATTERN)) != NULL) {
            count++;
            ptr += PAT_LEN;
        }

        // cập nhật leftover
        int t_len = strlen(temp);
        if (t_len >= PAT_LEN - 1) {
            strcpy(leftover, temp + t_len - (PAT_LEN - 1));
        } else {
            strcpy(leftover, temp);
        }

        // in kết quả
        printf("Lần này có '%s': %d\n", PATTERN, count);

        free(temp);
    }

    printf("Client đã ngắt kết nối.\n");

    close(c);
    close(s);
    return 0;
}