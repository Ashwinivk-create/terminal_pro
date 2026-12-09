#include <stdio.h>
#include "transaction.h"
#include "input.h"


void menu(void)
{
    int choice;

    do
    {
        printf("\n===== TERMINAL TRANSACTION SYSTEM =====\n");
        printf("1. Sell Ticket\n");
        printf("2. Request Cancellation\n");
        printf("3. Check Transaction\n");
        printf("4. View Transaction History\n");
        printf("5. Transaction Summary\n");
        printf("6. Save Transaction Log\n");
        printf("7. Exit\n");

        if (!readInteger("Enter your choice: ", &choice))
{
    printf("Input ended or could not be read.\n");
    return ;
}
        switch (choice)
        {
            case 1:
                sellTicket();
                break;

            case 2:
                printf("Cancellation not implemented yet.\n");
                break;

            case 3:
               checkTransaction();
                break;

            case 4:
                printf("History not implemented yet.\n");
                break;

            case 5:
                printf("Summary not implemented yet.\n");
                break;

            case 6:
                printf("Save Log not implemented yet.\n");
                break;

            case 7:
                printf("Exiting Terminal Transaction System...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 7);
}
