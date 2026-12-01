#include <stdio.h>
#include <stdlib.h>

int main() {
    char *response = NULL;
    size_t len;
    ssize_t ret;

    ret = getline(&response, &len, stdin);
    printf("ret=%ld resp=%p len=%lu resp=>%s<\n", ret, response, len, response);
    free(response);

    return 1;
}