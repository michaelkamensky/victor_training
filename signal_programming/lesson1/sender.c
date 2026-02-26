#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
        return 1;
    }
    pid_t pid = (pid_t)atoi(argv[1]);
    if (kill(pid, SIGUSR1) == -1) {
        perror("kill");
        return 1;
    }
    printf("[Sender] Sent SIGUSR1 to PID %d\n", pid);
    return 0;
}
