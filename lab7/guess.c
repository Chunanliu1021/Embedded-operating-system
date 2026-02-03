#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>

typedef struct {
    int guess;
    char result[8];
} data;

data *shared_data;
int lower_bound = 1;
int upper_bound;
pid_t game_pid;
int result_received = 0;
void timer_handler(int signo) {
    // printf("Timer handler triggered\n"); // Debug output
    if (!result_received) {
        int mid = (lower_bound + upper_bound) / 2;
        shared_data->guess = mid;
        printf(" guess = %d\n", shared_data->guess); // Debug output
        kill(game_pid, SIGUSR1);
    }
}

void sigusr1_handler(int signo) {
    // printf("SIGUSR1 handler triggered\n"); // Debug output
    printf("Received SIGUSR1, result = %s\n", shared_data->result); // Debug output
    if (strcmp(shared_data->result, "Too High") == 0) {
        upper_bound = shared_data->guess - 1;
    } else if (strcmp(shared_data->result, "Too Low") == 0) {
        lower_bound = shared_data->guess + 1;
    } else if (strcmp(shared_data->result, "Correct") == 0) {
        printf("Guessed correctly: %d\n", shared_data->guess);
        exit(0);
    }
    // printf("New bounds: [%d, %d]\n", lower_bound, upper_bound); // Debug output
    result_received = 1; // Set result_received to 1
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <key> <upper_bound> <pid>\n", argv[0]);
        exit(1);
    }

    key_t key = atoi(argv[1]);
    upper_bound = atoi(argv[2]);
    game_pid = atoi(argv[3]);

    int shmid = shmget(key, sizeof(data), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    shared_data = (data *)shmat(shmid, NULL, 0);
    if (shared_data == (data *)-1) {
        perror("shmat");
        exit(1);
    }

    signal(SIGALRM, timer_handler);
    signal(SIGUSR1, sigusr1_handler);

    struct itimerval timer;
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);

    while (1) {
        pause(); // Wait for signals
        if (result_received) {
            result_received = 0;
        }
    }

    shmdt(shared_data);

    return 0;
}