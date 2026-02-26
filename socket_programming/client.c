/*
 * TCP Client - connects to localhost port 8080, receives "Hello World" message, prints it, then closes.
 * Compilation: gcc -Wall -Wextra -o client client.c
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
#define BUFFER_SIZE 1024

int main() {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    ssize_t recv_len;

    // Create socket
    if ((sock_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }
    printf("Connected to %s:%d. Receiving message...\n", SERVER_ADDR, SERVER_PORT);

    // Receive message
    recv_len = recv(sock_fd, buffer, BUFFER_SIZE - 1, 0);
    if (recv_len == -1) {
        perror("recv");
    } else if (recv_len == 0) {
        printf("Server closed connection without sending data.\n");
    } else {
        buffer[recv_len] = '\0'; // Null-terminate
        printf("Received %zd bytes: %s", recv_len, buffer);
    }

    // Close socket
    close(sock_fd);
    printf("Client shut down.\n");
    return 0;
}
