#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define LAST_MESSAGE 255

struct mymsg {
    long mtype;
    char c;
    double d;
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

    msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if (msgrcv(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0, 0) == -1) {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }

        if (msg.mtype == LAST_MESSAGE) {
            printf("Получено последнее сообщение.\n");
            if (msgctl(msqid, IPC_RMID, NULL) == -1) {
                perror("msgctl");
                exit(EXIT_FAILURE);
            }
            break;
        }

        printf("Получено: c = %c, d = %.5f\n", msg.c, msg.d);
    }

    return 0;
}