#include "transaction.h"

int findTransactionById(int transactionId)
{
    for (int i = 0; i < transactionCount; i++)
    {
        if (transactions[i].transactionId == transactionId)
        {
            return i;
        }
    }

    return -1;
}