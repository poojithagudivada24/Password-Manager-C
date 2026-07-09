#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "password.h"
#include <time.h>
#include <conio.h>
//===========================================
//Function:addPassword
//Purpose:adds passwords to file
//===========================================
void addPassword()
{
    FILE *fptr;

    Account acc;

    time_t now;
    struct tm *currentTime;

    char date[20];
    char timeString[20];

    fptr = fopen("passwords.txt", "a");

    if(fptr == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    printf("Enter Website: ");
    scanf("%s", acc.website);

    printf("Enter Username: ");
    scanf("%s", acc.username);
    if(accountExists(acc.website, acc.username))
{
    int choice;

    printf("\n⚠ Account already exists!\n");
    printf("1. Save Anyway\n");
    printf("2. Cancel\n");

    printf("Enter Choice: ");
    scanf("%d",&choice);

    if(choice == 2)
    {
        fclose(fptr);
        printf("\nOperation Cancelled!\n");
        return;
    }
}

    printf("Enter Password: ");
    inputPassword(acc.password);
    printf("\n");

    checkStrength(acc.password);

    encrypt(acc.password);

    now = time(NULL);
    currentTime = localtime(&now);

    sprintf(date,"%02d-%02d-%04d",
            currentTime->tm_mday,
            currentTime->tm_mon + 1,
            currentTime->tm_year + 1900);

    sprintf(timeString,"%02d:%02d",
            currentTime->tm_hour,
            currentTime->tm_min);

    fprintf(fptr,"Website: %s\n",acc.website);
    fprintf(fptr,"Username: %s\n",acc.username);
    fprintf(fptr,"Password: %s\n",acc.password);
    fprintf(fptr,"Date: %s\n",date);
    fprintf(fptr,"Time: %s\n",timeString);
    fprintf(fptr,"\n");

    fclose(fptr);

    printf("\nPassword Saved Successfully!\n");
}
//==================================================
//Function: viewPasswords()
//Purpose: to view passwords either hiiden or visible
//=====================================================
void viewPasswords()
{
    FILE *fptr;

    char website[100];
    char username[100];
    char password[100];
    char actualPassword[100];
    char date[100];
    char timeLine[100];
    char blank[100];

    int choice;

    printf("\n1. Show Passwords\n");
    printf("2. Hide Passwords\n");
    printf("Enter choice: ");
    scanf("%d",&choice);

    fptr = fopen("passwords.txt","r");

    if(fptr == NULL)
    {
        printf("\nNo passwords found!\n");
        return;
    }

    printf("\n========== SAVED PASSWORDS ==========\n\n");

    while(fgets(website,sizeof(website),fptr))
    {
        fgets(username,sizeof(username),fptr);
        fgets(password,sizeof(password),fptr);
        fgets(date,sizeof(date),fptr);
        fgets(timeLine,sizeof(timeLine),fptr);
        fgets(blank,sizeof(blank),fptr);

        sscanf(password,"Password: %s",actualPassword);

        decrypt(actualPassword);

        printf("%s",website);
        printf("%s",username);

        if(choice == 1)
        {
            printf("Password: %s\n",actualPassword);
        }
        else
        {
            printf("Password: ");
            hidePassword(actualPassword);
        }

        printf("%s",date);
        printf("%s",timeLine);

        printf("---------------------------------\n");
    }

    fclose(fptr);
}
//====================================================
//Function: searchPassword()
//Purpose: To search password using website and username
//========================================================
void searchPassword()
{
    FILE *fptr;

    char website[100], username[100], password[100];
    char date[100], timeLine[100], blank[100];
    char actualPassword[100];
    char search[50];

    int found = 0;

    fptr = fopen("passwords.txt", "r");

    if(fptr == NULL)
    {
        printf("No passwords saved!\n");
        return;
    }

    printf("Enter website name: ");
    scanf("%s", search);

    while(fgets(website,sizeof(website),fptr))
    {
        fgets(username,sizeof(username),fptr);
        fgets(password,sizeof(password),fptr);
        fgets(date,sizeof(date),fptr);
        fgets(timeLine,sizeof(timeLine),fptr);
        fgets(blank,sizeof(blank),fptr);

        char storedWebsite[50];

        sscanf(website, "Website: %s", storedWebsite);

        if(strcmp(storedWebsite, search) == 0)
        {
            sscanf(password,"Password: %s",actualPassword);

            decrypt(actualPassword);

            printf("\nWebsite : %s",website);
            printf("%s",username);
            printf("Password: %s\n",actualPassword);
            printf("%s",date);
            printf("%s",timeLine);

            found = 1;
        }
    }

    if(!found)
        printf("\nWebsite not found!\n");

    fclose(fptr);
}
//=======================================================
//Function: deletePassword()
//Purpose: To delete passwords using website and username
//========================================================
void deletePassword()
{
    FILE *fptr, *temp;

    char website[100], username[100], password[100];
    char date[100], timeLine[100], blank[100];

    char searchWebsite[50], searchUsername[50];
    char storedWebsite[50], storedUsername[50];

    char confirm;

    int found = 0;

    fptr = fopen("passwords.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fptr == NULL)
    {
        printf("No passwords saved!\n");
        return;
    }

    printf("Enter Website: ");
    scanf("%s", searchWebsite);

    printf("Enter Username: ");
    scanf("%s", searchUsername);

    while (fgets(website, sizeof(website), fptr))
    {
        fgets(username, sizeof(username), fptr);
        fgets(password, sizeof(password), fptr);
        fgets(date, sizeof(date), fptr);
        fgets(timeLine, sizeof(timeLine), fptr);
        fgets(blank, sizeof(blank), fptr);

        sscanf(website, "Website: %s", storedWebsite);
        sscanf(username, "Username: %s", storedUsername);

       if (strcmp(storedWebsite, searchWebsite) == 0 &&
    strcmp(storedUsername, searchUsername) == 0)
{
    found = 1;

    printf("\nAccount Found!\n");
            printf("%s", website);
            printf("%s", username);

            printf("\nAre you sure you want to delete this account? (Y/N): ");
            scanf(" %c", &confirm);

            if (confirm == 'Y' || confirm == 'y')
            {
            
                continue;   // Skip writing this record to temp.txt
            }
            else
            {
                printf("\nDeletion Cancelled!\n");
            }
        }

        // Copy record to temp.txt
        fprintf(temp, "%s", website);
        fprintf(temp, "%s", username);
        fprintf(temp, "%s", password);
        fprintf(temp, "%s", date);
        fprintf(temp, "%s", timeLine);
        fprintf(temp, "\n");
    }

    fclose(fptr);
    fclose(temp);

    remove("passwords.txt");
    rename("temp.txt", "passwords.txt");

    if (found)
        printf("\nPassword Deleted Successfully!\n");
    else
        printf("\nAccount not found!\n");
}
//To edit passwords
void editPassword()
{
    FILE *fptr,*temp;

    char website[100],username[100],password[100];
    char date[100],timeLine[100],blank[100];

    char searchWebsite[50],searchUsername[50];

    char newUsername[100];
    char newPassword[100];

    int found = 0;

    fptr = fopen("passwords.txt","r");
    temp = fopen("temp.txt","w");

    if(fptr == NULL)
    {
        printf("No passwords saved!\n");
        return;
    }

    printf("Enter website: ");
    scanf("%s",searchWebsite);

    printf("Enter username: ");
    scanf("%s",searchUsername);

    while(fgets(website,sizeof(website),fptr))
    {
        fgets(username,sizeof(username),fptr);
        fgets(password,sizeof(password),fptr);
        fgets(date,sizeof(date),fptr);
        fgets(timeLine,sizeof(timeLine),fptr);
        fgets(blank,sizeof(blank),fptr);

        if(strstr(website,searchWebsite)!=NULL &&
           strstr(username,searchUsername)!=NULL)
        {
            found = 1;

            printf("\nAccount Found!\n");

            printf("Enter new username: ");
            scanf("%s",newUsername);

            printf("Enter new password: ");
            inputPassword(newPassword);
            printf("\n");

            checkStrength(newPassword);

            encrypt(newPassword);

            time_t now = time(NULL);
            struct tm *currentTime = localtime(&now);

            char newDate[20];
            char newTime[20];

            sprintf(newDate,"%02d-%02d-%04d",
                    currentTime->tm_mday,
                    currentTime->tm_mon+1,
                    currentTime->tm_year+1900);

            sprintf(newTime,"%02d:%02d",
                    currentTime->tm_hour,
                    currentTime->tm_min);

            fprintf(temp,"%s",website);
            fprintf(temp,"Username: %s\n",newUsername);
            fprintf(temp,"Password: %s\n",newPassword);
            fprintf(temp,"Date: %s\n",newDate);
            fprintf(temp,"Time: %s\n",newTime);
            fprintf(temp,"\n");
        }
        else
        {
            fprintf(temp,"%s",website);
            fprintf(temp,"%s",username);
            fprintf(temp,"%s",password);
            fprintf(temp,"%s",date);
            fprintf(temp,"%s",timeLine);
            fprintf(temp,"\n");
        }
    }

    fclose(fptr);
    fclose(temp);

    remove("passwords.txt");
    rename("temp.txt","passwords.txt");

    if(found)
        printf("\nPassword Updated Successfully!\n");
    else
        printf("\nAccount not found!\n");
}
//=======================================
//Function: checkStrength()
//Purpose: Checks strength of password and says if 
//         it is strong or medium or weak
//========================================
void checkStrength(char password[])
{
    int upper=0, lower=0, digit=0, special=0;

    for(int i=0; password[i]!='\0'; i++)
    {
        if(password[i]>='A' && password[i]<='Z')
            upper++;

        else if(password[i]>='a' && password[i]<='z')
            lower++;

        else if(password[i]>='0' && password[i]<='9')
            digit++;

        else
            special++;
    }

    if(strlen(password)>=8 &&
       upper && lower && digit && special)
        printf("[STRONG] Strong Password\n");


    else if(strlen(password)>=6 &&
            lower && digit)
        
        printf("[MEDIUM] Medium Password\n");


    else
        
        printf("[WEAK] Weak Password\n");

}
//===========================================
//Function: generatePassword()
//Purpose: Generates random password
//         and saves if want
//===========================================
void generatePassword()
{
    char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char lower[] = "abcdefghijklmnopqrstuvwxyz";
    char digit[] = "0123456789";
    char special[] = "@#$%&*!";

    char all[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "@#$%&*!";

    char password[50];
    char website[50];
    char username[50];

    int length;
    int choice;

    printf("Enter password length (8-20): ");
    scanf("%d", &length);

    if(length < 8 || length > 20)
    {
        printf("Invalid Password Length!\n");
        return;
    }

    // Guaranteed characters
    password[0] = upper[rand() % strlen(upper)];
    password[1] = lower[rand() % strlen(lower)];
    password[2] = digit[rand() % strlen(digit)];
    password[3] = special[rand() % strlen(special)];

    // Fill remaining characters randomly
    for(int i = 4; i < length; i++)
    {
        password[i] = all[rand() % strlen(all)];
    }

    // End the string
    password[length] = '\0';
    shufflePassword(password, length);

    printf("\nGenerated Password: %s\n", password);

    printf("\nDo you want to save this password?\n");
    printf("1. Yes\n");
    printf("2. No\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        FILE *fptr;

        fptr = fopen("passwords.txt", "a");

        if(fptr == NULL)
        {
            printf("Unable to open file!\n");
            return;
        }

        printf("Enter Website: ");
        scanf("%s", website);

        printf("Enter Username: ");
        scanf("%s", username);

        time_t now;
struct tm *currentTime;

char date[20];
char timeString[20];

/* Encrypt password before saving */
encrypt(password);

/* Get current date and time */
now = time(NULL);
currentTime = localtime(&now);

sprintf(date, "%02d-%02d-%04d",
        currentTime->tm_mday,
        currentTime->tm_mon + 1,
        currentTime->tm_year + 1900);

sprintf(timeString, "%02d:%02d",
        currentTime->tm_hour,
        currentTime->tm_min);

        /* Save to file */
        fprintf(fptr, "Website: %s\n", website);
        fprintf(fptr, "Username: %s\n", username);
        fprintf(fptr, "Password: %s\n", password);
        fprintf(fptr, "Date: %s\n", date);
        fprintf(fptr, "Time: %s\n", timeString);
        fprintf(fptr, "\n");

        printf("\nPassword Saved Successfully!\n");
    }
    else
    {
        printf("\nPassword not saved.\n");
    }
}
void shufflePassword(char password[], int length)
{
 // Randomly shuffles the generated password
// using the Fisher-Yates Shuffle Algorithm.   
    int i;

    for(i = length - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}
// =============================================
// Function : encrypt()
// Purpose  : Encrypts a password using a simple
//            Caesar cipher (+3 shift).
// =============================================
void encrypt(char password[])
{
    for(int i = 0; password[i] != '\0'; i++)
    {
        if(password[i] >= 'A' && password[i] <= 'Z')
        {
            password[i] = ((password[i] - 'A' + 3) % 26) + 'A';
        }

        else if(password[i] >= 'a' && password[i] <= 'z')
        {
            password[i] = ((password[i] - 'a' + 3) % 26) + 'a';
        }

        else if(password[i] >= '0' && password[i] <= '9')
        {
            password[i] = ((password[i] - '0' + 3) % 10) + '0';
        }

        // Special characters remain unchanged
    }
}
// =============================================
// Function : decrypt()
// Purpose  : Decrypts an encrypted password.
// =============================================
void decrypt(char password[])
{
    for(int i = 0; password[i] != '\0'; i++)
    {
        if(password[i] >= 'A' && password[i] <= 'Z')
        {
            password[i] = ((password[i] - 'A' - 3 + 26) % 26) + 'A';
        }

        else if(password[i] >= 'a' && password[i] <= 'z')
        {
            password[i] = ((password[i] - 'a' - 3 + 26) % 26) + 'a';
        }

        else if(password[i] >= '0' && password[i] <= '9')
        {
            password[i] = ((password[i] - '0' - 3 + 10) % 10) + '0';
        }

        // Special characters stay unchanged
    }
}
// =============================================
// Function : inputPassword()
// Purpose  : Accepts password input while
//            displaying '*' characters.
// =============================================
void inputPassword(char password[])
{
    int i = 0;
    char ch;

    while(1)
    {
        ch = getch();

        if(ch == 13)   // Enter key
            break;

        if(ch == 8)    // Backspace
        {
            if(i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else
        {

            if (i < 49)
            {
                password[i++] = ch;
            printf("*");
            }
        }
    }

    password[i] = '\0';
}
//========================================
//Function: hidePassword()
//Purpose: Prints * while typing password
//========================================
void hidePassword(char password[])
{
    int i;

    for(i = 0; password[i] != '\0'; i++)
    {
        printf("*");
    }

    printf("\n");
}
//=======================================
//Function: countPasswords()
//Purpose: Counts no of passwords saved
//=======================================
int countPasswords()
{
    FILE *fptr;

    char website[100];
    char username[100];
    char password[100];
    char date[100];
    char timeLine[100];
    char blank[100];

    int count = 0;

    fptr = fopen("passwords.txt","r");

    if(fptr == NULL)
        return 0;

    while(fgets(website,sizeof(website),fptr))
    {
        fgets(username,sizeof(username),fptr);
        fgets(password,sizeof(password),fptr);
        fgets(date,sizeof(date),fptr);
        fgets(timeLine,sizeof(timeLine),fptr);
        fgets(blank,sizeof(blank),fptr);

        count++;
    }

    fclose(fptr);

    return count;
}
//======================================
//Function: accountExists()
//Purpose: Checks whether accounts exists or not
//======================================
int accountExists(char websiteName[], char userName[])
{
    FILE *fptr;

    char website[100];
    char username[100];
    char password[100];
    char date[100];
    char timeLine[100];
    char blank[100];

    char storedWebsite[100];
    char storedUsername[100];

    fptr = fopen("passwords.txt","r");

    if(fptr == NULL)
        return 0;

    while(fgets(website,sizeof(website),fptr))
    {
        fgets(username,sizeof(username),fptr);
        fgets(password,sizeof(password),fptr);
        fgets(date,sizeof(date),fptr);
        fgets(timeLine,sizeof(timeLine),fptr);
        fgets(blank,sizeof(blank),fptr);

        sscanf(website,"Website: %s",storedWebsite);
        sscanf(username,"Username: %s",storedUsername);

        if(strcmp(storedWebsite,websiteName)==0 &&
           strcmp(storedUsername,userName)==0)
        {
            fclose(fptr);
            return 1;
        }
    }

    fclose(fptr);

    return 0;
}
// =============================================
// Function : getPasswordStrength()
// Purpose  : Returns:
//            3 -> Strong
//            2 -> Medium
//            1 -> Weak
// =============================================
int getPasswordStrength(char password[])
{
    int upper = 0, lower = 0, digit = 0, special = 0;

    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
            upper++;

        else if (password[i] >= 'a' && password[i] <= 'z')
            lower++;

        else if (password[i] >= '0' && password[i] <= '9')
            digit++;

        else
            special++;
    }

    if (strlen(password) >= 8 &&
        upper && lower && digit && special)
        return 3;   // Strong

    else if (strlen(password) >= 6 &&
             lower && digit)
        return 2;   // Medium

    else
        return 1;   // Weak
}
// =============================================
// Function : showDashboard()
// Purpose  : Displays password statistics
// =============================================
void showDashboard()
{
    FILE *fptr;

    char website[100];
    char username[100];
    char password[100];
    char date[100];
    char timeString[100];
    char emptyLine[100];

    char actualPassword[100];

    int total = 0;
    int strong = 0;
    int medium = 0;
    int weak = 0;

    fptr = fopen("passwords.txt", "r");

    if(fptr == NULL)
    {
        printf("No passwords saved yet.\n");
        printf("========================================\n");
        return;
    }

    while(fgets(website,sizeof(website),fptr))
    {
        fgets(username,sizeof(username),fptr);
        fgets(password,sizeof(password),fptr);
        fgets(date,sizeof(date),fptr);
        fgets(timeString,sizeof(timeString),fptr);
        fgets(emptyLine,sizeof(emptyLine),fptr);

        sscanf(password,"Password: %s",actualPassword);

        decrypt(actualPassword);

        total++;

        switch(getPasswordStrength(actualPassword))
        {
            case 3:
                strong++;
                break;

            case 2:
                medium++;
                break;

            default:
                weak++;
        }
    }

    fclose(fptr);
    printf("===================================\n");
    printf("DASHBOARD\n");
    printf("====================================\n");
    printf("Total Accounts      : %d\n\n", total);
    printf("Strong Passwords    : %d\n", strong);
    printf("Medium Passwords    : %d\n", medium);
    printf("Weak Passwords      : %d\n", weak);

    printf("========================================\n");
}
// =============================================
// Function : backupPasswords()
// Purpose  : Creates a backup of passwords.txt
// =============================================
void backupPasswords()
{
    FILE *source, *backup;

    char character;

    source = fopen("passwords.txt", "r");

    if(source == NULL)
    {
        printf("No passwords found to backup!\n");
        return;
    }

    backup = fopen("backup.txt", "w");
    if(backup == NULL)
{
    printf("Unable to create backup file!\n");
    fclose(source);
    return;
}

    while((character = fgetc(source)) != EOF)
    {
        fputc(character, backup);
    }

    fclose(source);
    fclose(backup);

    printf("\n===================================\n");
    printf("Backup Created Successfully!\n");
    printf("File Name : backup.txt\n");
    printf("===================================\n");
}
// =============================================
// Function : verifyMasterPassword()
// Purpose  : Verifies the master password before
//            allowing secure operations.
// =============================================
int verifyMasterPassword()
{
    char password[50];
    char masterPassword[50];

    getMasterPassword(masterPassword);

    printf("\n========== MASTER PASSWORD ==========\n");

    printf("Enter Master Password: ");
    inputPassword(password);
    printf("\n");

    if(strcmp(password, masterPassword) == 0)
    {
        printf("\nAccess Granted!\n");
        return 1;
    }

    printf("\nIncorrect Master Password!\n");
    printf("Returning to Main Menu...\n");
return 0;
    return 0;
}
// =============================================
// Function : getMasterPassword()
// Purpose  : Reads the master password from
//            credentials.txt
// =============================================
void getMasterPassword(char masterPassword[])
{
    FILE *fptr;

    char loginPassword[50];

    fptr = fopen("credentials.txt", "r");

    if(fptr == NULL)
    {
        printf("Credentials file not found!\n");
        return;
    }

    fscanf(fptr, "LoginPassword: %s\n", loginPassword);
    fscanf(fptr, "MasterPassword: %s", masterPassword);

    fclose(fptr);
}