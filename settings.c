#include <stdio.h>
#include <string.h>

#include "settings.h"
#include "password.h"
/* =============================================
 Function : readCredentials()
 Purpose  : Reads login and master passwords
           from credentials.txt
 =============================================*/

void readCredentials(char loginPassword[], char masterPassword[])
{
    FILE *fptr = fopen("credentials.txt", "r");

    if (fptr == NULL)
    {
        printf("Error opening credentials file!\n");
        return;
    }

    fscanf(fptr, "LoginPassword: %s\n", loginPassword);
    fscanf(fptr, "MasterPassword: %s", masterPassword);

    fclose(fptr);
}
//=========================================
//Function: writeCredentials()
//Purpose: prints passwords to 
//         credentials.txt after changing
//==========================================
void writeCredentials(char loginPassword[], char masterPassword[])
{
    FILE *fptr = fopen("credentials.txt", "w");

    if (fptr == NULL)
    {
        printf("Error opening credentials file!\n");
        return;
    }

    fprintf(fptr, "LoginPassword: %s\n", loginPassword);
    fprintf(fptr, "MasterPassword: %s\n", masterPassword);

    fclose(fptr);
}

void settingsMenu()
{
    int choice;

    do
    {
        printf("================================\n");
        printf("SETTINGS\n");
        printf("================================\n");
        printf("1. Change Login Password\n");
        printf("2. Change Master Password\n");
        printf("3. Back\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                changeLoginPassword();
                break;

            case 2:
                changeMasterPassword();
                break;

            case 3:
            printf("\nReturning to Main Menu...\n");
            return;

            default:
                printf("Invalid Choice!\n");
        }

    }while(1);
}
//==========================================
//Function: changeLoginPassword()
//Purpose: Changes the login password 
//         after verifying current one
//==========================================

void changeLoginPassword()
{
    char storedLoginPassword[50];
    char storedMasterPassword[50];

    char currentPassword[50];
    char newPassword[50];

    readCredentials(storedLoginPassword, storedMasterPassword);

    printf("\nEnter Current Login Password: ");
    inputPassword(currentPassword);
    printf("\n");

    if(strcmp(currentPassword, storedLoginPassword) != 0)
    {
        printf("Incorrect Current Password!\n");
        return;
    }

    printf("Enter New Login Password: ");
    inputPassword(newPassword);
    printf("\n");

    strcpy(storedLoginPassword, newPassword);

    writeCredentials(storedLoginPassword, storedMasterPassword);

    printf("\n✓ Login Password Updated Successfully!\n");
}
// =============================================
// Function : changeMasterPassword()
// Purpose  : Updates the master password
//            after verifying the current one.
// =============================================
void changeMasterPassword()
{
    char storedLoginPassword[50];
    char storedMasterPassword[50];

    char currentPassword[50];
    char newPassword[50];
    readCredentials(storedLoginPassword, storedMasterPassword);

    printf("\nEnter Current Master Password: ");
    inputPassword(currentPassword);
    printf("\n");

    if(strcmp(currentPassword, storedMasterPassword) != 0)
    {
        printf("Incorrect Current Master Password!\n");
        return;
    }

    printf("Enter New Master Password: ");
    inputPassword(newPassword);
    printf("\n");

    strcpy(storedMasterPassword, newPassword);

    writeCredentials(storedLoginPassword, storedMasterPassword);

    printf("\nMaster Password Updated Successfully!\n");
}