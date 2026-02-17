#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

int
main (int argc, char ** argv)
{
    int count;
    off_t adress;
    long long value, min;
    int fd = open(argv[1], O_RDWR);
    count = read(fd, &min, sizeof(min));
    adress = lseek(fd, 0, SEEK_CUR);
    while (count != sizeof(value)){
        count = read(fd, &value, sizeof(value));
        if (value < min) {
            adress = lseek(fd, 0, SEEK_CUR);
            min = value;
        }
    }
    lseek(fd, adress - sizeof(value), SEEK_SET);
    min = (long long)(0ull - (unsigned long long)min);
    write(fd, &min, sizeof(min));
    close(fd);
    return 0;
}