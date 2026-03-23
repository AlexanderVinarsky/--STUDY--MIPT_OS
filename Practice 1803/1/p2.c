#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TO_P1 1
#define TO_P2 2
#define STOP_P1 11
#define STOP_P2 12
#define COUNT 5

struct mymsg {
    long mtype;
    char c;
    double d;
};

int main(void) {
    key_t key;
    int msqid;
    struct mymsg msg;
    int i;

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

    for (i = 1; i <= COUNT; i++) {
        if (msgrcv(msqid, &msg, sizeof(struct mymsg) - sizeof(long), TO_P2, 0) == -1) {
            perror("msgrcv TO_P2");
            exit(EXIT_FAILURE);
        }

        printf("P2 получил  %d: c = %c, d = %.2f\n", i, msg.c, msg.d);

        msg.mtype = TO_P1;
        msg.c = 'B';
        msg.d = i * 10.0;

        if (msgsnd(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
            perror("msgsnd TO_P1");
            exit(EXIT_FAILURE);
        }

        printf("P2 отправил %d: c = %c, d = %.2f\n", i, msg.c, msg.d);
    }

    msg.mtype = STOP_P1;
    msg.c = 'Y';
    msg.d = 0.0;

    if (msgsnd(msqid, &msg, sizeof(struct mymsg) - sizeof(long), 0) == -1) {
        perror("msgsnd STOP_P1");
        exit(EXIT_FAILURE);
    }

    if (msgrcv(msqid, &msg, sizeof(struct mymsg) - sizeof(long), STOP_P2, 0) == -1) {
        perror("msgrcv STOP_P2");
        exit(EXIT_FAILURE);
    }

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }

    printf("P2 завершил работу\n");

    return 0;
}