#ifndef PASSWORD_H
#define PASSWORD_H
typedef struct
{
    char website[50];
    char username[50];
    char password[50];
} Account;

void addPassword();
void viewPasswords();
void searchPassword();
void deletePassword();
void editPassword();
void checkStrength(char password[]);
void generatePassword();
void shufflePassword(char password[], int length);
void encrypt(char password[]);
void decrypt(char password[]);
void inputPassword(char password[]);
void hidePassword(char password[]);
int countPasswords();
int accountExists(char websiteName[], char userName[]);
int getPasswordStrength(char password[]);
void showDashboard();
void backupPasswords();
int verifyMasterPassword();
void getMasterPassword(char masterPassword[]);

#endif