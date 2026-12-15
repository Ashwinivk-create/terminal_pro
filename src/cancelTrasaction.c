#include <stdio.h>
#include "transaction.h"
#include "input.h"

void cancelTransaction(void)
{
    int transactionId;
    int index;
    int confirm;

    if (transactionCount == 0)
    {
        printf("\nNo transactions available.\n");
        return;
    }

    while (1)
    {
    
    if (!readInteger("Enter Transaction ID: ", &transactionId))
    {
        printf("Unable to read Transaction ID.\n");
        return;
    }

    index = findTransactionById(transactionId);

    if (index == -1)
    {
        printf("Transaction not found.\n");
        continue;
    }

    if (transactions[index].status == STATUS_CANCELLED)
    {
        printf("Transaction already cancelled.\n");
        return;
    }

    printf("\n----- Transaction Details -----\n");

    printf("Transaction ID : %d\n", transactions[index].transactionId);
    printf("Game Name      : %s\n", transactions[index].gameName);
    printf("Price          : %.2f\n",transactions[index].price);
    printf("Quantity       : %d\n",transactions[index].quantity);
    printf("Total Amount   : %.2f\n", transactions[index].total);
    printf("Status         : %s\n", transactions[index].status == STATUS_SUCCESS ? "SUCCESS" : "CANCELLED");
    printf("Date & Time    : %s\n", transactions[index].timestamp);
    printf("-------------------------------\n");

    break;
}

    do
    {
        printf("\nConfirm Cancellation?\n");
        printf("1. Yes\n");
        printf("2. No\n");

        if (!readInteger("Enter choice: ", &confirm))
        {
            printf("Unable to read confirmation.\n");
            return;
        }

        switch (confirm)
        {
            case 1:
                transactions[index].status = STATUS_CANCELLED;

                printf("\nTransaction %d cancelled successfully.\n", transactionId);
                printf("Updated Status: CANCELLED\n");
                break;

            case 2:
                printf("\nCancellation request withdrawn.\n");
                break;

            default:
                printf("Invalid choice. Enter 1 or 2.\n");
                break;
        }

    } while (confirm != 1 && confirm != 2);
    
}