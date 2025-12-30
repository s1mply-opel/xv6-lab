#include "kernel/types.h"
#include "user/user.h"

int main() {
    char s1[] = "test";
    char* s2 = "me";

    char* s3 = strcat(s1, s2);

    printf("%s\n", s3);
}