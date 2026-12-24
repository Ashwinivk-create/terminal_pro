#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include <libpq-fe.h>
#include "migration.h"

static int execute_command(PGconn *conn, const char *sql)
{
    PGresult *res = PQexec(conn, sql);

    if (res == NULL || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        fprintf(stderr, "SQL failed: %s\n", PQerrorMessage(conn));
        if (res != NULL)
            PQclear(res);
        return 0;
    }

    PQclear(res);
    return 1;
}

static int apply_migration(
    PGconn *conn,
    int version,
    const char *filename)
{
    char check_sql[128];

    snprintf(
        check_sql,
        sizeof(check_sql),
        "SELECT version FROM terminal_db1 WHERE version = %d;",
        version
    );

    PGresult *res = PQexec(conn, check_sql);

    if (res == NULL || PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        fprintf(stderr, "Migration check failed: %s\n",
                PQerrorMessage(conn));
        if (res != NULL)
            PQclear(res);
        return 0;
    }

    int already_applied = PQntuples(res) > 0;
    PQclear(res);

    if (already_applied)
    {
        printf("Migration V%d already applied.\n", version);
        return 1;
    }

    FILE *file = fopen(filename, "rb");

    if (file == NULL)
    {
        fprintf(stderr, "Cannot open migration file: %s\n", filename);
        return 0;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    long size = ftell(file);

    if (size <= 0)
    {
        fclose(file);
        return 0;
    }

    rewind(file);

    char *sql = malloc((size_t)size + 1);

    if (sql == NULL)
    {
        fclose(file);
        return 0;
    }

    size_t bytes = fread(sql, 1, (size_t)size, file);
    fclose(file);

    if (bytes != (size_t)size)
    {
        free(sql);
        return 0;
    }

    sql[size] = '\0';

    if (!execute_command(conn, "BEGIN"))
    {
        free(sql);
        return 0;
    }

    res = PQexec(conn, sql);
    free(sql);

   if (res == NULL ||
    (PQresultStatus(res) != PGRES_COMMAND_OK &&
     PQresultStatus(res) != PGRES_TUPLES_OK))
    {
        fprintf(stderr, "Migration V%d failed: %s\n",
                version, PQerrorMessage(conn));

        if (res != NULL)
            PQclear(res);

        execute_command(conn, "ROLLBACK");
        return 0;
    }

    PQclear(res);

    char insert_sql[128];

    snprintf(
        insert_sql,
        sizeof(insert_sql),
        "INSERT INTO terminal_db1(version) VALUES (%d);",
        version
    );

    if (!execute_command(conn, insert_sql))
    {
        execute_command(conn, "ROLLBACK");
        return 0;
    }

    if (!execute_command(conn, "COMMIT"))
    {
        execute_command(conn, "ROLLBACK");
        return 0;
    }

    printf("Migration V%d applied successfully!\n", version);

    return 1;
}

int run_migrations(PGconn *conn)
{
    if (conn == NULL || PQstatus(conn) != CONNECTION_OK)
    {
        printf("Database connection is not available.\n");
        return 0;
    }

    if (!execute_command(
            conn,
            "CREATE TABLE IF NOT EXISTS terminal_db1 ("
            "version INTEGER PRIMARY KEY,"
            "applied_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
            ");"))
    {
        return 0;
    }

    if (!apply_migration(
            conn,
            1,
            "database/migrations/create_transactions1.sql"))
    {
        return 0;
    }

    if (!apply_migration(
            conn,
            2,
            "database/migrations/transaction_id_identity2.sql"))
    {
        return 0;
    }

    
    if (!apply_migration(
            conn,
            3,
            "database/migrations/addingCol.sql"))
    {
        return 0;
    }

    return 1;
}