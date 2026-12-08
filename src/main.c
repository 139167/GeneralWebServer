#include <stdio.h>
#include <stdlib.h>
#include "server.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <document_root>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *document_root = argv[1];
    int port = 8080;

    printf("Starting server on port %d, serving from %s\n", port, document_root);

    if (start_server(port, document_root) != 0)
    {
        fprintf(stderr, "Failed to start server\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}