#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200112L
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

volatile sig_atomic_t got_signal = 0;

void handler(int sig) {
    printf("[Handler] Received signal %d (%s)\n", sig, strsignal(sig));
    got_signal = 1;
}

int main() {
    printf("[Handler] PID: %d\n", getpid());
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }
    printf("[Handler] Waiting for SIGUSR1...\n");
    while (!got_signal) {
        pause();
    }
    printf("[Handler] Exiting after handling signal.\n");
    return 0;
}
