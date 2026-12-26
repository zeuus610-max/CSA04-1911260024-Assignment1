/*
 * Task 7 – modified version that demonstrates the doubled line.
 * Changes from the original:
 *   - second fflush(stdout) removed
 *   - _exit(3) changed to exit(3)
 * When stdout is redirected to a file, "shell: running job 2" appears twice.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(void) {
    pid_t pid;
    int status;

    /* Job 1 – still flushed */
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

    /* Job 2 – NO fflush after the printf, and use exit() instead of _exit() */
    printf("shell: running job 2\n");   /* stays in stdio buffer */

    pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        exit(3);   /* runs stdio cleanup → flushes the inherited buffer */
    }
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        printf("job 2 exit status %d\n", WEXITSTATUS(status));

    /* parent also flushes on exit */
    return 0;
}
