#include "kernel/types.h"
#include "user/user.h"

void write_int(int fd, int x) {
    char buf[16];
    int n = 0;

    if (x == 0) {
        buf[n++] = '0';
    } else {
        while (x > 0) {
            buf[n++] = '0' + (x % 10);
            x = x/10;
        }
    }

    //reverse
    for (int i = 0;i < n/2; i++) {
        char t = buf[i];
        buf[i] = buf[n-1-i];
        buf[n-1-i] = t;
    }

    write(fd, buf, n);
}

int main() {
    //ctp: child to parent, ptc: parent to child
    int fd_ctp[2], fd_ptc[2];

    pipe(fd_ctp); pipe(fd_ptc);

    char ch;
    if (fork() == 0) {
        //child
        close(fd_ptc[1]);
        close(fd_ctp[0]);

        read(fd_ptc[0], &ch, 1);
        close(fd_ptc[0]);

        if (ch == 'A') {
            printf("%d: received ping\n", getpid());
            // write_int(1, getpid());
            // write(1, ": received ping\n", 17);
        }
        
        write(fd_ctp[1], "B", 1);
        close(fd_ctp[1]);
        
        exit(0);
    } else {
        //parent
        close(fd_ctp[1]);
        close(fd_ptc[0]);
        
        write(fd_ptc[1], "A", 1);
        close(fd_ptc[1]);
        read(fd_ctp[0], &ch, 1);
        close(fd_ctp[0]);
        
        if(ch == 'B') {
            printf("%d: received pong\n", getpid());
            // write_int(1, getpid());
            // write(1, ": received pong\n", 17);
        }
    }
}