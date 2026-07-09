#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "login.h"
#include "password.h"
#include "settings.h"

int main()
{
    int choice;

    // Initialize random number generator
    srand(time(NULL));

    // User Login
    if (!login())
    {
        return 0;
    }

    do
    {
    
     printf("\n=========================================\n");
        printf("         PASSWORD MANAGER v1.1\n");
        printf("=========================================\n");
        // Display dashboard
        showDashboard();

        printf("1. Add Password\n");
        printf("2. View Passwords\n");
        printf("3. Search Password\n");
        printf("4. Delete Password\n");
        printf("5. Edit Password\n");
        printf("6. Generate Password\n");
        printf("7. Backup Passwords\n");
        printf("8. Settings\n");
        printf("9. Exit\n");
        printf("=========================================\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addPassword();
                break;

            case 2:
                if (verifyMasterPassword())
                    viewPasswords();
                else
                    printf("\nReturning to Main Menu...\n");
                break;

            case 3:
                searchPassword();
                break;

            case 4:
                deletePassword();
                break;

            case 5:
                editPassword();
                break;

            case 6:
                generatePassword();
                break;

            case 7:
                backupPasswords();
                break;

            case 8:
                settingsMenu();
                break;

            case 9:
                printf("\nThank you for using Password Manager!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 9);

    return 0;
}