/*
 * Task 7 – minimal shell demonstrating fork + exec + wait
 * Expected output:
 *   shell: running job 1
 *   42
 *   job 1 exit status 0
 *   shell: running job 2
 *   job 2 exit status 3
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(void) {
    pid_t pid;
    int status;

    /* Job 1 */
    fflush(stdout);
    printf("shell: running job 1\n");
    fflush(stdout);

    pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        execlp("echo", "echo", "42", (char *)NULL);
        perror("execlp");
        _exit(127);
    }
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        printf("job 1 exit status %d\n", WEXITSTATUS(status));
    else
        printf("job 1 did not exit normally\n");

    /* Job 2 */
    fflush(stdout);
    printf("shell: running job 2\n");
    fflush(stdout);

    pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        _exit(3);
    }
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        printf("job 2 exit status %d\n", WEXITSTATUS(status));
    else
        printf("job 2 did not exit normally\n");

    return 0;
}
