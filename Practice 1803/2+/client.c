#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define REQUEST_TYPE 1

struct mymsg {
    long mtype;
    pid_t pid;
    double a;
    double result;
};

int main(void) {
    key_t key;
    int msqid;
    struct mymsg msg;

    key = ftok("/tmp", 'Q');
    if (key == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget");
        fprintf(stderr, "Сервер не запущен\n");
        exit(EXIT_FAILURE);
    }

    msg.pid = getpid();


    printf("Введите число:");
    fflush(stdout);

    if (scanf("%lf", &msg.a) != 1) {
        break;
    }

    msg.mtype = REQUEST_TYPE;
    msg.result = 0.0;

    if (msgsnd(msqid,  &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }

    if (msgrcv(msqid, &msg, sizeof(struct mymsg) - sizeof(long), msg.pid, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

        printf("a = %.5f, a^3 = %.5f\n", msg.a, msg.result);

    printf("Клиент завершил работу\n");
    return 0;
}