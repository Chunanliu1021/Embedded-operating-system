#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

typedef struct {
    int guess;
    char result[8];
} data;

data *shared_data;
int shmid;
int target_number;

// Updated signal handler to match the expected signature
void sigusr1_handler(int signo, siginfo_t *info, void *context) {
    int guess = shared_data->guess;
    if (guess > target_number) {
        strcpy(shared_data->result, "Too High");
    } else if (guess < target_number) {
        strcpy(shared_data->result, "Too Low");
    } else {
        strcpy(shared_data->result, "Correct");
    }
    printf("Received SIGUSR1, guess = %d, %s\n", guess, shared_data->result); // Debug output
    kill(info->si_pid, signo);
}

// Ctrl+C handler function
void ctrlc_handler(int signo) {
    printf("Received SIGINT, cleaning up shared memory...\n");
    
    // Detach from the shared memory
    if (shmdt(shared_data) == -1) {
        perror("shmdt");
    }

    // Remove the shared memory segment
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
    }

    exit(0);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <key> <guess>\n", argv[0]);
        exit(1);
    }

    // Print PID for the guess program
    printf("Game PID: %d\n", getpid());

    struct sigaction SIGUSR1_sa, CtrlC_sa;

    key_t key = atoi(argv[1]);
    target_number = atoi(argv[2]);

    shmid = shmget(key, sizeof(data), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    shared_data = (data *)shmat(shmid, NULL, 0);
    if (shared_data == (data *)-1) {
        perror("shmat");
        exit(1);
    }

    // Register handler to SIGUSR1
    memset(&SIGUSR1_sa, 0, sizeof(SIGUSR1_sa));
    SIGUSR1_sa.sa_flags = SA_SIGINFO;
    SIGUSR1_sa.sa_sigaction = sigusr1_handler;
    sigaction(SIGUSR1, &SIGUSR1_sa, NULL);

    // Register handler for SIGINT (Ctrl+C)
    memset(&CtrlC_sa, 0, sizeof(CtrlC_sa));
    CtrlC_sa.sa_handler = ctrlc_handler;
    sigaction(SIGINT, &CtrlC_sa, NULL);

    // Loop to wait for signals
    while (1) {
        pause(); // Wait for signals
    }

    return 0;
}
