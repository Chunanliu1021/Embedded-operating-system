#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define DEVICE_FILE "/dev/my_dev"

int main(int argc, char *argv[]) {
    int fd;
    char *letters;
    int num_letters, i;

    if (argc != 2) {
        printf("Usage: %s <letters>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the device file
    fd = open(DEVICE_FILE, O_RDWR);
    if (fd < 0) {
        perror("Failed to open the device file");
        return EXIT_FAILURE;
    }

    // Get the letters from command line argument
    letters = argv[1];
    num_letters = strlen(letters);

    for (i = 0; i < num_letters; ++i) {
        // Write each letter to the driver
        if (i >= 16) {
            // Avoid writing beyond buf's size
            fprintf(stderr, "Reached the end of buffer, stopping.\n");
            break;
        }
        if (write(fd, &letters[i], sizeof(char)) < 0) {
            perror("Failed to write to the device");
            close(fd);
            return EXIT_FAILURE;
        }

        // Print the written letter
        printf("Wrote letter: %c\n", letters[i]);

        // Sleep for one second
        sleep(1);
    }

    close(fd);
    return EXIT_SUCCESS;
}
