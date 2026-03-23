#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define REQUEST_TYPE 1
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






    msqid = msgget(key, 0666 | IPC_CREAT | IPC_EXCL);
    if (msqid == -1) {
        if (errno == EEXIST) {
            fprintf(stderr, "Сервер уже запущен\n");
        } else {
            perror("msgget");
        }
        exit(EXIT_FAILURE);
    }






    printf("Сервеер запущен\n");

    while (1) {
        if (msgrcv(msqid,  &msg,  sizeof(struct mymsg) - sizeof(long),  -2, 0) == -1) {
            perror("msgrcv");
            msgctl(msqid, IPC_RMID, NULL);
            exit(EXIT_FAILURE);
        }

        if (msg.mtype == REQUEST_TYPE) {
            msg.result = msg.a * msg.a * msg.a;

            printf("Сервер: pid=%d, a=%.5f, a^3=%.5f\n",
                   (int)msg.pid, msg.a, msg.result);

            msg.mtype = msg.pid;

            if (msgsnd(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
                perror("msgsnd");
                msgctl(msqid, IPC_RMID, NULL);
                exit(EXIT_FAILURE);
            }
        } else if (msg.mtype == KILL_TYPE) {
            printf("Сервер: получена команда завершения\n");

            if (msgctl(msqid, IPC_RMID, NULL) == -1) {
                perror("msgctl");
                exit(EXIT_FAILURE);
            }

            printf("Сервер завершил работу\n");
            break;
        }
    }

    return 0;
}