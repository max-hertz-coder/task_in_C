#include <stdio.h>

void
normalize_path(char *buf)
{
    buf[0] = '/';
    if (buf[0] == '/' && buf[1] == '\0') {
        return;
    }
    int old = 1;
    int new_ = 1;
    while (buf[old] != '\0') {
        if (buf[old] == '.' && (old == 0 || buf[old - 1] == '/') && (buf[old + 1] == '/' || buf[old + 1] == '\0')) {
            old += 1;
            if (buf[old] == '/') {
                old++;
            }
        } else if (buf[old] == '.' && (old == 0 || buf[old - 1] == '/') && buf[old + 1] == '.') {
            if (buf[old + 2] == '/' || buf[old + 2] == '\0') {
                if (new_ > 1) {
                    new_--;
                    while (new_ > 0 && buf[new_ - 1] != '/') {
                        new_--;
                    }
                }
                old += 2;
                if (buf[old] == '/') {
                    old++;
                }
            }
        } else {
            buf[new_] = buf[old];
            new_++;
            old++;
        }
    }
    if (new_ > 1 && buf[new_ - 1] == '/') {
        new_--;
    }
    buf[0] = '/';
    if (new_ == 0) {
        new_ = 1;
    }
    buf[new_] = '\0';
    return;
}