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
    
    // 读取客户端请求
    bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("read failed");
        send_error_response(client_fd, 500, "Internal Server Error");
        return;
    }
    buffer[bytes_read] = '\0';
    
    // 解析请求方法 (只支持GET)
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
    
    // 处理路径遍历攻击防护
    if (strstr(path, "../") != NULL || strstr(path, "..\\") != NULL) {
        send_error_response(client_fd, 403, "Forbidden");
        return;
    }
    
    char full_path[1024];
    int is_api_request = 0;
    
    // 特殊路径处理
    if (strcmp(path, "/") == 0) {
        // 根路径重定向到index.html
        snprintf(full_path, sizeof(full_path), "%s/index.html", document_root);
    } 
    else if (strcmp(path, "/desmos.html") == 0) {
        // Desmos计算器页面
        snprintf(full_path, sizeof(full_path), "%s/desmos.html", document_root);
    }
    else if (strncmp(path, "/js/", 4) == 0) {
        // JavaScript文件请求
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
        
        // 额外安全检查
        if (strstr(path, "..")) {
            send_error_response(client_fd, 403, "Forbidden");
            return;
        }
    }
    else if (strncmp(path, "/css/", 5) == 0) {
        // CSS文件请求
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
    }
    else if (strncmp(path, "/images/", 8) == 0) {
        // 图片文件请求
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
    }
    else {
        // 其他静态文件请求
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
    }
    
    // 检查文件是否存在并可读
    if (access(full_path, R_OK) == -1) {
        // 尝试添加.html扩展名
        if (strchr(path, '.') == NULL) {
            snprintf(full_path, sizeof(full_path), "%s%s.html", document_root, path);
            if (access(full_path, R_OK) == -1) {
                // 最终返回404错误
                char not_found_path[1024];
                snprintf(not_found_path, sizeof(not_found_path), "%s/404.html", document_root);
                
                if (access(not_found_path, R_OK) == 0) {
                    // 有自定义404页面
                    send_file_response(client_fd, not_found_path);
                } else {
                    // 默认404响应
                    send_error_response(client_fd, 404, "Not Found");
                }
                return;
            }
        } else {
            // 文件不存在且已有扩展名
            char not_found_path[1024];
            snprintf(not_found_path, sizeof(not_found_path), "%s/404.html", document_root);
            
            if (access(not_found_path, R_OK) == 0) {
                send_file_response(client_fd, not_found_path);
            } else {
                send_error_response(client_fd, 404, "Not Found");
            }
            return;
        }
    }
    
    // 发送文件响应
    send_file_response(client_fd, full_path);
}