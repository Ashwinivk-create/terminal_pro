#include "transaction.h"

struct Transaction transactions[MAX_TRANSACTIONS];

int transactionCount = 0;
int nextTransactionId = 1001;

int main(void)
{
    menu();
    return 0;
}