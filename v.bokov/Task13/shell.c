#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "shell.h"

char *infile, *outfile, *appfile;
struct command cmds[MAXCMDS];
char bkgrnd;

int main(int argc, char *argv[])
{
    int i;
    char line[1024];
    int ncmds;
    char prompt[50];
    pid_t pid;
    int status;

    /* PLACE SIGNAL CODE HERE */

    snprintf(prompt, sizeof(prompt), "[%s] ", argv[0]);

    while (promptline(prompt, line, sizeof(line)) > 0) {

        if ((ncmds = parseline(line)) <= 0)
            continue;

#ifdef DEBUG
        {
            int j;

            for (i = 0; i < ncmds; i++) {
                for (j = 0; cmds[i].cmdargs[j] != NULL; j++) {
                    fprintf(stderr,
                            "cmd[%d].cmdargs[%d] = %s\n",
                            i, j, cmds[i].cmdargs[j]);
                }

                fprintf(stderr, "cmds[%d].cmdflag = %o\n",
                        i, (unsigned int)cmds[i].cmdflag);
            }

            if (infile != NULL)
                fprintf(stderr, "infile = %s\n", infile);

            if (outfile != NULL)
                fprintf(stderr, "outfile = %s\n", outfile);

            if (appfile != NULL)
                fprintf(stderr, "appfile = %s\n", appfile);

            fprintf(stderr, "bkgrnd = %d\n", bkgrnd);
        }
#endif

        for (i = 0; i < ncmds; i++) {

            /* FORK AND EXECUTE */

            if (cmds[i].cmdargs[0] == NULL)
                continue;

            pid = fork();

            if (pid < 0) {
                perror("fork");
                break;
            }

            if (pid == 0) {
                execvp(cmds[i].cmdargs[0],
                       cmds[i].cmdargs);

                perror(cmds[i].cmdargs[0]);
                _exit(127);
            }

            pid_t result;

            do {
                result = waitpid(pid, &status, 0);
            } while (result == -1 && errno == EINTR);

            if (result == -1) {
                perror("waitpid");
                continue;
            }

            if (WIFEXITED(status)) {
                if (WEXITSTATUS(status) != 0) {
                    fprintf(stderr,
                            "Command exited with status %d\n",
                            WEXITSTATUS(status));
                }
            }
            else if (WIFSIGNALED(status)) {
                fprintf(stderr,
                        "Command terminated by signal %d\n",
                        WTERMSIG(status));
            }
        }
    }

    return 0;
}

/* PLACE SIGNAL CODE HERE */