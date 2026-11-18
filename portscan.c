#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include <errno.h>

int scan_port(const char *target_ip, int port, int timeout_ms) {
    int sockfd;
    struct sockaddr_in target_addr;
    struct timeval timeout;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket 创建失败");
        return -1;
    }

    timeout.tv_sec = timeout_ms / 1000;
    timeout.tv_usec = (timeout_ms % 1000) * 1000;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    memset(&target_addr, 0, sizeof(target_addr));
    target_addr.sin_family = AF_INET;
    target_addr.sin_port = htons(port);
    inet_pton(AF_INET, target_ip, &target_addr.sin_addr);

    struct timeval start, end;
    gettimeofday(&start, NULL);

    int ret = connect(sockfd, (struct sockaddr *)&target_addr, sizeof(target_addr));
    
    gettimeofday(&end, NULL);

    if (ret == 0) {
        double latency = (end.tv_sec - start.tv_sec) * 1000.0 
                       + (end.tv_usec - start.tv_usec) / 1000.0;
        printf("[+] 端口 %4d 开放 | 响应时延: %.2f ms\n", port, latency);
        close(sockfd);
        return 1;
    } else {
        close(sockfd);
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("=== 简易 TCP 端口扫描器 ===\n");
        printf("用法: %s <目标IP> <起始端口> <结束端口>\n", argv[0]);
        printf("示例: %s 127.0.0.1 1 1000\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];
    int start = atoi(argv[2]);
    int end = atoi(argv[3]);
    int timeout = 800;

    printf("开始扫描目标: %s\n端口范围: %d - %d\n\n", ip, start, end);

    int open_count = 0;
    for (int port = start; port <= end; port++) {
        int res = scan_port(ip, port, timeout);
        if (res == 1) open_count++;
    }

    printf("\n扫描完成，共发现 %d 个开放端口\n", open_count);
    return 0;
}
