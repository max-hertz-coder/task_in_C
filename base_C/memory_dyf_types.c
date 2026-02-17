/*
Data type   ||  Memory(bytes)  ||  Range  ||   Format

________________________________________________

short int               2       -32768 to 32767                         %hd

unsigned short int      2       0 to 65535                              %hu

unsigned int            4       0 to 4 294 967 295                      %u

int                     4       -2 147 483 648 to 2 147 483 647         %d

long int                4       -2 147 483 648 to 2 147 483 647         %ld

unsigned long int       4       0 to 4 294 967 295                      %lu

long long int           8       -(2^63) to (2^63)-1                     %lld

unsigned long long int  8       0 to 2^64-1=18 446 744 073 709 551 615  %llu

signed char             1       -128 to 127                             %c

unsigned char           1       0 to 255                                %c

float                   4

double                  8

long double             12
*/

 
struct person {
    int age;
    char* name;
};
 
int main(void){
 
    struct person tom = {.age = 40, .name ="Tom"};
    // получаем размер структуры person
    printf("sizeof(struct person): %lu\n", sizeof(struct person));
    // получаем адрес переменной tom
    printf("tom address: %p\n", &tom);
    // получаем адрес поля age в переменной tom
    printf("age address: %p\n", &tom.age);
    // получаем адрес поля name в переменной tom
    printf("name address: %p\n", &tom.name);
    return 0;
}

