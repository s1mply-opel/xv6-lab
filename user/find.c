#include "kernel/types.h"
#include "kernel/fs.h"
#include "user/user.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"

// find whats wrong
// void find(char* path, char* filename){
//     int fd;
//     struct stat st;
//     struct dirent de;
//     char buf[512], *p;

//     if ((fd = open(path, O_RDONLY)) < 0) {
//         fprintf(2, "find: cannot open %s\n", path);
//         return;
//     }

//     if (fstat(fd, &st) < 0) {
//         fprintf(2, "find: cannot stat1 %s\n", path);
//         return;
//     }

//     switch (st.type) {
//         case T_DIR:
//             strcpy(buf, path);
//             p = buf + strlen(buf); //p is pointer to end of buf.
//             *p++ = '/'; // append a '/' to end of path
        
//             struct stat file_st;
//             // int num = 0;
//             // for each item in current path
//             while (read(fd, &de, sizeof(de)) == sizeof(de)) {
//                 // Ignore any "hidden files"
//                 if (de.inum == 0) {
//                     continue;
//                 }

//                 char tmp[512];
//                 strcpy(tmp, buf);
//                 strcat(tmp, de.name);
                
//                 if (stat(tmp, &file_st) < 0) {
//                     fprintf(2, "find: can't stat2 %s, path: %s, filename: %s\n", tmp, buf, filename);
//                     return;
//                 }

//                 switch (file_st.type) {
//                     case T_DEVICE:
//                     case T_FILE:
//                         if (strcmp(de.name, filename) == 0) {
//                             printf("%s%s\n", buf, filename);
//                         }
//                         break;
//                     case T_DIR:
//                         if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0) {
//                             continue;
//                         } else {
//                             char *appended_path = strcat(buf, de.name);
//                             // printf("appended_path: %s\n", appended_path);
//                             find(appended_path, filename);
//                         }
//                         break;
//                 }
//             }
//             break;
//     }
//     close(fd);
// }


void find(char *path, char *filename) {
    int fd;
    struct stat st;
    struct dirent de;
    char buf[512], *p;

    if ((fd = open(path, O_RDONLY)) < 0) {
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    if (fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", path);
        return;
    }

    if (st.type != T_DIR) {
        fprintf(2, "find: %s is not directory\n", path);
        return;
    }

    strcpy(buf, path);
    p = buf + strlen(buf);
    *p++ = '/';

    while(read(fd, &de, sizeof(de)) == sizeof(de)) {
        if (de.inum == 0) continue;
        
        char abs_path[512];
        strcpy(abs_path, buf);
        strcat(abs_path, de.name);

        if (stat(abs_path, &st) < 0) {
            fprintf(2, "find: cannot stat %s\n", abs_path);
            return;
        }

        switch (st.type) {
            case T_DIR:
                if (strcmp(de.name, ".") != 0 && strcmp(de.name, "..") != 0) {
                    find(abs_path, filename);
                }
                break;

            case T_DEVICE:
            case T_FILE:
                if (strcmp(de.name, filename) == 0) {
                    printf("%s\n", abs_path);
                }
                break;
        }
    }    

    
    close(fd);
}


int main(int argc, char* argv[]) {
    if (argc == 2) {
        find(".", argv[1]);
        exit(0);
    } else if (argc > 2) {
        int i;
        for(i = 2; i < argc; i++) {
            find(argv[1], argv[i]);
        }
        exit(0);
    } else {
        fprintf(2, "usage: %s <starting location> <file(s)>\n", argv[0]);
        exit(1);
    }
}