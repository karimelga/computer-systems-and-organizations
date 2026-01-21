#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h> //might need
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <poll.h>

#define BUF_SIZE 4096
#define POLL_TIMEOUT 60000 
#define MAX_ARGC 3 
#define MIN_PORT 1024 // For ephemeral range check

// helper: transfers data between two file descriptors (sockets/stdin/stdout)
int transfer_data(int read_fd, int write_fd) {
    char buffer[BUF_SIZE];
    ssize_t bytes_read;
    
    // read from source
    bytes_read = read(read_fd, buffer, BUF_SIZE);

    if (bytes_read <= 0) {
        // 0 means connection closed/EOF; < 0 is an error
        if (bytes_read == 0) {
            fprintf(stderr, "\nRemote connection closed or EOF on input.\n");
        } else if (errno != EINTR) {
            perror("read failed");
        }
        return -1;
    }

    // write to destination
    if (write(write_fd, buffer, bytes_read) != bytes_read) {
        perror("write failed");
        return -1;
    }
    return 0;
}

// core loop: Uses poll() for concurrent socket and STDIN I/O
void run_chat_loop(int connected_fd) {
    struct pollfd fds[2];
    
    fds[0].fd = connected_fd;
    fds[0].events = POLLIN;

    fds[1].fd = STDIN_FILENO;
    fds[1].events = POLLIN;
    
    printf("--- Chat established. Start typing. ---\n");
    
    while (1) {
        switch (poll(fds, 2, POLL_TIMEOUT)) {
            case -1:
                perror("poll failed");
                return;
            case 0:
                fprintf(stderr, "poll timed out after 1 minute. Still waiting...\n");
                continue;
        }

        // Check socket (receiving)
        if (fds[0].revents & POLLIN) {
            if (transfer_data(connected_fd, STDOUT_FILENO) == -1) {
                return; // Terminate on error/close
            }
        }
        
        // check STDIN (sending)
        if (fds[1].revents & POLLIN) {
            if (transfer_data(STDIN_FILENO, connected_fd) == -1) {
                return; // Terminate on error/close
            }
        }
    }
}

// setup and dispatch: Handles both server and client initialization
int main(int argc, char *argv[]) {
    int sockfd, connected_fd;
    struct addrinfo hints, *res, *p;
    char *host = NULL;
    char *port = NULL;
    
    // handle args and determine mode
    if (argc < 1 || argc > MAX_ARGC) {
        fprintf(stderr, "Usage:\n  Server: %s [port]\n  Client: %s <IP> <port>\n", argv[0], argv[0]);
        return 1;
    }
    
    int is_server = (argc < 3);
    
    if (is_server) {
        host = NULL; // AI_PASSIVE for server
        port = (argc == 2) ? argv[1] : "0"; // Port '0' for ephemeral
    } else {
        host = argv[1];
        port = argv[2];
    }
    
    //resolve address information (for both modes)
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM;
    if (is_server) hints.ai_flags = AI_PASSIVE; // Set for server bind
    
    if (getaddrinfo(host, port, &hints, &res) != 0) {
        fprintf(stderr, "getaddrinfo failed.\n");
        return 1;
    }

    //loop and Connect/Bind
    for (p = res; p != NULL; p = p->ai_next) {
        if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1) {
            continue; // Try next address
        }

        if (is_server) {
            if (bind(sockfd, p->ai_addr, p->ai_addrlen) == 0) {
                break; // Bound successfully
            }
        } else {
            if (connect(sockfd, p->ai_addr, p->ai_addrlen) == 0) {
                break; // Connected successfully
            }
        }
        close(sockfd); // Close on failure before trying next
    }
    
    freeaddrinfo(res);
    
    if (p == NULL) {
        fprintf(stderr, "%s: Failed to %s.\n", is_server ? "Server" : "Client", is_server ? "bind" : "connect");
        return 1;
    }

    //Mode-Specific Operations
    if (is_server) {
        // SERVER START
        if (listen(sockfd, 1) == -1) { 
            perror("listen"); 
            close(sockfd); return 1; 
        }
        
        // Display port
        struct sockaddr_in sa;
        socklen_t len = sizeof(sa);
        getsockname(sockfd, (struct sockaddr *)&sa, &len);
        printf("Listening on port %d\n", ntohs(sa.sin_port));

        // Accept connection
        struct sockaddr_storage client_addr;
        socklen_t sin_size = sizeof client_addr;
        if ((connected_fd = accept(sockfd, (struct sockaddr *)&client_addr, &sin_size)) == -1) {
            perror("accept"); 
            close(sockfd); return 1;
        }
        
        // Close the listener socket and start chat with the accepted socket
        close(sockfd);
        run_chat_loop(connected_fd);
        close(connected_fd);

    } else {
        // CLIENT START
        printf("Connected to %s:%s\n", host, port);
        run_chat_loop(sockfd);
        close(sockfd);
    }

    return 0;
}
