#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define KILL_TYPE 2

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

    msg.mtype = KILL_TYPE;
    msg.pid = getpid();
    msg.a = 0.0;
    msg.result = 0.0;

    if (msgsnd(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }

    printf("Команда завершения отправлена\n");
    return 0;
}