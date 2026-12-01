#include <stdio.h>
#include <stdlib.h>

void nactiRadek() {
    char *response = NULL;
    size_t len;
    ssize_t ret;

    ret = getline(&response, &len, stdin);
    if (ret<0) {
        return -1;
    }
    if (response[ret-1]=='\n') {
        response[ret-1] = 0;
    }
    printf("ret=%ld resp=%p len=%lu resp=>%s<\n", ret, response, len, response);
    free(response);

    return 1;
}
int main() {
    database db;
    db_init(&db);
    while (1) {
        nactiRadek();
    }
    db_sort(&db);
    db_list(&db);
    db_destroy(&db);
}