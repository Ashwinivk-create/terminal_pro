#ifndef TRANSACTION_H
#define TRANSACTION_H

#define MAX_TRANSACTIONS 100

#define STATUS_CANCELLED 0
#define STATUS_SUCCESS 1

#include <libpq-fe.h>


struct Transaction
{
    int transactionId;
    char gameName[50];
    float price;
    int quantity;
    float total;
    int status;
    char timestamp[20];
};

extern struct Transaction transactions[MAX_TRANSACTIONS];

extern int transactionCount;
extern int nextTransactionId;

void menu(PGconn *conn);
void sellTicket(PGconn *Conn);
void checkTransaction(void);
void cancelTransaction(PGconn *conn);
void transactionHistory(void);


int findTransactionById(int transactionId);

#endif
