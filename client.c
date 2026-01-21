#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Usage: %s <ip> <port>\n", argv[0]);
        return 1;
    }

    char *ip = argv[1];
    int port = atoi(argv[2]);

    struct sockaddr_in *server_addr = malloc(sizeof(struct sockaddr_in));
    if (server_addr == NULL) {
        printf("Malloc failed\n");
        return 1;
    }

    memset(server_addr, 0, sizeof(struct sockaddr_in));

    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(port);

    if (inet_pton(AF_INET, ip, &server_addr->sin_addr) <= 0) {
        perror("inet_pton");
        free(server_addr);
        return 1;
    }

    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("socket");
        free(server_addr);
        return 1;
    }

    if (connect(client_fd, (struct sockaddr *)server_addr,
                sizeof(struct sockaddr_in)) < 0) {
        perror("connect");
        close(client_fd);
        free(server_addr);
        return 1;
    }

    printf("Connected. Reading messages...\n");

    // LOOp
    char buffer[1024];
    int bytes;

    while ((bytes = read(client_fd, buffer, sizeof(buffer)-1)) > 0) {
        buffer[bytes] = '\0';
        printf("%s", buffer);
    }

    printf("Server closed connection.\n");

    close(client_fd);
    free(server_addr);
    return 0;
}












