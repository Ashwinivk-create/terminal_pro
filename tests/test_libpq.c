#include <stdio.h>
#include <libpq-fe.h>

int main(void)
{
    printf("libpq version: %d\n", PQlibVersion());

    return 0;
}