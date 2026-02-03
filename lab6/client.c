#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 2048

int main(int argc, char *argv[]) {
    if (argc != 6) {
        fprintf(stderr, "Usage: %s <server_ip> <port> <operation> <amount> <times>\n", argv[0]);
        exit(1);
    }

    char *server_ip = argv[1];
    int port = atoi(argv[2]);
    char *operation = argv[3];
    int amount = atoi(argv[4]);
    int times = atoi(argv[5]);

    int socket_desc;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        perror("Could not create socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    server_addr.sin_port = htons(port);

    if (connect(socket_desc, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        return 1;
    }

    for (int i = 0; i < times; ++i) {
        snprintf(buffer, BUFFER_SIZE, "%s %d", operation, amount);

        if (send(socket_desc, buffer, strlen(buffer), 0) < 0) {
            perror("Send failed");
            return 1;
        }

        int new_balance;
        if (recv(socket_desc, &new_balance, sizeof(new_balance), 0) < 0) {
            perror("Receive failed");
            return 1;
        }

        // printf("New balance after %s: %d\n", operation, new_balance);
    }

    close(socket_desc);

    return 0;
}
