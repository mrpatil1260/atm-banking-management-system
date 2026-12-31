#include "header.h"

struct account
{
    long long acc_num;
    char name[100];
    int pin;
    float acc_bal;
};

typedef struct account ACC;

void create_acc(ACC **acc, int ele, int *count);
void display(ACC *);
void display_all(ACC **acc, int count);
int search_acc(ACC **acc, int count, long long acc_num);
void update_acc(ACC **acc, int count);
void delete_acc(ACC **acc, int *count);
void login(ACC **acc, int count);

int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        printf("USAGE: ./a.out No.Of Accounts\n");
        return 1;
    }

    ACC **acc;
    int ele = atoi(argv[1]);
    int count = 0;
    int i;

    if(ele <= 0)
    {
        printf("Invalid Account Capacity\n");
        return 1;
    }

    acc = malloc(sizeof(ACC *) * ele);
    if(acc == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    for(i = 0; i < ele; i++)
    {
        acc[i] = malloc(sizeof(ACC));
        if(acc[i] == NULL)
        {
            printf("Memory allocation failed\n");
            while(i > 0)
                free(acc[--i]);
            free(acc);
            return 1;
        }
    }

    int op;
    do
    {
        printf("\n=========================================\n");
        printf("        ATM BANKING MANAGEMENT\n");
        printf("=========================================\n");
        printf("1. Create Account\n");
        printf("2. Display All Accounts\n");
        printf("3. Search Account\n");
        printf("4. Update Account\n");
        printf("5. Delete Account\n");
        printf("6. Login\n");
        printf("7. Exit\n");
        printf("\nEnter the operation: ");
        scanf("%d", &op);

        switch(op)
        {
            case 1:
                create_acc(acc, ele, &count);
                break;
            case 2:
                display_all(acc, count);
                break;
            case 3:
            {
                long long acc_num;
                printf("Enter Account Number: ");
                scanf("%lld", &acc_num);
                int index = search_acc(acc, count, acc_num);
                if(index != -1)
                {
                    printf("Account Found!!\n");
                    display(acc[index]);
                }
                else
                    printf("Account Not Found!!\n");
                break;
            }
            case 4:
                update_acc(acc, count);
                break;
            case 5:
                delete_acc(acc, &count);
                break;
            case 6:
                login(acc, count);
                break;
            case 7:
                printf("Thank You for Using ATM Banking System!!\n");
                break;
            default:
                printf("Invalid Operation\n");
        }
    } while(op != 7);

    for(i = 0; i < ele; i++)
        free(acc[i]);
    free(acc);
    return 0;
}

void display(ACC *acc)
{
    printf("=================================================\n");
    printf("Account Number: %lld\n", acc->acc_num);
    printf("Account Name: %s\n", acc->name);
    printf("PIN: %d\n", acc->pin);
    printf("Account Balance: %.2f\n", acc->acc_bal);
    printf("=================================================\n");
}

void create_acc(ACC **acc, int ele, int *count)
{
    int i, duplicate = 0;

    if(*count < ele)
    {
        printf("Enter the account number: ");
        scanf("%lld", &acc[*count]->acc_num);

        for(i = 0; i < *count; i++)
        {
            if(acc[i]->acc_num == acc[*count]->acc_num)
            {
                duplicate = 1;
                printf("Account number already Exists!!\n");
                break;
            }
        }

        if(duplicate == 0)
        {
            printf("Enter Name: ");
            scanf(" %99[^\n]", acc[*count]->name);

            do
            {
                printf("Enter 4 digit PIN: ");
                scanf("%d", &acc[*count]->pin);
                if(acc[*count]->pin < 1000 || acc[*count]->pin > 9999)
                    printf("Enter a valid 4 digit PIN!!\n");
            } while(acc[*count]->pin < 1000 || acc[*count]->pin > 9999);

            do
            {
                printf("Enter Initial Balance: ");
                scanf("%f", &acc[*count]->acc_bal);
                if(acc[*count]->acc_bal < 0)
                    printf("Balance cannot be negative!!\n");
            } while(acc[*count]->acc_bal < 0);

            printf("Account Created Successfully!!\n");
            display(acc[*count]);
            (*count)++;
        }
    }
    else
        printf("Account Capacity is Full!!\n");
}

void display_all(ACC **acc, int count)
{
    int i;
    if(count == 0)
        printf("No Accounts Available!!\n");
    else
        for(i = 0; i < count; i++)
            display(acc[i]);
}

int search_acc(ACC **acc, int count, long long acc_num)
{
    int i;
    for(i = 0; i < count; i++)
        if(acc[i]->acc_num == acc_num)
            return i;
    return -1;
}

void update_acc(ACC **acc, int count)
{
    long long acc_num;
    int index;

    if(count == 0)
    {
        printf("No Accounts Available!!\n");
        return;
    }

    printf("Enter Account Number to Update: ");
    scanf("%lld", &acc_num);
    index = search_acc(acc, count, acc_num);

    if(index != -1)
    {
        printf("Account Found!!\n");
        printf("Enter New Name: ");
        scanf(" %99[^\n]", acc[index]->name);

        do
        {
            printf("Enter New 4 digit PIN: ");
            scanf("%d", &acc[index]->pin);
            if(acc[index]->pin < 1000 || acc[index]->pin > 9999)
                printf("Enter a valid 4 digit PIN!!\n");
        } while(acc[index]->pin < 1000 || acc[index]->pin > 9999);

        printf("Account Updated Successfully!!\n");
        display(acc[index]);
    }
    else
        printf("Account Not Found!!\n");
}

void delete_acc(ACC **acc, int *count)
{
    long long acc_num;
    int index, i;

    if(*count == 0)
    {
        printf("No Accounts Available!!\n");
        return;
    }

    printf("Enter Account Number to Delete: ");
    scanf("%lld", &acc_num);
    index = search_acc(acc, *count, acc_num);

    if(index != -1)
    {
        for(i = index; i < (*count) - 1; i++)
            *acc[i] = *acc[i + 1];

        (*count)--;
        printf("Account Deleted Successfully!!\n");
    }
    else
        printf("Account Not Found!!\n");
}

void login(ACC **acc, int count)
{
    long long acc_num;
    int pin, index, op;
    float amount;

    if(count == 0)
    {
        printf("No Accounts Available!!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%lld", &acc_num);
    printf("Enter PIN: ");
    scanf("%d", &pin);
    index = search_acc(acc, count, acc_num);

    if(index == -1 || acc[index]->pin != pin)
    {
        printf("Invalid Account Number or PIN!!\n");
        return;
    }

    printf("\nLogin Successful!!\n");
    do
    {
        printf("\n=========================================\n");
        printf("             ATM SERVICES\n");
        printf("=========================================\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Logout\n");
        printf("Enter Operation: ");
        scanf("%d", &op);

        switch(op)
        {
            case 1:
                printf("Available Balance: %.2f\n", acc[index]->acc_bal);
                break;
            case 2:
                printf("Enter Amount to Deposit: ");
                scanf("%f", &amount);
                if(amount > 0)
                {
                    acc[index]->acc_bal += amount;
                    printf("Amount Deposited Successfully!!\n");
                    printf("Updated Balance: %.2f\n", acc[index]->acc_bal);
                }
                else
                    printf("Invalid Amount!!\n");
                break;
            case 3:
                printf("Enter Amount to Withdraw: ");
                scanf("%f", &amount);
                if(amount <= 0)
                    printf("Invalid Amount!!\n");
                else if(amount > acc[index]->acc_bal)
                    printf("Insufficient Balance!!\n");
                else
                {
                    acc[index]->acc_bal -= amount;
                    printf("Amount Withdrawn Successfully!!\n");
                    printf("Remaining Balance: %.2f\n", acc[index]->acc_bal);
                }
                break;
            case 4:
                printf("Logged Out Successfully!!\n");
                break;
            default:
                printf("Invalid Operation\n");
        }
    } while(op != 4);
}
