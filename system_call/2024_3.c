

enum
{
    HOW_MACH = 100
};

void handler(int sig){
    signal(SIGALRM, handler);
    printf("жду ввода:\n");
    fflush(STDOUT);
}

int
main(void)
{
    signal(SIGALRM, handler);
    pid_t pid;
    if((pid = fork()) == 0){
        scanf("%s");
        kill(getppid(), SIGKILL);
        _exit();
    }

    while(1) {
        usleep(HOW_MACH);
        kill(pid, SIGALRM);
    }
}