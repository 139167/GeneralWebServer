#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "request.h"
#include "response.h"
#include "util.h"

#define BUFFER_SIZE 8192

void handle_request(int client_fd, const char *document_root) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    
    // 读取请求
    bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("read failed");
        send_error_response(client_fd, 500, "Internal Server Error");
        return;
    }
    buffer[bytes_read] = '\0';
    
    // 解析请求方法 (只支持 GET)
    char *method = strtok(buffer, " ");
    if (method == NULL || strcmp(method, "GET") != 0) {
        send_error_response(client_fd, 501, "Not Implemented");
        return;
    }
    
    // 解析请求路径
    char *path = strtok(NULL, " ");
    if (path == NULL) {
        send_error_response(client_fd, 400, "Bad Request");
        return;
    }
    
    // 处理路径
    char full_path[1024];
    if (strcmp(path, "/") == 0) {
        snprintf(full_path, sizeof(full_path), "%s/index.html", document_root);
    } else {
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
    }
    
    // 检查文件是否存在并可读
    if (access(full_path, R_OK) == -1) {
        send_error_response(client_fd, 404, "Not Found");
        return;
    }
    
    // 发送文件
    send_file_response(client_fd, full_path);
}