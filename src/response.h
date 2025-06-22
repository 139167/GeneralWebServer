#ifndef RESPONSE_H
#define RESPONSE_H

void send_error_response(int client_fd, int status_code, const char *status_message);
void send_file_response(int client_fd, const char *file_path);

#endif // RESPONSE_H