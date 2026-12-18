#include <stdio.h>
#include <string.h>
#include <time.h>
#include "transaction.h"
#include "input.h"
#include "transaction_repository.h"

void sellTicket(PGconn *conn)
{
    struct Transaction sale;
    int gameChoice;
    int confirm = 0;
    // static int transactionId = 1000;

    do
    {
        printf("Available games are:\n");
        printf("1. Lucky 7 - 50\n");
        printf("2. Super Lotto - 100\n");
        printf("3. Mega Draw - 200\n\n");

        if (!readInteger("Select game: ", &gameChoice))
{
    printf("Unable to read game choice.\n");
    return;
}
        switch (gameChoice)
        {
            case 1:
                strcpy(sale.gameName, "Lucky 7");
                sale.price = 50;
                break;

            case 2:
                strcpy(sale.gameName, "Super Lotto");
                sale.price = 100;
                break;

            case 3:
                strcpy(sale.gameName, "Mega Draw");
                sale.price = 200;
                break;

            default:
                printf("Invalid game selection.\n");
                printf("Please select a valid game.\n\n");
                break;
        }

    } while (gameChoice < 1 || gameChoice > 3);

    do
    {
        if (!readInteger("Enter ticket quantity: ", &sale.quantity))
{
    printf("Unable to read quantity.\n");
    return;
}

        if (sale.quantity < 1 || sale.quantity > 30)
        {
            printf("Invalid quantity. Enter between 1-30.\n\n");
        }

    } while (sale.quantity < 1 || sale.quantity > 30);

    sale.total = sale.price * sale.quantity;

    printf("\n----- Confirm Sale -----\n\n");
    printf("Game Name : %s\n", sale.gameName);
    printf("Price     : %.2f\n", sale.price);
    printf("Quantity  : %d\n", sale.quantity);
    printf("Total     : %.2f\n\n", sale.total);

    do
    {
        printf("Confirm Sale?\n");
        printf("1. Yes\n");
        printf("2. No\n\n");

       
       if (!readInteger("Enter choice: ", &confirm))
   {
    printf("Unable to read confirmation choice.\n");
    return;
   }

        switch (confirm)
        {

        case 1:
    {     
                
          if (transactionCount >= MAX_TRANSACTIONS)
           {
              printf("Transaction storage is full.\n");
              return;
           }

    sale.transactionId = nextTransactionId;

    sale.status = STATUS_SUCCESS;

    time_t currentTime = time(NULL);

    if (currentTime == (time_t)-1)
    {
        printf("Unable to get current date and time.\n");
        return;
    }

    struct tm *localTime = localtime(&currentTime);

    if (localTime == NULL)
    {
        printf("Unable to convert date and time.\n");
        return;
    }

    if (strftime(sale.timestamp, sizeof(sale.timestamp),
                 "%d-%m-%Y %H:%M:%S", localTime) == 0)
    {
        printf("Unable to format timestamp.\n");
        return;
    }
    

    if (!save_transaction(conn, &sale))
{
    printf("Ticket sale could not be saved. Please try again.\n");
    return;
}

transactions[transactionCount] = sale;

transactionCount++;

nextTransactionId++;


//     printf("\n--- Storage Verification ---\n");
// printf("Stored transactions: %d\n", transactionCount);
// printf("Last stored ID: %d\n",
//        transactions[transactionCount - 1].transactionId);
// printf("Last stored game: %s\n",
//        transactions[transactionCount - 1].gameName);
// printf("Last stored total: %.2f\n",
//        transactions[transactionCount - 1].total);

                 printf("\n----- Transaction Receipt -----\n");
                 printf("Transaction ID : %d\n", sale.transactionId);
                 printf("Game Name      : %s\n", sale.gameName);
                 printf("Ticket Quantity: %d\n", sale.quantity);
                 printf("Price          : %.2f\n", sale.price);
                 printf("Total Amount   : %.2f\n", sale.total);
                 printf("Status         : %s\n", sale.status == STATUS_SUCCESS ? "SUCCESS" : "CANCELLED");
                 printf("Date & Time    : %s\n", sale.timestamp);
                 printf("---------------\n");
                break;
    }
            case 2:
                printf("Sale cancelled before submission.\n");
                break;

            default:
                printf("Invalid choice.\n\n");
                break;
        }

    } while (confirm != 1 && confirm != 2);
}