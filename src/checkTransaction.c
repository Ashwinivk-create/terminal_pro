#include <stdio.h>
#include "transaction.h"
#include "input.h"
#include "transaction_repository.h"

void checkTransaction(void)
{
    int searchId;

    struct Transaction transaction;

    while (1)
    {
        if (!readInteger("\nEnter Transaction ID (0 to exit): ", &searchId))
        {
            printf("Unable to read Transaction ID.\n");
            return;
        }

        if (searchId == 0)
        {
            return;
        }

        int result = getTransactionById(searchId, &transaction);

        if (result == -1)
        {
            printf("Database error while searching transaction.\n");
            return;
        }

        if (result == 0)
        {
            printf("\nTransaction not found. Try Again.\n");
            continue;
        }

        printf("\n----- Transaction Details -----\n");

        printf("Transaction ID : %d\n", transaction.transactionId);

        printf("Game Name : %s\n", transaction.gameName);

        printf("Price : %.2f\n", transaction.price);

        printf("Quantity : %d\n", transaction.quantity);

        printf("Total Amount : %.2f\n", transaction.total);

        printf("Status : %s\n",
               transaction.status == STATUS_SUCCESS
                   ? "SUCCESS"
                   : "CANCELLED");

        printf("Date & Time : %s\n", transaction.timestamp);

        printf("-------------------------------\n");

        return;
    }
}
