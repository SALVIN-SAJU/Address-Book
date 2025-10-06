# Address Book Project

A simple **C program** to manage contacts. This project allows you to create, search, edit, delete, and list contacts, and stores them in a CSV file for persistence.

---

## Features

- Create a new contact (name, phone number, email)
- Search contacts by name, phone, or email
- Edit contact details
- Delete contacts
- List all contacts sorted by name, phone number, or email
- Save contacts to `contacts.csv` and load them automatically on program start

---

## Project Structure

| File | Description |
|------|-------------|
| `main.c` | Main program file with menu logic |
| `contact.c` | Functions for contact management |
| `contact.h` | Contact structure and function prototypes |
| `file.c` | File handling (saving/loading contacts) |
| `file.h` | File function prototypes |
| `contacts.csv` | Sample contact data |

---

## Usage

1] Follow the menu options:

  1: Create a new contact

  2: Search for a contact

  3: Edit a contact

  4: Delete a contact

  5: List all contacts

  6: Save and Exit

2] Enter valid details as prompted:

  Name: alphabets and spaces only

  Phone: 10 digits, unique

  Email: lowercase letters, unique, contains @ and .

 ## Author

Salvin Saju
## How to Compile and Run

1. Open a terminal and navigate to the project folder.
2. Compile the program using `gcc`:

```bash
gcc *.c
./a.out





