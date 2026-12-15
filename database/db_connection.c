#include <stdio.h>
#include <stdlib.h>

#include "db_connection.h"

PGconn *db_connect(void)
{
    const char *conninfo = getenv("TERMINAL_DB_CONN");

    if (conninfo == NULL || conninfo[0] == '\0')
    {
        fprintf(stderr, "Database configuration is missing.\n");
        return NULL;
    }

    PGconn *conn = PQconnectdb(conninfo);

    if (conn == NULL)
    {
        fprintf(stderr, "Unable to allocate database connection.\n");
        return NULL;
    }

    if (PQstatus(conn) != CONNECTION_OK)
    {
        fprintf(stderr, "Database connection failed: %s\n",
                PQerrorMessage(conn));

        PQfinish(conn);
        return NULL;
    }

    printf("Connected to PostgreSQL successfully!\n");

    return conn;
}

void db_disconnect(PGconn *conn)
{
    if (conn != NULL)
    {
        PQfinish(conn);
        printf("Database connection closed.\n");
    }
}