#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <errno.h>

// Не более 3 глобальных целочисленных переменных
volatile sig_atomic_t cur_file = -1;   // текущий файл для чтения, -1 = ожидание
volatile sig_atomic_t terminate = 0;   // флаг SIGTERM

void
handler(int sig)
{
    if (sig == SIGTERM) {
        terminate = 1;
    } else if (sig >= SIGRTMIN && sig < SIGRTMIN + 20) {
        int x = sig - SIGRTMIN;
        cur_file = x;
    }
}

int
main(int argc, char **argv)
{
    int nfiles = argc - 1;
    if (nfiles < 0) {
        nfiles = 0;
    }

    // Печатаем свой PID
    printf("%d\n", getpid());
    fflush(stdout);

    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;          // SA_RESTART выключен
    sa.sa_handler = handler;

    sigaction(SIGTERM, &sa, NULL);
    for (int i = 0; i < 20; ++i) {
        sigaction(SIGRTMIN + i, &sa, NULL);
    }

    int fds[20];
    int closed[20];
    int64_t sums[20];

    for (int i = 0; i < 20; ++i) {
        fds[i] = -1;
        closed[i] = 1;
        sums[i] = 0;
    }

    for (int i = 0; i < nfiles && i < 20; ++i) {
        closed[i] = 0;   // ещё не закрыт, но и не открыт
    }

    cur_file = -1;

    while (!terminate) {
        int idx = cur_file;

        // Нет активного файла или индекс некорректен/закрыт — ждём сигнал
        if (idx < 0 || idx >= nfiles || idx >= 20 || closed[idx]) {
            pause();
            continue;
        }

        // Открываем файл при первом обращении
        if (fds[idx] < 0) {
            fds[idx] = open(argv[idx + 1], O_RDONLY);
            if (fds[idx] < 0) {
                // Не удалось открыть — считаем его "закрытым" и ждём дальнейших сигналов
                closed[idx] = 1;
                cur_file = -1;
                continue;
            }
        }

        char buf[16];
        ssize_t r = read(fds[idx], buf, sizeof(buf));

        if (r < 0) {
            if (errno == EINTR) {
                // Прервано сигналом — просто переходим в начало цикла,
                // там посмотрим на terminate/cur_file.
                continue;
            } else {
                // Ошибка чтения — закрываем и считаем файл завершённым
                close(fds[idx]);
                fds[idx] = -1;
                closed[idx] = 1;
                if (cur_file == idx) {
                    cur_file = -1;
                }
                continue;
            }
        }

        if (r == 0) {
            // EOF — закрываем, переходим в режим ожидания
            close(fds[idx]);
            fds[idx] = -1;
            closed[idx] = 1;
            if (cur_file == idx) {
                cur_file = -1;
            }
            continue;
        }

        if (r != 16) {
            // По условию данные приходят блоками по 16 байт.
            // Нестандартная ситуация — просто игнорируем/ждём дальше.
            continue;
        }

        // В buf лежат пробелы + текстовое представление int64 и '\n' на позиции 15
        buf[15] = '\0';
        int64_t val = strtoll(buf, NULL, 10);
        sums[idx] += val;
    }

    // SIGTERM получен — печатаем суммы по всем файлам
    for (int i = 0; i < nfiles && i < 20; ++i) {
        printf("%lld\n", (long long) sums[i]);
    }

    return 0;
}
