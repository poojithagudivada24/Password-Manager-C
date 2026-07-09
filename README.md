# 🔐 Password Manager in C

A console-based **Password Manager** developed in **C** that helps users securely store and manage their account credentials. The application provides authentication, password management, password generation, encryption, backup, and dashboard features using file handling and modular programming.

---

# ✨ Features

* 🔑 Login Authentication
* 🔒 Master Password Protection
* ➕ Add New Password
* 👀 View Saved Passwords (Show/Hide)
* 🔍 Search Password by Website
* ✏️ Edit Existing Password
* 🗑️ Delete Password with Confirmation
* 🎲 Random Password Generator
* 💪 Password Strength Checker
* 🔐 Password Encryption & Decryption
* 📊 Dashboard (Total, Strong, Medium & Weak Password Statistics)
* 💾 Backup Password Database
* ⚙️ Settings

  * Change Login Password
  * Change Master Password

---

# 🛠️ Technologies Used

* C Programming
* File Handling
* Structures
* Functions
* Header Files
* Modular Programming
* Standard C Libraries

---

# 📂 Project Structure

```text
PasswordManager/
│
├── main.c
├── login.c
├── password.c
├── settings.c
│
├── login.h
├── password.h
├── settings.h
│
├── credentials.txt
├── passwords.txt
├── backup.txt
│
└── README.md
```

---

# ▶️ How to Compile

Using GCC:

```bash
gcc main.c login.c password.c settings.c -o manager
```

Run the program:

**Windows**

```bash
manager.exe
```

**Linux/macOS**

```bash
./manager
```

---

# 📖 Features Explained

### Login Authentication

Users must enter the correct login password before accessing the application.

### Master Password

Sensitive operations such as viewing passwords require an additional master password.

### Password Encryption

Passwords are encrypted before being stored and decrypted only when displayed.

### Password Generator

Generates strong random passwords containing uppercase letters, lowercase letters, digits, and special characters.

### Dashboard

Displays:

* Total Accounts
* Strong Passwords
* Medium Passwords
* Weak Passwords

### Backup

Creates a backup of the password database in a separate file.

---

# 📸 Sample Menu

```text
1. Add Password
2. View Passwords
3. Search Password
4. Delete Password
5. Edit Password
6. Generate Password
7. Backup Passwords
8. Settings
9. Exit
```

---

# 🚀 Future Improvements

* Stronger encryption algorithm
* Password confirmation while adding/editing
* Export passwords to CSV
* Search by username
* Sort accounts alphabetically
* Cross-platform hidden password input
* Graphical User Interface (GUI)
* Database support (SQLite/MySQL)

---

# 👩‍💻 Author

**Poojitha Gudivada**

Developed as a C programming project to practice:

* File Handling
* Structures
* Modular Programming
* User Authentication
* Password Management
* Console Application Development

---

# 📄 License

This project is intended for educational and learning purposes.
