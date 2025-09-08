#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "atm.h"

int main()
{
    Stack stack; 
    stack.top = 0;
    int NumberOfUsers = Counting();

    Account *accounts = (Account*)malloc(NumberOfUsers * sizeof(Account));
    if (accounts == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    AtmInitializer(accounts);
    printf("\n|-----------------------------------|\n");
    printf("|        Welcome to the ATM      |\n");
    printf("|-----------------------------------|\n\n");

    login(accounts, &stack);
    free(accounts);

    return 0;
}
