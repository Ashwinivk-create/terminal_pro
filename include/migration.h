#ifndef MIGRATION_H
#define MIGRATION_H

#include <libpq-fe.h>

int run_migrations(PGconn *conn);

#endif
