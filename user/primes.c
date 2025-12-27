#include "kernel/types.h"
#include "user/user.h"

/*
This version works only if NOFILE is changed from 16 to 64. Maybe there is a more efficient version somewhere.
*/

#define TARGET 280 

void write_int(int __fd, int x) {
    char buf[12];
    // int n = 0;
    unsigned int num;

    if (x == 0) {
        write(__fd, "0\n", 2);
        return;
    } 

    if (x < 0) {
        write(__fd, "-", 1);
        num = (unsigned int)-(x+1) + 1;
    } else {
        num = x;
    }

    char temp[12];
    int i = 0;
    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }

    int j = 0;
    while (i > 0) {
        buf[j++] = temp[--i]; 
    }
    buf[j++] = '\n';

    write(__fd, buf, j);
}

void print_ans(int p) {
    write(1, "prime ", 6);
    write_int(1, p);
}

void sieve(int __fd) {
    int p;
    int status = read(__fd, &p, sizeof(int));

    if (status == 0) {
        close(__fd);
    } else if (status > 0) {
        print_ans(p);
        int pipefd[2];
        if (pipe(pipefd) == -1) {
            fprintf(2, "level %d, pipe() fail", __fd);
            exit(1);
        }
        int pid = fork();
        if (pid < 0) {
            fprintf(2, "level %d, fork() fail", __fd);
            exit(1);
        }
        if (pid == 0) {
            close(pipefd[1]);
            sieve(pipefd[0]);
            exit(0);
        } else {
            close(pipefd[0]);
            int n;
            while (read(__fd, &n, sizeof(int)) != 0) {
                if (n % p != 0) {
                    write(pipefd[1], &n, sizeof(int));
                }
            }
            close(pipefd[1]);
            wait(0);
            close(__fd);
            exit(0);
        }
    }
}

int main() {
    int pipefd[2]; pipe(pipefd);
    int pid = fork();

    if (pid == 0) {
        close(pipefd[1]);
        sieve(pipefd[0]);
        exit(0);
    } else {
        close(pipefd[0]);
        for (int i = 2;i <= TARGET;) {
            write(pipefd[1], &i, sizeof(int));
            if (i == 2) {
                i++;
            } else {
                i += 2;
            }
        }
        close(pipefd[1]);
        wait(0);
        exit(0);
    }
}