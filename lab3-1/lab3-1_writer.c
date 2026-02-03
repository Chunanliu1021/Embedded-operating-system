#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        return -1;
    }

    char *studentID = argv[1];
    int fd = open("/dev/etx_device", O_WRONLY);
    if (fd < 0) {
        return -1;
    }

    while (*studentID) {
        if (*studentID >= '0' && *studentID <= '9') {
            char num[2] = {*studentID, '\n'};
            write(fd, num, sizeof(num)); 
            sleep(1); 
        }
        studentID++;
    }
		write(fd, "0\n", 2);
		
    close(fd);
    return 0;
}
