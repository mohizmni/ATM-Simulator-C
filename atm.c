#include "atm.h"

//main menu
void Menu(Account *account, int i, Stack *stack)
{
    int order;

    while (1) 
    {
        printf("\n|----------------------------------------|\n");
        printf("|         Select the desired operation   |\n");
        printf("| 1: Withdraw money                       |\n");
        printf("| 2: Deposit                              |\n");
        printf("| 3: Check inventory                      |\n");
        printf("| 4: Money transfer                        |\n");
        printf("| 5: Last 10 transactions                 |\n");
        printf("| 6: Exit                                 |\n");
        printf("|----------------------------------------|\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &order) != 1) { 
            while(getchar() != '\n'); 
            printf("Invalid input! Please enter a number between 1 and 6.\n");
            continue;
        }
        switch (order)
        {
            case 1:
                printf("\n* Withdraw money *\n");
                WithdrawMoney(account, i, stack);
                break;
            case 2:
                printf("\n* Deposit *\n");
                Deposit(account, i, stack);
                break;
            case 3:
                printf("\n* Check inventory *\n");
                CheckMoney(account, i, stack);
                break;
            case 4:
                printf("\n* Money transfer *\n");
                MoneyTransfer(account, i, stack);
                break;
            case 5:
                printf("\n* Last 10 transactions *\n");
                lastTransactions(account, i, stack);
                break;
            case 6:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 6.\n");
                break;
        }
    }
}

// Reads account information from "info.txt" and stores it into the provided accounts array.
void AtmInitializer(Account accounts[]) {
    FILE* file = fopen("info.txt", "r");
    if (file == NULL) {
        printf("Failed to open info.txt\n");
        return;
    }

    int numberOfAccounts = Counting();
    rewind(file);

    for (int i = 0; i < numberOfAccounts; i++) {
        fscanf(file, "%49s %49s %d %49s %d %lf %19s",
               accounts[i].firstName,
               accounts[i].lastName,
               &accounts[i].id,
               accounts[i].bankName,
               &accounts[i].accountNumber,
               &accounts[i].balance,
               accounts[i].password);
    }

    fclose(file);
}

void login(Account *accounts, Stack *stack) {
    int enteredID, password;
    int errorCount = 0;
    int accountIndex = -1;
    int choice;

    int totalAccounts = Counting();

    printf("\n*** Welcome to the ATM System ***\n");
    printf("Please enter your ID to login: ");
    scanf("%d", &enteredID);

    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].id == enteredID) {
            accountIndex = i;
            break;
        }
    }

    if (accountIndex == -1) {
        printf("ID not found. Please try again.\n\n");
        login(accounts, stack);  // Retry login
        return;
    }

    while (1) {
        printf("Please enter your password: ");
        scanf("%d", &password);

        if (accounts[accountIndex].password == password) {
            printf("\nWelcome, %s!\n\n", accounts[accountIndex].firstName);
            Menu(accounts, accountIndex, stack);
            break;
        } else {
            errorCount++;
            if (errorCount >= 3) {
                printf("Too many failed attempts. Please login again.\n\n");
                login(accounts, stack);  // Restart login
                break;
            }

            printf("Incorrect password.\n");
            printf("1: Go back to ID entry\n");
            printf("2: Retry password\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            if (choice == 1) {
                login(accounts, stack);
                break;
            } else if (choice == 2) {
                printf("Please try entering your password again.\n");
            } else {
                printf("Invalid choice. Restarting login.\n\n");
                login(accounts, stack);
                break;
            }
        }
    }
}

//Withdraws money from a user's account
void WithdrawMoney(Account *account, int i, Stack *stack)
{
    int money, choice, error = 0;
    int num = i; 

    printf("============================================\n");
    printf("          Withdraw Money from Account       \n");
    printf("============================================\n");

    while (1) {
        printf("Enter the amount to withdraw: ");
        scanf("%d", &money);

        if (money <= 0) {
            printf("\nInvalid amount! Please enter a positive value.\n\n");
            continue;
        }

        if (money > account[num].balance) {
            //increment error counter for insufficient funds
            ++error;
            if (error >= 10) {
                printf("\nToo many failed attempts! Please log in again.\n");
                login(account, stack);
                return;
            }

            printf("\nInsufficient account balance!\n");
            printf("1: Enter a new amount\n2: Back to menu\n");
            scanf("%d", &choice);

            if (choice == 1) {
                continue; //retry
            } else if (choice == 2) {
                Menu(account, num, stack);
                return;
            } else {
                printf("\nInvalid operation! Returning to menu...\n");
                Menu(account, num, stack);
                return;
            }
        }

        printf("\nProcessing your withdrawal... $$\n\n");

        account[num].balance -= money;

        int line_file = Counting();
        FILE* file = fopen("info.txt", "w");
        if (!file) {
            printf("Error opening file!\n");
            return;
        }

        for (int j = 0; j < line_file; j++) {
            fprintf(file, "%s %s %d %s %d %d %d\n",
                    account[j].firstName,
                    account[j].lastName,
                    account[j].id,
                    account[j].bankName,
                    account[j].accountNumber,
                    account[j].balance,
                    account[j].password);
        }
        fclose(file);

        push(stack, "WithdrawMoney");

        printf("Do you want a receipt? (1: Yes, 2: No): ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\n-----------------------------------------------------------\n");
            printf("                 Account Withdrawal Receipt               \n");
            printf("Amount withdrawn: %d\n", money);
            printf("From account: %s %s\n", account[num].firstName, account[num].lastName);
            printf("-----------------------------------------------------------\n\n");
        }

        printf("Do you want to perform another operation? (1: Yes, 2: No): ");
        scanf("%d", &choice);

        if (choice == 1) {
            Menu(account, num, stack);
            return;
        } else if (choice == 2) {
            printf("\nThank you for using our ATM. Goodbye!\n");
            exit(0);
        } else {
            printf("\nInvalid choice! Returning to menu...\n");
            Menu(account, num, stack);
            return;
        }
    }
}

//Adds money to the user's account
void Deposit(Account *account, int i, Stack *stack)
{
    int money, choice;
    int num = i;

    printf("============================================\n");
    printf("          Deposit Money to Account          \n");
    printf("============================================\n");
    printf("Please enter the amount of money to deposit: ");
    scanf("%d", &money);
    if (money <= 0) {
        printf("\nInvalid amount! Please enter a positive value.\n\n");
        Deposit(account, num, stack);
        return;
    }

    printf("\nProcessing deposit... $$\n\n");

    // Update account balance
    account[num].balance += money;
    int total_accounts = Counting();
    FILE* file = fopen("info.txt", "w");
    if (!file) {
        printf("Error opening file!\n");
        return;
    }

    for (int j = 0; j < total_accounts; j++) {
        fprintf(file, "%s %s %d %s %d %d %d\n",
                account[j].firstName,
                account[j].lastName,
                account[j].id,
                account[j].bankName,
                account[j].accountNumber,
                account[j].balance,
                account[j].password);
    }
    fclose(file);
    push(stack, "Deposit");

    printf("Do you want a receipt? (1: Yes, 2: No): ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("\n-----------------------------------------------------------\n");
        printf("                 Deposit Receipt                         \n");
        printf("Amount deposited: %d\n", money);
        printf("To account: %s %s\n", account[num].firstName, account[num].lastName);
        printf("-----------------------------------------------------------\n\n");
    } else if (choice != 2) {
        printf("\nInvalid operation! Skipping receipt.\n\n");
    }

    printf("Do you want to perform another operation? (1: Yes, 2: No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        Menu(account, num, stack);
    } else if (choice == 2) {
        printf("\nThank you for using our ATM. Goodbye!\n");
        exit(0);
    } else {
        printf("\nInvalid choice! Returning to menu...\n");
        Menu(account, num, stack);
    }
}

//current balance of the user's account
void CheckMoney(Account *account, int i, Stack *stack)
{
    int choice;
    int num = i;
    printf("============================================\n");
    printf("           Check Account Balance            \n");
    printf("============================================\n");
    printf("Your current balance: %d\n\n", account[num].balance);

    push(stack, "Check Money");
    printf("Do you want a receipt? (1: Yes, 2: No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("\n-----------------------------------------------------------\n");
        printf("                  Balance Receipt                        \n");
        printf("Account ID: %d\n", account[num].id);
        printf("Current Balance: %d\n", account[num].balance);
        printf("-----------------------------------------------------------\n\n");
    } else if (choice != 2) {
        printf("\nInvalid operation! Skipping receipt.\n\n");
    }
    printf("Do you want to perform another operation? (1: Yes, 2: No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        Menu(account, num, stack);
    } else if (choice == 2) {
        printf("\nThank you for using our ATM. Goodbye!\n");
        exit(0);
    } else {
        printf("\nInvalid choice! Returning to menu...\n");
        Menu(account, num, stack);
    }
}

//Count the number of users in the file
int Counting() 
{
    FILE *file = fopen("info.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open the file.\n");
        return 0;
    }

    int lineCount = 0;
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            lineCount++;
        }
    }

    fclose(file);
    return lineCount + 1;
}

//function to transfer money from the current account to another account
void MoneyTransfer(Account *account, int i, Stack *stack) 
{
    int money, choice, num;
    num = i;
    int totalUsers = Counting();

    printf("Enter the amount to transfer: ");
    scanf("%d", &money);
    if (money <= 0) {
        printf("Invalid amount! Restarting the operation...\n\n");
        MoneyTransfer(account, num, stack);
        return;
    }

    if (account[num].balance < money) {
        printf("Insufficient balance!\n1: Enter a new amount\t2: Back to menu\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            MoneyTransfer(account, num, stack);
        } else {
            Menu(account, num, stack);
        }
        return;
    }
    char bank[20];
    bool bankFound = false;
    int attempts = 0;

    while (!bankFound && attempts < 3) {
        printf("Enter the destination bank name: ");
        scanf("%s", bank);

        for (int j = 0; j < totalUsers; j++) {
            if (strcmp(bank, account[j].bankName) == 0) {
                bankFound = true;
                break;
            }
        }

        if (!bankFound) {
            attempts++;
            printf("Invalid bank name! Attempts left: %d\n", 3 - attempts);
            printf("1: Retry\t2: Back to menu\t3: Exit\nChoice: ");
            scanf("%d", &choice);

            if (choice == 2) {
                Menu(account, num, stack);
                return;
            } else if (choice == 3) {
                exit(0);
            } else if (choice != 1) {
                printf("Invalid choice! Returning to menu...\n");
                Menu(account, num, stack);
                return;
            }
        }
    }

    if (!bankFound) {
        printf("Too many failed attempts. Returning to menu...\n");
        Menu(account, num, stack);
        return;
    }
    int accountNumber;
    printf("Enter the destination account number: ");
    scanf("%d", &accountNumber);

    bool accountFound = false;
    for (int j = 0; j < totalUsers; j++) {
        if (strcmp(bank, account[j].bankName) == 0 && account[j].accountNumber == accountNumber) {
            accountFound = true;

            printf("Do you want to transfer money to %s %s's account?\n1: Yes\t2: No\nChoice: ", 
                   account[j].firstName, account[j].lastName);
            scanf("%d", &choice);

            if (choice == 1) {
                account[j].balance += money;
                account[num].balance -= money;

                FILE *file = fopen("info.txt", "w");
                for (int k = 0; k < totalUsers; k++) {
                    fprintf(file, "%s %s %d %s %d %d %d\n", 
                            account[k].firstName, account[k].lastName, account[k].id, 
                            account[k].bankName, account[k].accountNumber, account[k].balance, 
                            account[k].password);
                }
                fclose(file);

                push(stack, "MoneyTransfer");
                printf("Transfer successful!\nDo you want a receipt?\n1: Yes\t2: No\nChoice: ");
                scanf("%d", &choice);
                if (choice == 1) {
                    printf("-------------------------------------------------\n");
                    printf("\tMoney Transfer Receipt\n");
                    printf("Transferred %d from your account to %s %s\n", 
                           money, account[j].firstName, account[j].lastName);
                    printf("-------------------------------------------------\n\n");
                }

                printf("Do you want to continue?\n1: Yes\t2: No\nChoice: ");
                scanf("%d", &choice);
                if (choice == 2) {
                    exit(0);
                } else {
                    Menu(account, num, stack);
                }
                return;
            } else {
                printf("Operation cancelled. Restarting...\n\n");
                MoneyTransfer(account, num, stack);
                return;
            }
        }
    }
    if (!accountFound) {
        printf("Account number not found!\n1: Retry\t2: Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            MoneyTransfer(account, num, stack);
        } else {
            exit(0);
        }
    }
}

//last 10 transactions of the user
void lastTransactions(Account *account, int userIndex, Stack *stack)
{
    int choice;
    printf("**************** Last 10 Transactions ****************\n");
    if (stack->top == 0) {
        printf("No transactions available.\n");
    } else {
        for (int i = 0; i < stack->top; i++) {
            printf("%d. %s\n", i + 1, stack->items[i]);
        }
    }

    printf("******************************************************\n\n");
    printf("Do you want to continue? 1: Yes  2: No\n");
    scanf("%d", &choice);
    if (choice == 2) {
        exit(0);
    } else if (choice == 1) {
        Menu(account, userIndex, stack);
    } else {
        printf("Invalid input! Returning to menu...\n");
        Menu(account, userIndex, stack);
    }
}

// Add a new transaction to the stack (keep only last 10)
void push(Stack *stack, const char *item)
{
    if (stack->top == 10) {
        for (int i = 0; i < 9; i++) {
            strcpy(stack->items[i], stack->items[i + 1]);
        }
        strcpy(stack->items[9], item);
    } else {
        strcpy(stack->items[stack->top], item);
        stack->top++;
    }
}
