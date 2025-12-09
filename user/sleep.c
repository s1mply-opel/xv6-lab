#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if(argc <= 1) {
        fprintf(2, "no args. usage: sleep <n>\n\n");
        exit(1);
    } else if(argc > 2) {
        fprintf(2, "too many args. usage: sleep <n>\n");
        exit(1);
    }

    if (argc == 2) {
        int time = atoi(argv[1]);
        sleep(time);
        exit(0);
    }
}