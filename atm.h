#ifndef ATM_H
#define ATM_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ACCOUNTS 200
#define MAX_NAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 20

//usre info
typedef struct {
    int accountNumber;
    char bankName[MAX_NAME_LENGTH];
    char firstName[MAX_NAME_LENGTH];
    char lastName[MAX_NAME_LENGTH];
    int id;
    char password[MAX_PASSWORD_LENGTH];
    double balance; 
} Account;

//atm
typedef struct {
    Account accounts[MAX_ACCOUNTS];
    int numberOfAccounts;  
} ATM;


//imtiazi 
typedef struct Stack{
    char items[10][100];
    int top;
}Stack;

void AtmInitializer(Account accounts[]);
void login(Account *accounts, Stack *stack);
int Counting();
void WithdrawMoney(Account *account, int i, Stack *stack);
void Deposit(Account *account, int i, Stack *stack);
void CheckMoney(Account *account, int i, Stack *stack);
void MoneyTransfer(Account *account, int i, Stack *stack);
void lastTransactions(Account *account, int userIndex, Stack *stack);
void push(Stack *stack, const char *item);



#endif
