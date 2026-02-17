#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <inttypes.h>
#include <sys/types.h>
#include <stdio.h>

int
main(int argc, char **argv)
{
    if (argc != 4) {
        return 0;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        return 0;
    }
    int fd_wr = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd_wr == -1) {
        close(fd);
        return 0;
    }
    int mode;
    if (sscanf(argv[3], "%d", &mode) != 1 || mode == 0) {
        return 0;
    }
    unsigned int sum_int;
    unsigned long long sum, x_long, sdvig = 0;
    unsigned char buf[4];
    int count;
    while ((count = read(fd, buf, sizeof(buf))) > 0) {
        unsigned int x_int = 0;
        for (int i = 0; i < count; i++) {
            x_int |= (unsigned int) buf[i] << (8 * i);
        }
        int bits = count * 8;
        for (int i = 0; i < bits; i++) {
            if (x_int & 1u) {
                x_long = sdvig + 1;
                sum = x_long * (x_long + 1) * (2 * x_long + 1);
                sum /= 6;
                sum %= mode;
                sum_int = (unsigned int) sum;
                if (write(fd_wr, &sum_int, sizeof(sum_int)) == -1) {
                    return 0;
                }
            }
            x_int >>= 1;
            sdvig++;
        }
    }
    close(fd);
    close(fd_wr);
    return 0;
}
