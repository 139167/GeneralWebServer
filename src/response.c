#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include "response.h"
#include "util.h"

#define BUFFER_SIZE 8192

void send_error_response(int client_fd, int status_code, const char *status_message) {
    char response[1024];
    const char *error_page = 
        "<html><head><title>Error</title></head>"
        "<body><h1>%d %s</h1></body></html>";
    
    snprintf(response, sizeof(response),
             "HTTP/1.1 %d %s\r\n"
             "Content-Type: text/html\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status_code, status_message,
             error_page, status_code, status_message);
    
    write(client_fd, response, strlen(response));
}

void send_file_response(int client_fd, const char *file_path) {
    char buffer[BUFFER_SIZE];
    int fd;
    struct stat file_stat;
    ssize_t bytes_read;
    
    // 打开文件
    if ((fd = open(file_path, O_RDONLY)) < 0) {
        send_error_response(client_fd, 500, "Internal Server Error");
        return;
    }
    
    // 获取文件信息
    if (fstat(fd, &file_stat) < 0) {
        close(fd);
        send_error_response(client_fd, 500, "Internal Server Error");
        return;
    }
    
    // 获取当前时间
    time_t now = time(NULL);
    struct tm tm = *gmtime(&now);
    char date[64];
    strftime(date, sizeof(date), "%a, %d %b %Y %H:%M:%S GMT", &tm);
    
    // 获取内容类型
    const char *content_type = "text/plain";
    const char *ext = strrchr(file_path, '.');
    if (ext != NULL) {
        if (strcmp(ext, ".html") == 0) content_type = "text/html";
        else if (strcmp(ext, ".css") == 0) content_type = "text/css";
        else if (strcmp(ext, ".js") == 0) content_type = "application/javascript";
        else if (strcmp(ext, ".jpg") == 0 || strcmp(ext, ".jpeg") == 0) content_type = "image/jpeg";
        else if (strcmp(ext, ".png") == 0) content_type = "image/png";
        else if (strcmp(ext, ".gif") == 0) content_type = "image/gif";
    }
    
    // 发送响应头
    snprintf(buffer, sizeof(buffer),
             "HTTP/1.1 200 OK\r\n"
             "Server: Simple HTTP Server\r\n"
             "Date: %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %ld\r\n"
             "Connection: close\r\n"
             "\r\n",
             date, content_type, file_stat.st_size);
    
    write(client_fd, buffer, strlen(buffer));
    
    // 发送文件内容
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        write(client_fd, buffer, bytes_read);
    }
    
    close(fd);
}