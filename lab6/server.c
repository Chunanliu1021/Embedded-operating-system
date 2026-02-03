// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/sem.h>
#include <errno.h>
#include <signal.h>

#define PORT 8888
#define BUFFER_SIZE 2048

int account_balance = 0;
int sem_id;

void P(int sem_id) {
    struct sembuf p = {0, -1, SEM_UNDO};
    semop(sem_id, &p, 1);
}

void V(int sem_id) {
    struct sembuf v = {0, 1, SEM_UNDO};
    semop(sem_id, &v, 1);
}

void signal_handler(int signum)
{
    if (semctl(sem_id, 0, IPC_RMID, 0) < 0) {
        // fprintf(stderr, "unable to remove semaphore %d \n", sem_id);
        exit(1);
    }
    printf("Semaphore %d has been remove \n", sem_id);
}

void *handle_client(void *client_socket) {
    int socket = *(int *)client_socket;
    free(client_socket);
    char buffer[BUFFER_SIZE];
    int amount;

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int read_size = recv(socket, buffer, BUFFER_SIZE, 0);
        if (read_size <= 0) {
            close(socket);
            return NULL;
        }

        char operation;
        sscanf(buffer, "%c %d", &operation, &amount);

        P(sem_id);

        if (operation == 'd') {
            account_balance += amount;
            printf("After deposit: %d\n", account_balance);
        } else if (operation == 'w') {
            if (account_balance >= amount) {
                account_balance -= amount;
                printf("After withdraw: %d\n", account_balance);
            } else {
                printf("Insufficient funds for withdrawal.\n");
            }
        }

        V(sem_id);

        send(socket, &account_balance, sizeof(account_balance), 0);
    }
    return NULL;
}

int main() {
    int server_socket, client_socket, *new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(struct sockaddr_in);
    signal(SIGINT, signal_handler);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        return 1;
    }

    listen(server_socket, 4);

    sem_id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    semctl(sem_id, 0, SETVAL, 1);

    printf("Waiting for incoming connections...\n");

    while ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size))) {
        pthread_t client_thread;
        new_sock = malloc(sizeof(int));
        *new_sock = client_socket;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)new_sock) < 0) {
            perror("Could not create thread");
            return 1;
        }
        pthread_detach(client_thread);
        printf("Connection accepted\n");
    }

    if (client_socket < 0) {
        perror("Accept failed");
        return 1;
    }
    
    semctl(sem_id, 0, IPC_RMID, 0);
    signal(SIGINT, signal_handler);

    return 0;
}
