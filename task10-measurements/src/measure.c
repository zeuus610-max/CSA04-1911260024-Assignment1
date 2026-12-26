/*
 * Task 10 – measurements of process vs thread creation
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <pthread.h>
#include <string.h>

#define N 1000

static void *thread_fn(void *arg) {
    return NULL;
}

static double now_ms(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

int main(void) {
    double t0, t1;
    int i;
    pid_t pid;
    pthread_t tid;

    /* 1000 processes */
    t0 = now_ms();
    for (i = 0; i < N; i++) {
        pid = fork();
        if (pid == 0)
            _exit(0);
        if (pid > 0)
            waitpid(pid, NULL, 0);
    }
    t1 = now_ms();
    printf("1000 processes (fork+wait): %.1f ms\n", t1 - t0);

    /* 1000 threads */
    t0 = now_ms();
    for (i = 0; i < N; i++) {
        if (pthread_create(&tid, NULL, thread_fn, NULL) == 0)
            pthread_join(tid, NULL);
    }
    t1 = now_ms();
    printf("1000 threads (create+join): %.1f ms\n", t1 - t0);

    printf("\n(See Task 6 for buffer-size / strace measurements)\n");
    return 0;
}
