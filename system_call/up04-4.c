#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <inttypes.h>
#include <sys/types.h>
#include <stdio.h>

enum
{
    NODE_SIZE = 12
};

struct Node
{
    int32_t key;
    int32_t left_idx;
    int32_t right_idx;
};

int32_t
big_to_small(unsigned char b[4])
{
    uint32_t u = ((uint32_t) b[0] << 24) | ((uint32_t) b[1] << 16) | ((uint32_t) b[2] << 8) | ((uint32_t) b[3]);
    return (int32_t) u;
}

int
read_node(int fd, int32_t idx, struct Node *out)
{
    if (idx < 0) {
        return -1;
    }
    off_t off = (off_t) idx * NODE_SIZE;
    if (lseek(fd, off, SEEK_SET) == -1) {
        return -1;
    }
    unsigned char buf[NODE_SIZE];
    ssize_t len = 0;
    while (len < NODE_SIZE) {
        ssize_t r = read(fd, buf + len, NODE_SIZE - len);
        if (r <= 0) {
            return -1;
        }
        len += r;
    }

    out->key = big_to_small(buf);
    out->left_idx = big_to_small(buf + 4);
    out->right_idx = big_to_small(buf + 8);
    return 0;
}

void
req_read(int fd, int32_t idx)
{
    if (idx == 0) {
        return;
    }
    struct Node n;
    if (read_node(fd, idx, &n) != 0) {
        return;
    }

    if (n.right_idx) {
        req_read(fd, n.right_idx);
    }
    printf("%" PRId32 "\n", n.key);
    if (n.left_idx) {
        req_read(fd, n.left_idx);
    }
}

int
main(int argc, char **argv)
{
    if (argc != 2) {
        return 0;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        return 0;
    }
    struct Node root;
    if (read_node(fd, 0, &root) != 0) {
        close(fd);
        return 0;
    }

    if (root.right_idx) {
        req_read(fd, root.right_idx);
    }
    printf("%" PRId32 "\n", root.key);
    if (root.left_idx) {
        req_read(fd, root.left_idx);
    }

    close(fd);
    return 0;
}
