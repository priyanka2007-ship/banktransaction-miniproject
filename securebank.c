// Secure Bank Manager
// Mini Project using C Programming
// Developed by Priyanka

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Client
{
    int id;
    char name[25];
    char type[15];
    long int phone;
    float amount;
};

FILE *fp;

void title();
int adminLogin();

void addClient();
void viewClients();
void searchClient();
void updateMoney();
void removeClient();
void accountCount();

int main()
{
    int option;

    // login checking
    if(adminLogin() == 0)
    {
        printf("\nAccess Denied\n");
        return 0;
    }

    while(1)
    {
        title();

        printf("\n1. Add Client");
        printf("\n2. View Clients");
        printf("\n3. Search Client");
        printf("\n4. Deposit or Withdraw");
        printf("\n5. Remove Client");
        printf("\n6. Account Summary");
        printf("\n7. Exit");

        printf("\n\nChoose Option : ");
        scanf("%d",&option);

        switch(option)
        {
            case 1:
                addClient();
                break;

            case 2:
                viewClients();
                break;

            case 3:
                searchClient();
                break;

            case 4:
                updateMoney();
                break;

            case 5:
                removeClient();
                break;

            case 6:
                accountCount();
                break;

            case 7:
                printf("\nProgram Closed\n");
                exit(0);

            default:
                printf("\nInvalid Option\n");
        }
    }

    return 0;
}

// heading function
void title()
{
    printf("\n\n==================================");
    printf("\n      SECURE BANK MANAGER");
    printf("\n==================================\n");
}

// admin login function
int adminLogin()
{
    char user[20];
    char pass[20];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Username : ");
    scanf("%s",user);

    printf("Password : ");
    scanf("%s",pass);

    // checking login details
    if(strcmp(user,"priyanka")==0 &&
       strcmp(pass,"priya2026")==0)
    {
        return 1;
    }

    return 0;
}

// adding new client details
void addClient()
{
    struct Client c;

    fp = fopen("clientrecords.dat","ab");

    if(fp == NULL)
    {
        printf("\nFile Opening Error\n");
        return;
    }

    printf("\nEnter Client ID : ");
    scanf("%d",&c.id);

    printf("Enter Client Name : ");
    scanf("%s",c.name);

    printf("Enter Account Type : ");
    scanf("%s",c.type);

    printf("Enter Phone Number : ");
    scanf("%ld",&c.phone);

    printf("Enter Initial Amount : ");
    scanf("%f",&c.amount);

    fwrite(&c,sizeof(c),1,fp);

    fclose(fp);

    printf("\nClient Added Successfully\n");
}

// displaying all client records
void viewClients()
{
    struct Client c;

    fp = fopen("clientrecords.dat","rb");

    if(fp == NULL)
    {
        printf("\nNo Data Found\n");
        return;
    }

    printf("\n====================================================");
    printf("\nID\tNAME\tTYPE\tPHONE\t\tAMOUNT");
    printf("\n====================================================\n");

    while(fread(&c,sizeof(c),1,fp))
    {
        printf("%d\t%s\t%s\t%ld\t%.2f\n",
               c.id,
               c.name,
               c.type,
               c.phone,
               c.amount);
    }

    fclose(fp);
}

// searching client details
void searchClient()
{
    struct Client c;

    int id;
    int found = 0;

    fp = fopen("clientrecords.dat","rb");

    if(fp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Client ID : ");
    scanf("%d",&id);

    while(fread(&c,sizeof(c),1,fp))
    {
        if(c.id == id)
        {
            printf("\nClient Record Found\n");

            printf("\nClient ID      : %d",c.id);
            printf("\nClient Name    : %s",c.name);
            printf("\nAccount Type   : %s",c.type);
            printf("\nPhone Number   : %ld",c.phone);
            printf("\nBalance Amount : %.2f\n",c.amount);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nClient Not Found\n");
    }

    fclose(fp);
}

// deposit and withdraw function
void updateMoney()
{
    struct Client c;

    FILE *temp;

    int id;
    int found = 0;

    float cash;

    fp = fopen("clientrecords.dat","rb");
    temp = fopen("temp.dat","wb");

    if(fp == NULL || temp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Client ID : ");
    scanf("%d",&id);

    while(fread(&c,sizeof(c),1,fp))
    {
        if(c.id == id)
        {
            found = 1;

            printf("\nCurrent Amount : %.2f",c.amount);

            printf("\nEnter Amount");
            printf("\n(+ value = Deposit)");
            printf("\n(- value = Withdraw)");
            printf("\nAmount : ");
            scanf("%f",&cash);

            // checking balance
            if(c.amount + cash < 0)
            {
                printf("\nNot Enough Balance\n");
            }
            else
            {
                c.amount = c.amount + cash;

                printf("\nUpdated Amount : %.2f\n",c.amount);
            }
        }

        fwrite(&c,sizeof(c),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("clientrecords.dat");
    rename("temp.dat","clientrecords.dat");

    if(found == 0)
    {
        printf("\nClient ID Not Found\n");
    }
}

// deleting client record
void removeClient()
{
    struct Client c;

    FILE *temp;

    int id;
    int found = 0;

    fp = fopen("clientrecords.dat","rb");
    temp = fopen("temp.dat","wb");

    if(fp == NULL || temp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Client ID to Remove : ");
    scanf("%d",&id);

    while(fread(&c,sizeof(c),1,fp))
    {
        if(c.id == id)
        {
            found = 1;
        }
        else
        {
            fwrite(&c,sizeof(c),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("clientrecords.dat");
    rename("temp.dat","clientrecords.dat");

    if(found == 1)
    {
        printf("\nClient Removed Successfully\n");
    }
    else
    {
        printf("\nClient Not Found\n");
    }
}

// total account summary
void accountCount()
{
    struct Client c;

    int total = 0;
    float sum = 0;

    fp = fopen("clientrecords.dat","rb");

    if(fp == NULL)
    {
        printf("\nNo Records Available\n");
        return;
    }

    while(fread(&c,sizeof(c),1,fp))
    {
        total++;
        sum += c.amount;
    }

    fclose(fp);

    printf("\n========== ACCOUNT SUMMARY ==========");

    printf("\nTotal Clients : %d",total);
    printf("\nTotal Balance : %.2f\n",sum);
}