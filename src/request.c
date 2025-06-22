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
    
    bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("read failed");
        send_error_response(client_fd, 500, "Internal Server Error");
        return;
    }
    buffer[bytes_read] = '\0';
    
    char *method = strtok(buffer, " ");
    if (method == NULL || strcmp(method, "GET") != 0) {
        send_error_response(client_fd, 501, "Not Implemented");
        return;
    }
    
    char *path = strtok(NULL, " ");
    if (path == NULL) {
        send_error_response(client_fd, 400, "Bad Request");
        return;
    }
    
    char full_path[1024];
    
    if (strcmp(path, "/") == 0) {
        snprintf(full_path, sizeof(full_path), "%s/index.html", document_root);
    } else if (strcmp(path, "/desmos.html") == 0) {
        snprintf(full_path, sizeof(full_path), "%s/desmos.html", document_root);
    } else if (strncmp(path, "/js/", 4) == 0) {
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
    } else {
        snprintf(full_path, sizeof(full_path), "%s%s", document_root, path);
    }
    
    if (access(full_path, R_OK) == -1) {
        if (strchr(path, '.') == NULL) {
            snprintf(full_path, sizeof(full_path), "%s%s.html", document_root, path);
            if (access(full_path, R_OK) == -1) {
                send_error_response(client_fd, 404, "Not Found");
                return;
            }
        } else {
            send_error_response(client_fd, 404, "Not Found");
            return;
        }
    }
    
    send_file_response(client_fd, full_path);
}