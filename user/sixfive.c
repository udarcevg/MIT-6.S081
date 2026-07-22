#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

char separators[] = " -\r\t\n./,";

int
issep(char c)
{
    return strchr(separators, c) != 0;
}

void
checknum(int val, int len)
{
    if(len == 0)
        return;

    if(val % 5 == 0 || val % 6 == 0)
        printf("%d\n", val);
}

void
sixfive(int fd)
{
    char c;
    int val = 0;
    int len = 0;
    int valid = 1;

    while(read(fd, &c, 1) == 1){
        if(c >= '0' && c <= '9'){
            if (valid && len < 9) {
                int digit = c - '0';
                val = val * 10 + digit;
                len++;
            } else {
                // If the number exceeds the buffer size, mark it the invalid
                valid = 0;
                len = 0;
                val = 0;
            }
        } else if(issep(c)){
            if(valid)
                checknum(val, len);
            len = 0;
            valid = 1;
            val = 0;
        } else {
            len = 0;
            valid = 0;
        }
    }
    // Process the last number if the file does not end with a separator
    if(valid)
        checknum(val, len);
}

int
main(int argc, char *argv[])
{
    // If not input files are specified, read from standard input (file descriptor 0)
    if(argc < 2){
        sixfive(0);
        exit(0);
    }

    // Process each input file in order
    for(int i = 1; i < argc; i++){
        int fd = open(argv[i], O_RDONLY);
        if(fd < 0){
            fprintf(2, "sixfive: cannot open %s\n", argv[i]);
            continue;
        }

        sixfive(fd);
        close(fd);
    }

    exit(0);
}
