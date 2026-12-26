/*
 * Task 5 – demonstration of open/read/write/close
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

int main(void) {
    const char *fname = "demo.txt";
    const char *msg   = "Hello from sysdemo – patient record test\n";
    char buf[128];
    int fd;
    ssize_t n;

    fd = open(fname, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) { perror("open write"); return 1; }

    n = write(fd, msg, strlen(msg));
    if (n < 0) { perror("write"); close(fd); return 1; }
    printf("wrote %zd bytes\n", n);
    close(fd);

    fd = open(fname, O_RDONLY);
    if (fd < 0) { perror("open read"); return 1; }

    n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) { perror("read"); close(fd); return 1; }
    buf[n] = '\0';
    printf("read %zd bytes: %s", n, buf);
    close(fd);

    FILE *fp = fopen(fname, "r");
    if (fp) {
        if (fgets(buf, sizeof(buf), fp))
            printf("fgets: %s", buf);
        fclose(fp);
    }

    unlink(fname);
    return 0;
}
