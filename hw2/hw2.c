#include <stdio.h>  
#include <stdlib.h>  
#include <string.h>
#include <unistd.h>  
#include <sys/socket.h>
#include <netinet/in.h>

#define Buf_size 256

enum shop { Dessert, Beverage, Diner };

int food_cost(const char* food, int amount) {
    if (strcmp(food, "cookie") == 0) {
        return 60 * amount;
    } else if (strcmp(food, "cake") == 0) {
        return 80 * amount;
    } else if (strcmp(food, "tea") == 0) {
        return 40 * amount;
    } else if (strcmp(food, "boba") == 0) {
        return 70 * amount;
    } else if (strcmp(food, "fried-rice") == 0) {
        return 120 * amount;
    } else if (strcmp(food, "Egg-drop-soup") == 0) {
        return 50 * amount;
    }
    return 0; 
}

int which_shop(char* food) {
    if (strcmp(food, "cookie") == 0 || strcmp(food, "cake") == 0)
        return Dessert;
    else if (strcmp(food, "tea") == 0 || strcmp(food, "boba") == 0)
        return Beverage;
    else if (strcmp(food, "fried-rice") == 0 || strcmp(food, "Egg-drop-soup") == 0)
        return Diner;
    return -1; 
}

char* update_order(char* current_order, const char* food, int amount) {
    char* new_order = malloc(Buf_size);
    char food1[15], food2[15];
    int amount1, amount2;

    int has_two_orders = sscanf(current_order, "%[^|]|%s", food1, food2);

    if (has_two_orders == 2) {
        sscanf(food1, "%*s %d", &amount1);
        sscanf(food2, "%*s %d", &amount2);

        if (strstr(food1, food)) {
            amount1 += amount;
        } else {
            amount2 += amount;
        }

        sprintf(new_order, "%s|%s", food1, food2);
    } else {
        sscanf(current_order, "%s %d", food1, &amount1);

        if (strcmp(food1, food) == 0) {
            amount1 += amount;
            sprintf(new_order, "%s %d", food, amount1);
        } else {
            sprintf(new_order, "%s %d|%s %d", food1, amount1, food, amount);
        }
    }

    return new_order;
}

void send_to_client(int client_socket, char* msg) {
    char sendback_msg[Buf_size];
    memset(sendback_msg, 0, Buf_size);
    strncpy(sendback_msg, msg, Buf_size - 1);   

    if (write(client_socket, sendback_msg, Buf_size) == -1) { 
        perror("Error: write()");
    }
}

void handle_client(int client_socket) {
    char rec_msg[Buf_size], msg[Buf_size];
    char order[6], food[15];
    char ordered[Buf_size];  
    enum shop same_shop; 

    int amount, total_cost = 0;
    int distance[] = {3, 5, 8};
    int shop_flag = 0;

    memset(ordered, 0, Buf_size);  
    
    while (1) {
        memset(rec_msg, 0, Buf_size);
        if ((read(client_socket, rec_msg, Buf_size)) == -1) {
            perror("Error: read()");
        }

        if (strcmp(rec_msg, "shop list") == 0) {
            send_to_client(client_socket, "Dessert Shop:3km\n- cookie:60$|cake:80$\nBeverage Shop:5km\n- tea:40$|boba:70$\nDiner:8km\n- fried-rice:120$|Egg-drop-soup:50$");
        } else if (strcmp(rec_msg, "confirm") == 0) {
            if (strcmp(ordered, "") == 0) {
                send_to_client(client_socket, "Please order some foods");
            } else {
                send_to_client(client_socket, "Please wait a few minutes...");
                sleep(distance[same_shop]);
                sprintf(msg, "Delivery has arrived and you need to pay %d$", total_cost); 
                send_to_client(client_socket, msg);
                break;
            }
        } else if (strcmp(rec_msg, "cancel") == 0) {
            break;
        } else {  // order
            sscanf(rec_msg, "%s %s %d", order, food, &amount);

            if (shop_flag) {  // Not the first order
                enum shop same_shop2 = which_shop(food);
                if (same_shop2 == same_shop) {  // New order shop is the same as the old order shop
                    total_cost += food_cost(food, amount);
                    char* new_ordered = update_order(ordered, food, amount);
                    strncpy(ordered, new_ordered, Buf_size - 1);
                    free(new_ordered);
                }
                send_to_client(client_socket, ordered);   
            } else { 
                shop_flag = 1;
                same_shop = which_shop(food); 
                total_cost += food_cost(food, amount);

                sprintf(ordered, "%s %d", food, amount);
                send_to_client(client_socket, ordered); 
            }
        }
    }
}

int main(int argc, char *argv[]) {   
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    int port = atoi(argv[1]);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", port);

    while ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
        handle_client(client_socket);
        close(client_socket);
    }

    if (client_socket < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    return 0;
}
