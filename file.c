#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)  {
  FILE *fptr=fopen("contacts.csv","w");

  if (fptr == NULL) {
    printf("Error opening file for writing ❌\n");
    return;
}
  fprintf(fptr,"%d\n",addressBook->contactCount);
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

  }
  
  printf("Contacts saved Successfully ✅\n");
  fclose(fptr);
  
}

//loading contacts from file to struct
void loadContactsFromFile(AddressBook *addressBook) {
    FILE * fptr = fopen("contacts.csv","r");// reading file to struct
    if(fptr == NULL)
    {
      printf("No contacts file found ❌\n");
        return;
    }

    int num;
    fscanf(fptr,"%d\n",&num);
    addressBook->contactCount=num;//stores the value from file(stores contact count)to contactCount at structure
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(fptr);
}
