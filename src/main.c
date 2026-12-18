#include "transaction.h"
#include "db_connection.h"
#include "migration.h"

struct Transaction transactions[MAX_TRANSACTIONS];

int transactionCount = 0;
int nextTransactionId = 1001;

int main(void)
{
    PGconn *conn = db_connect();
    
    if (!run_migrations(conn))
{
    printf("Database migration initialization failed.\n");
    /* Close the connection and exit using your existing cleanup logic. */
}

if (conn == NULL)
{
    fprintf(stderr, "Unable to connect to PostgreSQL.\n");   
     return 1;
}

   menu(conn);
   db_disconnect(conn);

    return 0;
}