#include <stdio.h>
#include "transaction.h"
#include "input.h"


void checkTransaction(void){
    int searchId;
    int index;


    if (transactionCount == 0)
    {
        printf("No Transaction available\n");
        return;
    }

while(1)
{
    if (!readInteger("\nEnter Transaction ID: \n", &searchId))
    {
        printf("Unable to read Transaction ID.\n");
        return;
    }
   
    if(searchId ==0){
        return;
    }
             
   index = findTransactionById(searchId);

    if (index == -1)
    {
        printf("\nTransaction not found. Try Again\n");
        continue;
        
    }

   
            printf("The Transaction id : %d\n", transactions[index].transactionId);

            printf("Game Name :  %s\n" , transactions[index].gameName);

            printf("Price  :  %.2f\n" , transactions[index].price);

            printf("Quantity : %d\n", transactions[index].quantity);

            printf("Total Amount : %.2f\n", transactions[index].total);

             printf("Status  : %s\n", transactions[index].status == STATUS_SUCCESS ? "SUCCESS" : "CANCELLED");
              
             printf("Date & Time : %s\n", transactions[index].timestamp);

            printf("-------------------------------\n");
            
        return;
}
      
}