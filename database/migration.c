#include <stdio.h>
#include <stdlib.h>
#include <libpq-fe.h>
#include "migration.h"

int run_migrations(PGconn *conn)
{
    if (conn == NULL || PQstatus(conn) != CONNECTION_OK)
    {
        printf("Database connection is not available.\n");
        return 0;
    }

    // Step 1: Create migration tracking table
    PGresult *res = PQexec(conn,
        "CREATE TABLE IF NOT EXISTS schema_migrations ("
        "version INTEGER PRIMARY KEY,"
        "applied_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
        ");");

    if (res == NULL || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        printf("Migration initialization failed: %s\n",
               PQerrorMessage(conn));
        if (res) PQclear(res);
        return 0;
    }

    PQclear(res);

    // Step 2: Check whether migration V1 has already run
    res = PQexec(conn,
        "SELECT version FROM schema_migrations WHERE version = 1;");

    if (res == NULL || PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Migration check failed: %s\n", PQerrorMessage(conn));
        if (res) PQclear(res);
        return 0;
    }

    if (PQntuples(res) > 0)
    {
        printf("Migration V1 already applied.\n");
        PQclear(res);
        return 1;
    }

    PQclear(res);

    // Step 3: Read the SQL migration file
    FILE *file = fopen(
        "database/migrations/V1__create_transactions.sql", "rb");

    if (file == NULL)
    {
        printf("Cannot open migration SQL file.\n");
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
        printf("Migration file is empty or unreadable.\n");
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
        printf("Failed to read migration file.\n");
        free(sql);
        return 0;
    }

    sql[size] = '\0';

    // Step 4: Start a database transaction
    res = PQexec(conn, "BEGIN");

    if (res == NULL || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        printf("Could not start migration transaction.\n");
        if (res) PQclear(res);
        free(sql);
        return 0;
    }

    PQclear(res);

    // Step 5: Execute the SQL file
    res = PQexec(conn, sql);
    free(sql);

    if (res == NULL || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        printf("Migration failed: %s\n", PQerrorMessage(conn));
        if (res) PQclear(res);
        goto rollback;
    }

    PQclear(res);

    // Step 6: Record successful migration
    res = PQexec(conn,
        "INSERT INTO schema_migrations(version) VALUES (1);");

    if (res == NULL || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        printf("Failed to record migration: %s\n",
               PQerrorMessage(conn));
        if (res) PQclear(res);
        goto rollback;
    }

    PQclear(res);

    // Step 7: Commit both changes
    res = PQexec(conn, "COMMIT");

    if (res == NULL || PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        printf("Migration commit failed: %s\n",
               PQerrorMessage(conn));
        if (res) PQclear(res);
        return 0;
    }

    PQclear(res);

    printf("Migration V1 applied successfully!\n");
    return 1;

rollback:
    res = PQexec(conn, "ROLLBACK");
    if (res) PQclear(res);
    return 0;
}