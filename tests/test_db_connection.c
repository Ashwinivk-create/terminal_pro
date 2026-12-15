#include <stdio.h>
#include "db_connection.h"

int main(void)
{
    PGconn *conn = db_connect();

    if (conn == NULL)
    {
        printf("Database connection test FAILED.\n");
        return 1;
    }

    printf("Database connection test PASSED.\n");

    db_disconnect(conn);

    return 0;
}