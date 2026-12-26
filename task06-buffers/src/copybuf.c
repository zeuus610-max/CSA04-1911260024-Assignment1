/*
 * Task 6 – measure number of read() calls and elapsed time
 * for different buffer sizes while copying a file.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/time.h>

#define SRC "source.dat"
#define DST "dest.dat"

static double now_ms(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

static void copy_with_buf(size_t bufsize, long *reads_out, double *ms_out) {
    char *buf = malloc(bufsize);
    if (!buf) { perror("malloc"); exit(1); }

    int in  = open(SRC, O_RDONLY);
    int out = open(DST, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (in < 0 || out < 0) { perror("open"); exit(1); }

    long reads = 0;
    ssize_t n;
    double t0 = now_ms();
    while ((n = read(in, buf, bufsize)) > 0) {
        reads++;
        ssize_t written = 0;
        while (written < n) {
            ssize_t w = write(out, buf + written, n - written);
            if (w < 0) { perror("write"); exit(1); }
            written += w;
        }
    }
    if (n < 0) { perror("read"); exit(1); }
    reads++; /* count the final EOF read that returned 0 */
    double t1 = now_ms();

    close(in);
    close(out);
    free(buf);
    unlink(DST);

    *reads_out = reads;
    *ms_out = t1 - t0;
}

int main(void) {
    /* 10 000-byte source */
    int fd = open(SRC, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) { perror("create source"); return 1; }
    char block[1000];
    memset(block, 'A', sizeof(block));
    for (int i = 0; i < 10; i++) write(fd, block, sizeof(block));
    close(fd);

    size_t sizes[] = {1, 512, 4096, 65536};
    const char *labels[] = {"1", "512", "4096", "65536"};
    long reads;
    double ms;

    for (int i = 0; i < 4; i++) {
        copy_with_buf(sizes[i], &reads, &ms);
        printf("buffer %s bytes: %ld read() calls, %.2f ms\n",
               labels[i], reads, ms);
    }

    unlink(SRC);
    return 0;
}
