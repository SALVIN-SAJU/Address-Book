#ifndef CONTACT_H
#define CONTACT_H
 
#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);

int searchContact(AddressBook *addressBook,int  contact_index[]);//it return count value;
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
//sorting
void name_sort(AddressBook *addressBook);
void phone_sort(AddressBook *addressBook);
void email_sort(AddressBook *addressBook);
///////
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
void saveAndExit(AddressBook *addressBook);

// validation prototypes
void is_validate_name(char *name_str);
void is_validate_phone(char *phone_str,AddressBook *addressBook);
void is_validate_email(char *email_str,AddressBook *addressBook);

//sub validation prototypes(actual validation operation)
int name_validate(char *name_str);
int phone_validate(char *phone_str,AddressBook *addressBook);
int email_validate(char *email_str,AddressBook *addressBook);

#endif
