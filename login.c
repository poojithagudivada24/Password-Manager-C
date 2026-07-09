#include <stdio.h>
#include <string.h>

#include "login.h"
#include "password.h"

// =============================================
// Function : getLoginPassword()
// Purpose  : Reads the login password from
//            credentials.txt
// =============================================
void getLoginPassword(char loginPassword[])
{
    FILE *fptr;
    char masterPassword[50];

    fptr = fopen("credentials.txt", "r");

    if (fptr == NULL)
    {
        printf("Error: credentials.txt not found!\n");
        return;
    }

    fscanf(fptr, "LoginPassword: %s\n", loginPassword);
    fscanf(fptr, "MasterPassword: %s", masterPassword);

    fclose(fptr);
}

// =============================================
// Function : login()
// Purpose  : Authenticates the user before
//            accessing the Password Manager
// =============================================
int login()
{
    char enteredPassword[50];
    char storedPassword[50];

    getLoginPassword(storedPassword);

    printf("\n========== LOGIN ==========\n");

    printf("Enter Login Password: ");
    inputPassword(enteredPassword);
    printf("\n");

    if (strcmp(enteredPassword, storedPassword) == 0)
    {
        printf("\nLogin Successful!\n");
        return 1;
    }

    printf("\nWrong Password!\n");
    return 0;
}