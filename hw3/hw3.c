#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdbool.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>

typedef enum {
    dessert,
    beverage,
    dinner
} ShopType;

typedef struct {
    int index;
    int price;
    const char *name;
} MenuItem;

typedef struct {
    ShopType shop;
    int distance;
    MenuItem items[6];
} Shop;

typedef struct {
    int idx;
    int shop_idx;
    int price;
    const char *name;
} Meal;

typedef struct {
    Meal meal_list[6];  
    int time;
    int deliver;
    int shop_idx;
    int sockfd;
    char buf[256];
    char calback[256];
    int order_list[6];
} ClientHandlerArgs;

int waiting_1 = 0;
int waiting_2 = 0;
int distance[] = {3, 5, 8};
pthread_mutex_t mutex;
__thread int num_thread = 0;

Shop shops[] = {
    {dessert, 3, {
        {0, 60, "cookie"},
        {1, 80, "cake"}
    }},
    {beverage, 5, {
        {2, 40, "tea"},
        {3, 70, "boba"}
    }},
    {dinner, 8, {
        {4, 120, "fried-rice"},
        {5, 50, "Egg-drop-soup"}
    }}
};

void *client_handler(void *arg) {
    ClientHandlerArgs *args = (ClientHandlerArgs *)arg;
    num_thread = args->sockfd;

    while (1) {
        char *action_vec[3] = {NULL};
        int i = 0;

        if (read(args->sockfd, args->buf, sizeof(args->buf)) < 0) {
            perror("Error: read()");
            close(args->sockfd);
            free(args);
            return NULL;
        }
        printf("thd: %d --> %s\n", num_thread, args->buf);

        if (strcmp(args->buf, "") == 0) break;

        char *temp = strtok(args->buf, " ");
        while (temp && i < 3) {
            action_vec[i++] = temp;
            temp = strtok(NULL, " ");
        }

        char *action = action_vec[0];
        char *meal_name = action_vec[1];

        if (strcmp(action, "order") == 0) {
            int number;
            int shop_tmp = -1;
            int meal_index_temp = -1;

            for (size_t i = 0; i < sizeof(args->meal_list) / sizeof(args->meal_list[0]); ++i) {
                if (strcmp(meal_name, args->meal_list[i].name) == 0) {
                    shop_tmp = args->meal_list[i].shop_idx;
                    meal_index_temp = i;
                    break;
                }
            }

            if (args->shop_idx < 0) {
                args->shop_idx = shop_tmp;
            } else if (args->shop_idx != shop_tmp) {
                printf("Not the same shop!!\n");
                int count = 0;
                char temp_key[50];
                args->calback[0] = '\0';

                for (int i = 0; i < 6; i++) {
                    if (args->order_list[i]) {
                        if (count) strcat(args->calback, "|");
                        sprintf(temp_key, "%s %d", args->meal_list[i].name, args->order_list[i]);
                        strcat(args->calback, temp_key);
                        count++;
                    }
                }
                strcat(args->calback, "\n");

                if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                    perror("Error: write()");
                continue;
            }

            sscanf(action_vec[2], "%d", &number);
            args->order_list[meal_index_temp] += number;

            int count = 0;
            char temp_key[50];
            args->calback[0] = '\0';

            for (int i = 0; i < 6; i++) {
                if (args->order_list[i]) {
                    if (count) strcat(args->calback, "|");
                    sprintf(temp_key, "%s %d", args->meal_list[i].name, args->order_list[i]);
                    strcat(args->calback, temp_key);
                    count++;
                }
            }
            strcat(args->calback, "\n");

        } else if (strcmp(action, "confirm\n") == 0 || strcmp(action, "confirm") == 0) {
            printf("thd: %d --> %s\n", num_thread, args->buf);

            int total_price = 0;
            for (int i = 0; i < 6; i++) {
                total_price += args->meal_list[i].price * args->order_list[i];
            }
            if (total_price == 0) {
                sprintf(args->calback, "Please order some meals\n");
            } else {
                pthread_mutex_lock(&mutex);
                int deliver = (waiting_1 > waiting_2) ? 2 : 1;
                int deliver_time = (deliver == 2) ? waiting_2 : waiting_1;
                int shop_distance = distance[args->shop_idx];
                int estimated_time = deliver_time + shop_distance;
                if (estimated_time > 30) {
                    sprintf(args->calback, "Your delivery will take a long time, do you want to wait?\n");
                    printf("thd: %d --> %s\n", num_thread, args->calback);
                    if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                        perror("Error: write()");
                    pthread_mutex_unlock(&mutex);
                    continue;
                }
                if (deliver == 1) {
                    waiting_1 = estimated_time;
                } else {
                    waiting_2 = estimated_time;
                }
                args->time = estimated_time;
                args->deliver = deliver;
                sprintf(args->calback, "Please wait a few minutes...\n");
                printf("thd: %d --> %s\n", num_thread, args->calback);
                if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                    perror("Error: write()");
                pthread_mutex_unlock(&mutex);
                sleep(estimated_time);
                pthread_mutex_lock(&mutex);
                if (deliver == 1) {
                    waiting_1 -= shop_distance;
                } else {
                    waiting_2 -= shop_distance;
                }
                pthread_mutex_unlock(&mutex);
                sprintf(args->calback, "Delivery has arrived and you need to pay %d$\n", total_price);
                printf("thd: %d --> %s\n", num_thread, args->calback);
                if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                    perror("Error: write()");
                break;
            }
        } else if (strcmp(action, "cancel") == 0) {
            break;
        } else if (strcmp(action, "shop_list") == 0) {
            sprintf(args->calback, "Dessert Shop:3km\n- cookie:$60|cake:$80\nBeverage Shop:5km\n- tea:$40|boba:$70\ndinner:8km\n- fried-rice:$120|Egg-drop-soup:$50\n");
        } else if (strcmp(action, "Yes\n") == 0 || strcmp(action, "Yes") == 0) {
            printf("yes\n");

            int total_price = 0;
            for (int i = 0; i < 6; i++) {
                total_price += args->meal_list[i].price * args->order_list[i];
            }
            if (total_price == 0) {
                sprintf(args->calback, "Please order some meals\n");
                printf("thd: %d --> %s\n", num_thread, args->calback);
                if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                    perror("Error: write()");
                continue;
            }

            pthread_mutex_lock(&mutex);
            int deliver = (waiting_1 > waiting_2) ? 2 : 1;
            int deliver_time = (deliver == 2) ? waiting_2 : waiting_1;
            int shop_distance = distance[args->shop_idx];
            int estimated_time = deliver_time + shop_distance;
            if (deliver == 1) {
                waiting_1 = estimated_time;
            } else {
                waiting_2 = estimated_time;
            }
            args->time = estimated_time;
            args->deliver = deliver;
            sprintf(args->calback, "Please wait a few minutes...\n");
            printf("thd: %d --> %s\n", num_thread, args->calback);
            if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                perror("Error: write()");
            pthread_mutex_unlock(&mutex);
            sleep(estimated_time);
            pthread_mutex_lock(&mutex);
            if (deliver == 1) {
                waiting_1 -= shop_distance;
            } else {
                waiting_2 -= shop_distance;
            }
            pthread_mutex_unlock(&mutex);
            sprintf(args->calback, "Delivery has arrived and you need to pay %d$\n", total_price);
            printf("thd: %d --> %s\n", num_thread, args->calback);
            if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
                perror("Error: write()");
            break;
        } else if (strcmp(action, "No\n") == 0 || strcmp(action, "No") == 0) {
            break;
        } else {
            break;
        }

        printf("thd: %d --> %s\n", num_thread, args->calback);
        if (write(args->sockfd, args->calback, sizeof(args->calback)) == -1)
            perror("Error: write()");

        memset(args->buf, 0, sizeof(args->buf));
        memset(args->calback, 0, sizeof(args->calback));
    }
    close(args->sockfd);
    free(args);
    return NULL;
}

void ctrl_handler(int signum) {
    if (signum == SIGINT) {
        pthread_mutex_destroy(&mutex);
        exit(EXIT_SUCCESS);
    }
}

void setup_server(int port, int *server_sock) {
    struct sockaddr_in server;
    *server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (*server_sock == -1) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    int optval = 1;
    setsockopt(*server_sock, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    if (bind(*server_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        close(*server_sock);
        exit(EXIT_FAILURE);
    }
}

void client_connet(int client_socket) {
    pthread_t client_thread;
    ClientHandlerArgs *new_thread = malloc(sizeof(ClientHandlerArgs));
    if (new_thread == NULL) {
        perror("Failed to allocate memory for new client handler");
        close(client_socket);
        return;
    }
    new_thread->sockfd = client_socket;
    new_thread->shop_idx = -1;
    new_thread->time = 0;
    new_thread->deliver = 0;
    memset(new_thread->buf, 0, sizeof(new_thread->buf));
    memset(new_thread->calback, 0, sizeof(new_thread->calback));
    memset(new_thread->order_list, 0, sizeof(new_thread->order_list));

    // Initialize meal_list
    for (int i = 0; i < 6; ++i) {
        new_thread->meal_list[i].idx = shops[i % 3].items[i % 2].index;
        new_thread->meal_list[i].shop_idx = shops[i % 3].shop;
        new_thread->meal_list[i].price = shops[i % 3].items[i % 2].price;
        new_thread->meal_list[i].name = shops[i % 3].items[i % 2].name;
    }

    if (pthread_create(&client_thread, NULL, client_handler, (void *)new_thread) != 0) {
        perror("Could not create thread");
        free(new_thread);
        close(client_socket);
        return;
    }
    pthread_detach(client_thread);
}

void start_server(int server_sock) {
    struct sockaddr_in client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    int client_socket;

    listen(server_sock, 10);
    printf("Server listening on port %d\n", ntohs(((struct sockaddr_in *)&server_sock)->sin_port));

    while ((client_socket = accept(server_sock, (struct sockaddr *)&client, &client_len))) {
        client_connet(client_socket);
    }

    if (client_socket < 0) {
        perror("Accept failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    signal(SIGINT, ctrl_handler);

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int port = atoi(argv[1]);
    int server_sock;

    pthread_mutex_init(&mutex, NULL);

    setup_server(port, &server_sock);
    start_server(server_sock);

    close(server_sock);
    pthread_mutex_destroy(&mutex);
    printf("Server closed\n");

    return 0;
}