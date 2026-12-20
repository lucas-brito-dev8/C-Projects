#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *flag;
    char *text;
    char *file;
} Arguments;

int parser_arguments(int argc, char *argv[], Arguments *args);

int main(int argc, char *argv[]) {
    Arguments args;

    if (parser_arguments(argc, argv, &args) == 1) {
        printf("Error. Invalid arguments.\n");
        return 1;
    }

    args.flag;
    args.text;
    args.file;

    //open file
    FILE *fp = fopen(args.file, "r");

    if (fp == NULL) {
        printf("Error. File doesn't exist.\n");
        return 1;
    }

    char line[1024];

    //read each file line, and stores it on list line
    while(fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, args.text) != NULL) {
            printf("%s\n", line);
        }
    }

    return 0;
}

//validate user input arguments
int parser_arguments(int argc, char *argv[], Arguments *args) {
    if (argc < 4 || argc > 5 || strcmp(argv[1], "grep") != 0) {
        return 1;
    }

    char *VALID_FLAGS[2] = { "-i", "-c" };

    args->flag = NULL;
    args->file = argv[argc - 1];

    if (argv[2][0] == '-') {
        args->flag = argv[2];
        args->text = argv[3];
    } else {
        args->text = argv[2];
    }

    if (args->flag != NULL) {
        for (int i = 0; i < 2; i++) {
            if (strcmp(VALID_FLAGS[i], args->flag) == 0) {
                break;
            } else if (i == 1) {
                printf("Error. Invalid %s flag.\n", args->flag);
                return 1;
            }
        }
    }

    return 0;
}