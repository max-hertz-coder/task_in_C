#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

enum
{
    THIRD_BIT = 8,
};

int
main(int argc, char **argv)
{
    if (argc < 2) {
        return 0;
    }
    struct stat stbuf;
    int fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        return 0;
    }
    int X, byte, bit;
    char need;
    if (fstat(fd, &stbuf) < 0) {
        close(fd);
        return 1;
    }
    while (scanf("%d", &X) != EOF) {
        if (X > 0) {
            byte = (X - 1) / THIRD_BIT;
            bit = (X - 1) % THIRD_BIT;
            if (stbuf.st_size > byte) {
                if (pread(fd, &need, sizeof(need), byte) != sizeof(need)) {
                    close(fd);
                    return 0;
                }
                need |= (unsigned char) 1u << bit;
                if (pwrite(fd, &need, sizeof(need), byte) != sizeof(need)) {
                    close(fd);
                    return 0;
                }
            }
        } else if (X < 0) {
            X = -X;
            byte = (X - 1) / THIRD_BIT;
            bit = (X - 1) % THIRD_BIT;
            if (stbuf.st_size > byte) {
                if (pread(fd, &need, sizeof(need), byte) != sizeof(need)) {
                    close(fd);
                    return 0;
                }
                need &= (unsigned char) ~(1u << bit);
                if (pwrite(fd, &need, sizeof(need), byte) != sizeof(need)) {
                    close(fd);
                    return 0;
                }
            }
        }
    }
    close(fd);
    return 0;
}
