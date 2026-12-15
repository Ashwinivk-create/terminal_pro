#include <stdio.h>
#include "transaction.h"


void transactionHistory(void)
{
    if (transactionCount == 0)
    {
        printf("\nNo transaction history available.\n");
        return;
    }

    printf("\n========== TRANSACTION HISTORY ==========\n");

    for (int i = 0; i < transactionCount; i++)
    {
        printf("\nTransaction ID : %d", transactions[i].transactionId);
        printf("\nGame           : %s", transactions[i].gameName);
        printf("\nQuantity       : %d", transactions[i].quantity);
        printf("\nTotal Amount   : %.2f", transactions[i].total);
        printf("\nStatus         : %d", transactions[i].status);

        printf("\n-----------------------------------------\n");
    }
}