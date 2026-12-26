/*
 * Task 8 – attempt to execute a privileged instruction from user mode.
 * On x86 the "cli" instruction clears the interrupt flag.
 * Running it in user space causes a general-protection fault (SIGSEGV).
 */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d – privileged instruction refused in user mode\n", sig);
    exit(0);
}

int main(void) {
    signal(SIGSEGV, handler);
    signal(SIGILL,  handler);

    printf("About to execute cli (clear interrupt flag) in user mode...\n");
    fflush(stdout);

    __asm__ volatile ("cli");

    printf("ERROR: cli succeeded – this should not happen\n");
    return 1;
}
