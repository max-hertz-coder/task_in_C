#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

int
main(int argc, char **argv)
{
    if (argc != 2) {
        return 0;
    }
    ssize_t count;
    off_t adress;
    long long value, min;
    int fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        return 0;
    }
    count = read(fd, &min, sizeof(min));
    if (count != (ssize_t) sizeof(min)) {
        close(fd);
        return 0;
    }
    adress = lseek(fd, 0, SEEK_CUR);
    if (adress == -1) {
        close(fd);
        return 0;
    }
    while ((count = read(fd, &value, sizeof(value))) == (ssize_t) sizeof(value)) {
        if (value < min) {
            adress = lseek(fd, 0, SEEK_CUR);
            if (adress == -1) {
                close(fd);
                return 0;
            }
            min = value;
        }
    }
    if (lseek(fd, adress - (off_t) sizeof(value), SEEK_SET) == -1) {
        close(fd);
        return 0;
    }
    min = (long long) (0ull - (unsigned long long) min);
    if (write(fd, &min, sizeof(min)) != sizeof(min)) {
        close(fd);
        return 0;
    }
    close(fd);
    return 0;
}
