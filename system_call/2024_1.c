
typedef struct{
    unsigned int size;
    unsigned int base;    
} segment;

unsigned int
vr_to_fiz(unsigned int vitrual, segment *arr)
{
    int count = (vitrual >> 28) && 0b1111;
    unsigned int offset = vitrual && 0b0000111111111111111111111111111;
    ;
    if (arr[count].size <= offset) {
        _exit(13);
    }
    return offset + arr[count].base;
}

