#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <string.h>
#include <signal.h> 
#include <sys/wait.h> // pid

#define PORT 4444
#define MAX_CLIENTS 5
int fd;
void send_train_art(int client_socket) {
    dup2(client_socket, STDOUT_FILENO);
    execlp("sl", "sl", "-l", NULL);
    perror("execlp");
    close(client_socket);
    close(fd);
    exit(EXIT_FAILURE);
}

void handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    int addr_len = sizeof(server_addr);
    pid_t childpid;
    int yes = 1;
    // 設置信號處理程序
    signal(SIGINT, handler);

    // Creating socket file descriptor
    if ((fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    // Bind the socket to localhost:4444
    if (bind(fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    while (1) {
        // Accept incoming connection
        if ((client_socket = accept(fd, (struct sockaddr *)&server_addr, (socklen_t*)&addr_len)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Fork a child process to handle the client
        if ((childpid = fork()) == 0) {
            // In child process
            printf("Train ID: %d\n", getpid());
            send_train_art(client_socket);
        } else if (childpid > 0) {
            // In parent process
            close(client_socket); // Close socket in parent process
        } else {
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}
