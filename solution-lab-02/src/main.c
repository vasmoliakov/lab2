#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_bool(int value) {
    if (value)
        printf("true\n");
    else
        printf("false\n");
}

void print_result(int found, int value) {
    if (found)
        printf("%d\n", value);
    else
        printf("none\n");
}

int run_command(AvlSet *set, const char *cmd, int key) {
    int result = 0;

    if (strcmp(cmd, "INSERT") == 0) {
        avlset_insert(set, key);
    } else if (strcmp(cmd, "DELETE") == 0) {
        avlset_delete(set, key);
    } else if (strcmp(cmd, "EXISTS") == 0) {
        print_bool(avlset_exists(set, key));
    } else if (strcmp(cmd, "NEXT") == 0) {
        int found = avlset_next(set, key, &result);
        print_result(found, result);
    } else if (strcmp(cmd, "PREV") == 0) {
        int found = avlset_prev(set, key, &result);
        print_result(found, result);
    } else {
        return 0;
    }
    return 1;
}

int main(void) {
    AvlSet *set = avlset_create();

    if (set == NULL) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];
    int status = EXIT_SUCCESS;

    while (scanf("%31s", cmd) == 1) {
        int key = 0;
        if (scanf("%d", &key) != 1 || !run_command(set, cmd, key)) {
            fprintf(stderr, "bad command: %s\n", cmd);
            status = EXIT_FAILURE;
            break;
        }
    }
    avlset_destroy(set);
    return status;
}
