/*
 * TCP Server - listens on localhost port 8080, sends "Hello World" to a client, then closes.
 * Compilation: gcc -Wall -Wextra -o server server.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define BACKLOG 5
#define MESSAGE "Hello World\n"

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    ssize_t sent_len;

    // Create socket
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    // Bind socket
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server listening on %s:%d...\n", SERVER_ADDR, SERVER_PORT);

    // Accept a client connection
    if ((conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len)) == -1) {
        perror("accept");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }
    printf("Client connected. Sending message...\n");

    // Send message to client
    sent_len = send(conn_fd, MESSAGE, strlen(MESSAGE), 0);
    if (sent_len == -1) {
        perror("send");
    } else {
        printf("Sent %zd bytes: %s", sent_len, MESSAGE);
    }

    // Close connections
    close(conn_fd);
    close(listen_fd);
    printf("Server shut down.\n");
    return 0;
}
