#include <stdio.h>
#include <string.h>
#include <time.h>
#include<ctype.h>
#include<stdlib.h>
#define SIZE 200
typedef struct
{
    char acc_no[100]; // to store acc number+password
    char acc_name[100];
    char password[100];
    char acc_num[50];       // to store only account number
    char new_password[100]; // to store new password for modification
} Account;

typedef struct
{
    int bal;
    char b1[1000];
    int add_bal;
} Balance;

typedef struct
{
    char acc_no[100];
    int credit;
    int debit;
} Transfer;

FILE *file;
FILE *temp1;
char str[SIZE];
Account create_account(Account A);
void all_transactions(Account *acc);
int password_check(char *password);
Account login(Account A);
void delete_account(Account A);
void concatenate(Account acc);
Account Account_NO(Account A);
void delete(Account *A);
int check_name(Account *A);
void deposit(Account acc);
void transfer(Account A, Balance B);
Balance balance(Account acc, Balance B);
int modify_acc(Account *A);
int transfer_debit(Account A, Balance B, Transfer T);
void transfer_credit(Account A, Balance B, Transfer T);
void withdraw(Account acc);
int main()
{
    Account acc;
    int choice = 0;
    while (1)
    {
        printf("Welcome to the Bank Management System\n");
        printf("Enter your choice:\n");
        printf("1. Create a new account\n");
        printf("2. LOGIN\n");
        if (scanf("%d", &choice) != 1)
        {
            // Clear invalid input
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        if (choice == 1)
        {
            acc = create_account(acc);
            login(acc);
            break;
        }
        else if (choice == 2)
        {
            login(acc);
            break;
        }
        else
        {
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void concatenate(Account acc)
{
    file = fopen("password.txt", "a+");
    strcat(acc.password, acc.acc_no);
    fprintf(file, "%s", acc.password);
    fclose(file);
}
void delete_account(Account A)
{
    file = fopen("password.txt", "r");
    char line[200];

    if (file == NULL)
    {
        printf("Cannot open file.\n");
        return;
    }

    fgets(line, sizeof(line), file);
    //     fclose(file);
    // char s[100]= A.acc_no;
    int len = strlen(A.password);
    //     // Check if "hello" is in the line
    char *pos = strstr(line, A.password);
    if (pos != NULL)
    {
        printf("Deleting account...\n");

        // Remove "hello" (5 letters)
        memmove(pos, pos + len, strlen(pos + len) + 1);

        // Write updated line back to the file
        file = fopen("password.txt", "w");
        if (file == NULL)
        {
            printf("Cannot open file for writing.\n");
            return;
        }
        fputs(line, file);
        fclose(file);

        //  printf("Deleted successfully\n");
    }
    // else
    // {
    //     printf("Account not found\n");
    // }
}
Account Account_NO(Account A)
{
    file = fopen("password.txt", "r+");
    int exists, i = 1000;
    do
    {
        exists = 0;
        rewind(file);
        sprintf(A.acc_no, "%d", i);
        sprintf(A.acc_num, "%d", i); // Store only account number

        while (fgets(str, sizeof(str), file) != NULL)
        {
            if (strstr(str, A.acc_no) != NULL)
            {
                exists = 1;
                i++;
                break;
            }
        }
    } while (exists);
    fclose(file);
    return A;
}
int check_name(Account *A)
{
    int i=0;
  
    
    while(A->acc_name[i] != '\0')
    {
        if( (A->acc_name[i]>='A' && A->acc_name[i]<='Z') ||( A->acc_name[i]>='a' && A->acc_name[i]<='z') || (A->acc_name[i]==' ' ) && strlen(A->acc_name)<=32)
        {
            i++;
           
        }
        else
        {
            return 0; 
        }
        
    }
    return 1;
}
Account create_account(Account A)
{
    printf("Enter account holder name (MAX 32 CHARACTERS):  ");
    scanf(" %[^\n]", A.acc_name);
    
   
    
    int name = check_name(&A);
    if(name == 0)
    {
        printf("Enter valid name!!\n");
        A = create_account(A);
    }
    else{
    printf("Enter password :MINIMUM OF 8 CHARACTERS & CONTAINING 1 UPPERCASE LETTER, 1 LOWERCASE LETTER and 1 SPECIAL CHARACTER \n");
    scanf("%s", A.password);

    // Check if password meets criteria
    while (!password_check(A.password)) {
        printf("Enter password :MINIMUM OF 8 CHARACTERS & CONTAINING 1 UPPERCASE LETTER, 1 LOWERCASE LETTER and 1 SPECIAL CHARACTER \n");
        scanf("%s", A.password);
    }

    // Generate account number before writing to file
    A = Account_NO(A);

    file = fopen("customer_details.txt", "a+");
    if (file == NULL)
    {
        printf("Error opening customer_details.txt\n");
        return A;
    }

    // Write all details in one line (name, password, account number)
    fprintf(file, "%-10s    %-20s    %-20s\n", A.acc_num, A.acc_name, A.password);
    fclose(file);

    printf("\nACCOUNT CREATED SUCCESSFULLY\n");
    printf("ACCOUNT NUMBER : %s\n", A.acc_num);

    concatenate(A);
    return A;
}
}

void delete(Account *A)
{
    file = fopen("password.txt", "r");
    char line[200];
    // char line1[200];
    if (file == NULL)
    {
        printf("Cannot open file.\n");
        return;
    }

    fgets(line, sizeof(line), file);
    rewind(file);
    // printf("%s\n", line);

    //     fclose(file);
    // char s[100]= A.acc_no;
    // printf("%s\n", A->password);
    int len = strlen(A->password);
    //     // Check if "hello" is in the line
    char *pos = strstr(line, A->password);
    // printf("pos: %s\n", pos);
    if (pos != NULL) // Check if the position is valid
    {

        // printf("Deleting account...\n");

        // Remove "hello" (5 letters)
        memmove(pos, pos + len, strlen(pos + len) + 1);

        // Write updated line back to the file
        file = fopen("password.txt", "w");
        if (file == NULL)
        {
            printf("Cannot open file for writing.\n");
            return;
        }
        fputs(line, file);
        //  rewind(file);
        fclose(file);

        //  printf("Deleted successfully\n");
    }
    else
    {
        printf("Account not found\n");
        fclose(file);
    }

}
int password_check(char *password)
{
    int upper = 0, lower = 0, number = 0, special = 0;
    int length = strlen(password);

    if (length < 8)
    {
        printf("Password must be at least 8 characters long \n");
        return 0; // Password too short
    }
    if(length >16)
    {
        printf("Password must be at most 16 characters long \n");
        return 0; // Password too long
    }

    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
            upper = 1;
        if (islower(password[i]))
            lower = 1;
        if (isdigit(password[i]))
            number = 1;
        if (ispunct(password[i]))
            special = 1;
    }
    if(upper == 0 || lower == 0 || number == 0 || special == 0)
    {
        printf("Password must include at least one of each of the following: Uppercase letter, Lowercase letter, Number, and Special character.\n");
        return 0;
    }
    return upper && lower && number && special;
}
int modify_acc(Account *A)
{
    // printf("%s\n", A->password);
    char line[200];
    file = fopen("password.txt", "a");
    char current_password[100];
    char acc_num[100];
    printf("Enter account number to modify: ");
    scanf("%s", acc_num);

    if (strcmp(acc_num, A->acc_no) != 0)
    {
        printf("Account number does not match. Cannot modify account.\n");
        if (file)
            fclose(file);
        return 0;
    }
    printf("Enter new password: ");
    scanf("%s", A->new_password);
    strcat(A->new_password, A->acc_no); 
    int result;
    result=password_check(A->new_password);// Concatenate new password with account number
    // printf("hello");

    if (result)
    {
        fprintf(file, "%s", A->new_password);
        fclose(file);
    }
    else
    {
        printf("Error opening password.txt for appending.\n");
    }
    if(result == 0)
    {
        printf("Password does not meet criteria. Please try again.\n");
        return 0;
    }else{
    delete(A);
    strcpy(A->password, A->new_password);
    printf("%s", A->password); // Delete the old account entry
    }
    fclose(file);
    

    
}



void deposit(Account acc)
{
    fscanf(file, "%s", str);
    time_t timeinfo = time(NULL);
    struct tm *cur_time = localtime(&timeinfo);
    FILE *temp = fopen("temp.txt", "w");
    file = fopen("bal.txt", "r");
    temp1 = fopen("transactions.txt", "a");
    if (temp == NULL)
    {
        printf("Error creating temporary file.\n");
        return;
    }

    Balance B;
    int current_balance = 0;
    int found = 0;

    printf("Enter amount to deposit: ");
    scanf("%d", &B.add_bal);

    if (B.add_bal <= 0)
    {
        printf("Invalid amount. Please enter a positive number.\n");
        if (file)
            fclose(file);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    if (file == NULL)
    {
        fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp1, "Account number: %s\t is credited with rs%d \t info: Money deposited at the bank/atm\t Final Balance: %d\n", acc.acc_num, B.add_bal, B.add_bal);
        fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp, "Account: %s Balance: %d\n", acc.acc_num, B.add_bal);

        printf("Successfully deposited %d\n", B.add_bal);
        printf("New balance: %d\n", B.add_bal);
        fclose(temp);
        rename("temp.txt", "bal.txt");
        return;
    }

    // Read existing file and update the balance
    while (fgets(str, sizeof(str), file) != NULL)
    {
        if (strstr(str, acc.acc_num) != NULL && strstr(str, "Account:") != NULL)
        {
            found = 1;
            char *p = strstr(str, "Balance:");
            if (p != NULL)
            {
                char *num = strchr(p, ':');
                if (num != NULL)
                {
                    current_balance =atoi(num + 1);
                }
            }
            current_balance += B.add_bal;
            fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
            fprintf(temp, "Account: %s Balance: %d\n", acc.acc_num, current_balance);
            fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
            fprintf(temp1, "Account number: %s\t is credited with rs%d \t info: Money deposited at the bank/atm\t Final Balance: %d\n", acc.acc_num, B.add_bal, current_balance);
        }
        else
        {
            fprintf(temp, "%s", str);
        }
    }

    // If account not found, add new entry
     if (!found)
    {
        fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp, "Account: %s Balance: %d\n", acc.acc_num, B.add_bal);
        current_balance = B.add_bal;
        fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp1, "Account number: %s\t is credited with rs%d \t info: Money deposited at the bank/atm\t Final Balance: %d\n", acc.acc_num, B.add_bal, current_balance);
    }

    fclose(file);
    fclose(temp);
     remove("bal.txt");
    rename("temp.txt", "bal.txt");
    fclose(temp1);

    // Replace original file with updated file
   

    printf("Successfully deposited: %d\n", B.add_bal);
    printf("New balance: %d\n", current_balance);
}

Balance balance(Account acc, Balance B)
{
    file = fopen("bal.txt", "r");
    // if (file == NULL)
    // {
    //     printf("No balance file found. Balance: 0\n");
    //     B.bal = 0;
    //     return B;
    // }

    char b[SIZE] = "Balance:";
    int value = 0;
    int found = 0;
    B.bal = 0;
    while (fgets(str, sizeof(str), file) != NULL)
    {
        if (strstr(str, acc.acc_num) != NULL)
        {
            char *p = strstr(str, b);
            if (p != NULL)
            {
                char *num = strchr(p, ':');
                if (num != NULL)
                {
                    value = atoi(num + 1);
                    B.bal = value;
                    //  printf("Account: %s\n", acc.acc_no);
                    printf("Current Balance: %d\n", value);
                    found = 1;
                    return B;
                }
            }
        }
    }

    if (!found)
    {
        // printf("Account: %s\n", acc.acc_no);
        printf("Current Balance: 0\n");
    }

    fclose(file);
}

int transfer_debit(Account A, Balance B, Transfer T)
{
    time_t timeinfo = time(NULL);
    struct tm *cur_time = localtime(&timeinfo);
    FILE *temp = fopen("temp.txt", "w");
    file = fopen("bal.txt", "r");
    temp1 = fopen("transactions.txt", "a+");
    
    if (file == NULL)
    {
        printf("No balance file found. Please deposit money first.\n");
        if (temp)
            fclose(temp);
        remove("temp.txt");
        return 0; 
    }

    if (temp == NULL)
    {
        printf("Error creating temporary file.\n");
        fclose(file);
        return 0; 
    }

    int current_balance = 0;
    int found = 0;
    int transfer_successful = 0; // Flag to track if transfer was successful

    if (T.credit <= 0)
    {
        printf("Invalid amount. Please enter a positive number.\n");
        fclose(file);
        fclose(temp);
        remove("temp.txt");
        return 0; 
    }

    // Read existing file and update the balance
    while (fgets(str, sizeof(str), file) != NULL)
    {
        if (strstr(str, A.acc_num) != NULL && strstr(str, "Account:") != NULL)
        {
            found = 1;
            char *p = strstr(str, "Balance:");
            if (p != NULL)
            {
                char *num = strchr(p, ':');
                if (num != NULL)
                {
                    current_balance = atoi(num + 1);
                }
            }

            if (T.credit > current_balance)
            {
                printf("Insufficient funds. Cannot withdraw %d from balance %d\n",
                       T.credit, current_balance);
                fprintf(temp, "%s", str); // Keep original balance
                transfer_successful = 0; // Mark as failed
            }
            else
            {
                current_balance -= T.credit;
                fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
                fprintf(temp, "Account: %s Balance: %d\n", A.acc_num, current_balance);
                fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
                fprintf(temp1, "Account number: %s\t is debited with %drs\t *info: Money sent to Account no: %s \t Final Balance: %d\n", A.acc_num, T.credit, T.acc_no, current_balance);
                transfer_successful = 1; // Mark as successful
            }
        }
        else
        {
            fprintf(temp, "%s", str);
        }
    }

    if (!found)
    {
        printf("Account not found or no balance available.\n");
        transfer_successful = 0;
    }

    fclose(file);
    fclose(temp);
    fclose(temp1);
    
    if (found && transfer_successful)
    {
        // Replace original file with updated file only if transfer was successful
        remove("bal.txt");
        rename("temp.txt", "bal.txt");
        return 1; // Return success
    }
    else
    {
        remove("temp.txt");
        return 0; // Return failure
    }
}
void transfer_credit(Account A, Balance B, Transfer T)
{
    time_t timeinfo = time(NULL);
    struct tm *cur_time = localtime(&timeinfo);
    FILE *temp = fopen("temp.txt", "w");
    file = fopen("bal.txt", "r");
    temp1 = fopen("transactions.txt", "a+");

    if (temp == NULL)
    {
        printf("Error creating temporary file.\n");
        return;
    }

    //  Balance B;
    int current_balance = 0;
    int found = 0;


    if (T.credit <= 0)
    {
        printf("Invalid amount. Please enter a positive number.\n");
        if (file)
            fclose(file);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    // If balance file doesn't exist, create it
    if (file == NULL)
    {
        fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp, "Account: %s Balance: %d\n", T.acc_no, T.credit);
        printf("Successfully deposited to %d\n", T.acc_no);
        //   printf("New balance: %d\n", T.credit);
        fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp1, "Account number %s\t is credited with %drs\t *info: Money received from Account no: %s \t Final Balanace: %d\n", T.acc_no, T.credit, A.acc_num, current_balance);

        fclose(temp);
        fclose(temp1);
        rename("temp.txt", "bal.txt");
        return;
    }

   
    while (fgets(str, sizeof(str), file) != NULL)
    {
        if (strstr(str, T.acc_no) != NULL && strstr(str, "Account:") != NULL)
        {
            found = 1;
            char *p = strstr(str, "Balance:");
            if (p != NULL)
            {
                char *num = strchr(p, ':');
                if (num != NULL)
                {
                    current_balance = atoi(num + 1);
                }
            }
            current_balance += T.credit;
            fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
            fprintf(temp, "Account: %s Balance: %d\n", T.acc_no, current_balance);
            fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
            fprintf(temp1, "Account number: %s\t is credited with %drs\t info: Money received from Account no: %s \t Final Balanace: %d\n", T.acc_no, T.credit, A.acc_num, current_balance);
        }
        else
        {
            fprintf(temp, "%s", str);
        }
    }

    // If account not found, add new entry
    if (!found)
    {
        fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp, "Account: %s Balance: %d\n", T.acc_no, T.credit);
        fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
        fprintf(temp1, "Account number %s\t is credited with %drs\t info: Money received from Account no: %s \t Final Balanace: %d\n", T.acc_no, T.credit, A.acc_num, T.credit);

        current_balance = T.credit;
    }

    fclose(file);
    fclose(temp);
       remove("bal.txt");
    rename("temp.txt", "bal.txt");
    fclose(temp1);

    // Replace original file with updated file
 
    
    printf("Successfully deposited  rs%d\n", T.credit);
    //  printf("New balance: %d\n", current_balance);
}
void transfer(Account A, Balance B)
{
    Transfer T;
    printf("Enter the account number to transfer money to: ");
    scanf("%s", T.acc_no);
    if (strlen(T.acc_no) < 4)
    {
        printf("Account number should be of 4 digits.\n");
        return;
    }
    file = fopen("password.txt", "r");
    fgets(str, sizeof(str), file);

    if (strstr(str, T.acc_no) == NULL)
    {
        printf("Account not found.\n");
        fclose(file);
        return;
    }
    if(strcmp(A.acc_num, T.acc_no) == 0)
    {
        printf("You cannot transfer money to your own account.\n");
        fclose(file);
        return;
    }

    printf("Account found.\n");
    B = balance(A, B);
    printf("Enter the amount to transfer: ");
    scanf("%d", &T.credit);
    (int)T.credit;

    if ((int)B.bal <= 0)
    {
        printf("Insufficient funds, please add funds to your account.\n");
        fclose(file);
        return;
    }
    fclose(file);

    // Only proceed with credit if debit was successful
    if (transfer_debit(A, B, T) == 1)
    {
        transfer_credit(A, B, T);
        printf("Transfer successful.\n");
    }
    else
    {
        printf("Transfer failed.\n");
    }
}
void withdraw(Account acc)
{
    time_t timeinfo = time(NULL);
    struct tm *cur_time = localtime(&timeinfo);
    FILE *temp = fopen("temp.txt", "w");
    file = fopen("bal.txt", "r");
    temp1 = fopen("transactions.txt", "a+");
    if (file == NULL)
    {
        printf("No balance file found. Please deposit money first.\n");
        if (temp)
            fclose(temp);
        remove("temp.txt");
        return;
    }

    if (temp == NULL)
    {
        printf("Error creating temporary file.\n");
        fclose(file);
        return;
    }

    int current_balance = 0;
    int found = 0;
    int withdraw_amount;

    printf("Enter amount to withdraw: ");
    scanf("%d", &withdraw_amount);

    if (withdraw_amount <= 0)
    {
        printf("Invalid amount. Please enter a positive number.\n");
        fclose(file);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    // Read existing file and update the balance
    while (fgets(str, sizeof(str), file) != NULL)
    {
        if (strstr(str, acc.acc_num) != NULL && strstr(str, "Account:") != NULL)
        {
            found = 1;
            char *p = strstr(str, "Balance:");
            if (p != NULL)
            {
                char *num = strchr(p, ':');
                if (num != NULL)
                {
                    current_balance = atoi(num + 1);
                }
            }

            if (withdraw_amount > current_balance)
            {
                printf("Insufficient funds. Cannot withdraw %d from balance %d\n",
                       withdraw_amount, current_balance);

                fprintf(temp, "%s", str); // Keep original balance
            }
            else
            {
                current_balance -= withdraw_amount;
                fprintf(temp, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
                fprintf(temp, "Account: %s Balance: %d\n", acc.acc_num, current_balance);
                printf("Successfully withdrawn %d\n", withdraw_amount);
                printf("Remaining balance: %d\n", current_balance);
                fprintf(temp1, "%d/%d/%d %d:%d ", cur_time->tm_mday, cur_time->tm_mon + 1, cur_time->tm_year + 1900, cur_time->tm_hour, cur_time->tm_min);
                fprintf(temp1, "Account number: %s\t is debited with rs%d \t\t   info: Money withdrawn from the bank/atm\t Final Balance: %d\n", acc.acc_num, withdraw_amount, current_balance);
            }
        }
        else
        {
            fprintf(temp, "%s", str);
        }
    }

    if (!found)
    {
        printf("Account not found or no balance available.\n");
    }

    fclose(file);
    fclose(temp);
    remove("bal.txt");
    rename("temp.txt", "bal.txt");
    fclose(temp1);
}


void monthly_report(Account *acc)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    FILE *log = fopen("transactions.txt", "r");
    FILE *report = fopen("report.txt", "w");
    if (!log || !report)
    {
        printf("No transaction log found or cannot open report.txt.\n");
        if (log)
            fclose(log);
        if (report)
            fclose(report);
        return;
    }
    int found = 0;

    fprintf(report, "Monthly Report for Account Number %s for the Month/Year %02d/%04d\n", acc->acc_num, t->tm_mon + 1, t->tm_year + 1900);
    fprintf(report, "-------------------------------------------------------------\n");
    fprintf(report, "\t\tDetails\n");
    fprintf(report, "-------------------------------------------------------------\n");
    char accno[SIZE];
    snprintf(accno, sizeof(accno), "Account number: %s", acc->acc_num);
    while (fgets(str, sizeof(str), log))
    {
        if (strstr(str, accno) != NULL)
        {
            fprintf(report, "%s", str);
            found = 1;
        }
    }
    fprintf(report, "-------------------------------------------------------------\n");
    // remove("report.txt");
    fclose(log);
    fclose(report);
    // Display the report
    report = fopen("report.txt", "r");
    if (report)
    {
        while (fgets(str, sizeof(str), report))
        {
            printf("%s", str);
        }
        fclose(report);
    }
    if (!found)
    {
        printf("No transactions found for this account.\n");
    }
}
void all_transactions(Account *acc)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    FILE *log = fopen("transactions.txt", "r");

    if (!log)
    {
        printf("No transaction log found.\n");
        return;
    }
    int found = 0;

    printf("All Transactions for Account Number %s\n", acc->acc_num);

    char accno[SIZE];
    snprintf(accno, sizeof(accno), "Account number: %s", acc->acc_num);
    while (fgets(str, sizeof(str), log))
    {
        if (strstr(str, accno) != NULL)
        {
            printf("%s", str);
            found = 1;
        }
    }

    // remove("report.txt");
    fclose(log);

    // Display the report

    if (!found)
    {
        printf("No transactions found for this account.\n");
    }
}

void menu(Account A)
{

    int result;
    printf("\nPlease select one of the options:\n");
    printf("1.Check Balance\n");
    printf("2.Transfer money\n");
    printf("3.Deposit money\n");
    printf("4.Withdraw money\n");
    printf("5.Delete account\n");
    printf("6.Modify your account\n");
    printf("7.Monthly Report (Previous Month)\n");
    printf("8.All Transactions\n");
    printf("To log out enter 9\n");
    float choice;
    scanf("%f", &choice);
    Balance B;
    switch ((int)choice)
    {
    case 1:
        B = balance(A, B);
        break;
    case 2:
        transfer(A, B);
        break;
    case 3:
        deposit(A);
        break;
    case 4:
        withdraw(A);
        break;
    case 5:
        printf("Are you sure you want to delete your account? (1 for Yes, 0 for No): ");
        float confirm;
        scanf("%f", &confirm);
        if ((int)confirm == 1)
        {
            delete_account(A);
            printf("Account deleted successfully.\n");
            main();
        }
        else
        {
            printf("Account deletion cancelled.\n");
            break;
        }
        return;
    case 6:
        result = modify_acc(&A);
        if (result != 0)
        {
            printf("Account modified successfully.\n");
            printf("Please login again to continue.\n");
            login(A);
        }
        else
        {
            printf("Account modification failed.\n");
            printf("Please try again.\n");
            menu(A);
        }
        break;
    case 7:
        monthly_report(&A);
        break;
    case 8:
        all_transactions(&A);
        break;
    case 9:
        printf("logging out...\n");
        main();
        return;
    default:
        printf("Enter proper choice!!\n");
        break;
    }
    menu(A);
}
Account login(Account A)
{

    file = fopen("password.txt", "r");
    if (!file)
    {
        printf("No accounts found. Please create an account first.\n");
        return A;
    }
    int success = 0;
    while (!success)
    {
        printf("Enter account number:\n");
        scanf("%s", A.acc_no);
        if (strlen(A.acc_no) != 4)
        {
            printf("Account number must be 4 digits. Please try again.\n");
            continue;
        }
        strcpy(A.acc_num, A.acc_no);
        printf("Enter password:\n");
        scanf("%s", A.password);
        //  char acc_check[200];
        // strcpy(acc_check, A.acc_no);
        strcat(A.password, A.acc_no);
        rewind(file);
        int found = 0;
        while (fgets(str, sizeof(str), file) != NULL)
        {
            if (strstr(str, A.password))
            {
                printf("\nLOGIN SUCCESSFUL\n");
                menu(A);
                found = 1;
                success = 1;
                break;
            }
        }
        if (!found)
        {
            printf("\nLOGIN FAILED, TRY AGAIN!\n");
            printf("1.Create Account\n");
            printf("2.Login\n");
            
            float choice;
            scanf("%f", &choice);
            switch ((int)choice)
            {
            case 1:
                A = create_account(A);
                deposit(A);
                A = login(A);
                break;
            case 2:
                A = login(A);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
            }
        }
    }
    fclose(file);
    return A;
}
