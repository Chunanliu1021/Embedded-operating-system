#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
// Define constants for menu prices and distances
#define COOKIE_PRICE 60
#define CAKE_PRICE 80
#define TEA_PRICE 40
#define BOBA_PRICE 70
#define FRIED_RICE_PRICE 120
#define EGG_DROP_SOUP_PRICE 50

#define DESSERT_SHOP_DISTANCE 3
#define BEVERAGE_SHOP_DISTANCE 5
#define DINER_DISTANCE 8
// GPIO bit masks
#define GPIO_MASK_LED 0xFF   // 8-bit mask for 8 LEDs
#define GPIO_MASK_SEG 0x80   // 1-bit mask for 7-segment LED
// Function prototypes
void displayShopList();
void orderMenu(char *shopName, int *totalPrice, int *confirmOrder);
void clearInputBuffer();
void outputDistanceAndPrice(int distance, int price);

int main() {
    char shopName[20];
    int totalPrice = 0;
    int confirmOrder = 0;

    while (1) {
        printf("\n");
        printf("-------------\n");
        printf("1. Shop List\n");
        printf("2. Order\n");
        printf("3. Exit\n");
        printf("-------------\n");
        printf("\nPlease chose from 1~3: ");
        
        int choice;
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                displayShopList();
                break;
            case 2:
                printf("-------------");
                printf("\n1. Dessert shop\n2. Beverage shop\n3. Diner\n-------------\nPlease choose from 1~3: ");
                fgets(shopName, sizeof(shopName), stdin);
                shopName[strcspn(shopName, "\n")] = '\0'; // Remove newline character
                orderMenu(shopName, &totalPrice, &confirmOrder);

                break;
            case 3:
                printf("Thank you!\n");
                return 0;
            default:
                printf("retry!\n");
        }
    }

    
    return 0;
}

void displayShopList() {
    printf("\n");
    printf("-----------------------\n");
    printf("1. Dessert shop (3km)\n");
    printf("2. Beverage shop (5km)\n");
    printf("3. Diner (8km)\n");
    printf("-----------------------\n");
}

void orderMenu(char *shopName, int *totalPrice, int *confirmOrder) {
    if (strcmp(shopName, "1") == 0) {
        printf("\nDessert shop :\n");
        printf("1. cookie - $%d\n", COOKIE_PRICE);
        printf("2. cake - $%d\n", CAKE_PRICE);
        printf("3. confirm\n");
        printf("4. cancel\n");
    } else if (strcmp(shopName, "2") == 0) {
        printf("\nBeverage shop :\n");
        printf("1. tea - $%d\n", TEA_PRICE);
        printf("2. boba - $%d\n", BOBA_PRICE);
        printf("3. confirm\n");
        printf("4. cancel\n");
    } else if (strcmp(shopName, "3") == 0) {
        printf("\nDiner :\n");
        printf("1. fried rice - $%d\n", FRIED_RICE_PRICE);
        printf("2. egg-drop soup - $%d\n", EGG_DROP_SOUP_PRICE);
        printf("3. confirm\n");
        printf("4. cancel\n");
    } else {
        printf("Not found, please retry.\n");
        return;
    }

    int choice;
    int quantity;
    int price = 0;
    int orderPrice = 0;

    while (1) {
        printf("please choose from 1~4: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 3) {
            if (orderPrice > 0) {
                printf("\nPlease wait for a few minutes...");
                printf("\nThe total price is $%d.\n", orderPrice);
                
                *totalPrice += orderPrice; // Add the current order price to total price
                *confirmOrder = 1; // Set confirm flag
                int dist = 0;
                if (strcmp(shopName, "1") == 0) {
                    dist = DESSERT_SHOP_DISTANCE;
                } else if (strcmp(shopName, "2") == 0) {
                    dist = BEVERAGE_SHOP_DISTANCE;
                } else if (strcmp(shopName, "3") == 0) {
                    dist = DINER_DISTANCE;
                }
                outputDistanceAndPrice(dist, *totalPrice);
                printf("\nPlease pick up your meal!\n");
            } else {
                printf("\nGo back to menu\n");
            }

            printf("\nPress any key to go back to the main menu...\n");
            getchar(); 
            *totalPrice = 0; // Reset totalPrice
            *confirmOrder = 0;
            break;
        } else if (choice == 4){
            printf("\nCancel!\n");
            printf("Press any key to go back to the main menu...");
            getchar();
            *totalPrice = 0; // Reset totalPrice
            *confirmOrder = 0;
            break;
        }

        printf("How many? ");
        scanf("%d", &quantity);
        clearInputBuffer();

        switch (choice) {
            case 1:
                if (strcmp(shopName, "1") == 0) {
                    price = COOKIE_PRICE;
                } else if (strcmp(shopName, "2") == 0) {
                    price = TEA_PRICE;
                } else if (strcmp(shopName, "3") == 0) {
                    price = FRIED_RICE_PRICE;
                }
                break;
            case 2:
                if (strcmp(shopName, "1") == 0) {
                    price = CAKE_PRICE;
                } else if (strcmp(shopName, "2") == 0) {
                    price = BOBA_PRICE;
                } else if (strcmp(shopName, "3") == 0) {
                    price = EGG_DROP_SOUP_PRICE;
                }
                break;
            default:
                printf("Please enter valid number! \n");
                continue; 
        }

        orderPrice += price * quantity; // Add the current item price to order total
        printf("The current price is $%d.\n\n", orderPrice);
    }

}

void clearInputBuffer() {
    while (getchar() != '\n');
}

void outputDistanceAndPrice(int distance, int price) {
    uint16_t led_display[2]; // Array to store distance and price

    // Populate the array with distance and price
    led_display[0] = (uint16_t) distance;
    led_display[1] = (uint16_t) price;

    // Open /dev/etx_device for writing
    int fd = open("/dev/etx_device", O_WRONLY);
    if (fd < 0) {
        perror("Failed to open device");
        return;
    }

    // Write LED display value to driver
    ssize_t ret = write(fd, led_display, sizeof(led_display));
    if (ret < 0) {
        perror("Error writing to device");
    }

    close(fd);
}
