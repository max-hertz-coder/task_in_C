#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdint.h>
#include <stdlib.h>

int
main(int argc, char **argv)
{
    if (argc < 2) {
        return 0;
    }

    int fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        return 0;
    }

    off_t sz = lseek(fd, 0, SEEK_END);
    if (sz <= 0 || lseek(fd, 0, SEEK_SET) < 0) {
        close(fd);
        return 0;
    }

    size_t nbytes = (size_t)sz;
    unsigned char *buf = calloc(nbytes, 1);
    if (!buf) {
        close(fd);
        return 0;
    }

    size_t off = 0;
    while (off < nbytes) {
        ssize_t r = read(fd, buf + off, nbytes - off);
        if (r <= 0) {
            free(buf);
            close(fd);
            return 0;
        }
        off += (size_t)r;
    }

    size_t nbits = nbytes * 8;
    size_t n = 0;
    while ((n + 1) * (size_t)(n + 1) <= nbits) {
        ++n;
    }
    if (n * n != nbits) {
        free(buf);
        close(fd);
        return 0;
    }

    for (size_t i = 0; i < n; ++i) {
        size_t pos = i * n + i;
        size_t by = pos / 8;
        size_t bt = pos % 8;
        buf[by] |= (unsigned char)(1u << bt);
    }

    if (lseek(fd, 0, SEEK_SET) >= 0) {
        size_t wr = 0;
        while (wr < nbytes) {
            ssize_t w = write(fd, buf + wr, nbytes - wr);
            if (w <= 0) {
                break;
            }
            wr += (size_t)w;
        }
    }

    free(buf);
    close(fd);
    return 0;
}
