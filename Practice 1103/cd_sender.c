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

    msg.mtype = 1;
    msg.c = 'A';
    msg.d = 6.76767;

    if (msgsnd(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }

    printf("Sent: c = %c, d = %.5f\n", msg.c, msg.d);

    msg.mtype = LAST_MESSAGE;
    if (msgsnd(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
        perror("msgsnd LAST_MESSAGE");
        exit(EXIT_FAILURE);
    }

    return 0;
}