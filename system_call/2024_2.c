
enum
{
    NUM_BLOCKS = 100
};

unsigned int
find(unsigned int count, char *arr)
{
    char byte;
    char add = 0;
    char how_long = 0;
    char is_free;
    if (count % 8 != 0) {
        byte = arr[count / 8];
        char bit = count % 8;
        add = 1;
        byte = byte & ((1 << (8 - bit))-1);
        for (int i = 8 - bit - 1; i >= 0; i--) {
            is_free = (byte >> i) & 0b1;
            if (!is_free) {
                return byte * 8 + bit + how_long;
            }
            how_long++;
        }
    }
    else {
        for (int i = count / 8 + add; i < NUM_BLOCKS; i++) {
            byte = arr[i];
            for (int i = 7; i >= 0; i--) {
                is_free = (byte >> i) & 0b1;
                if (!is_free) {
                    return byte * 8 + how_long;
                }
                how_long++;
            }
        }
    }
    return -1;
}