#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

pid_t pid_comm_actuelle = -1;

void handler(int sig) {
    if (pid_comm_actuelle > 0) {
        kill(pid_comm_actuelle, SIGINT);

        waitpid(pid_comm_actuelle, NULL, WNOHANG);

        pid_comm_actuelle = -1;
        write(1, "\n", 1);
    }
}

int main() {
    struct sigaction nvt;
    memset(&nvt, 0, sizeof(nvt));
    nvt.sa_handler = handler;
    sigaction(SIGINT, &nvt, NULL);

    char *input = malloc(1000);

    while (1) {

        printf("$> ");
        fflush(stdout);

        if (!fgets(input, 1000, stdin)) continue;

        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0)
            exit(0);

        if (strcmp(input, "myps") == 0) {

            pid_comm_actuelle = fork();

            if (pid_comm_actuelle == 0) {
                execlp("dc", "dc", NULL);
                perror("execlp");
                exit(1);
            } else {
                waitpid(pid_comm_actuelle, NULL, 0);
                pid_comm_actuelle = -1;
            }
        }
    }
}
