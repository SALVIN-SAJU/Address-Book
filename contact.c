#include <stdio.h>
#include<string.h>
#include<ctype.h>
#include <stdlib.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

//listing of sorted contacts
void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    printf("\n---- Sort Menu ----\n");
    int choice;
    printf("1.Sort by name\n2.Sort by phone no.\n3.Sort by Email id\n4.Exit\n");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
        name_sort(addressBook);
        break;

        case 2:
        phone_sort(addressBook);
        break;

        case 3:
        email_sort(addressBook);
        break;

        case 4:
        return ;

        default :
        printf("\nInvalid sort selection ❌\n");

    }
    printf("\n---- Sorted View of Contacts ----\n");
    printf("%-5s %-20s %-15s %-30s\n", "No.", "Name", "Phone", "Email");
    printf("-------------------------------------------------------------------------------\n");
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %-30s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    printf("-------------------------------------------------------------------------------\n");

}

//name sort
void name_sort(AddressBook *addressBook)
{
    int n= addressBook->contactCount;
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }
    
}
//phone sort
void phone_sort(AddressBook *addressBook)
{
    int n= addressBook->contactCount;
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }
    
}
//email sort
void email_sort(AddressBook *addressBook)
{
    int n= addressBook->contactCount;
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }
    
}



void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   //populateAddressBook(addressBook);//will usein future
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

//saving and exiting
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file(go to file.c for saving and comes back here for exiting)
    exit(EXIT_SUCCESS); // Exit the program
}

//contact creation
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name_str[30];
    char phone_str[11];
    char email_str[30];
    
    is_validate_name(name_str);
    strcpy(addressBook->contacts[addressBook->contactCount].name , name_str);
    printf("\nname created succesfuly!\n");

    is_validate_phone(phone_str, addressBook);
     strcpy(addressBook->contacts[addressBook->contactCount].phone , phone_str);
     printf("\nPhone number created succesfuly!\n");

     is_validate_email(email_str,addressBook);
     strcpy(addressBook->contacts[addressBook->contactCount].email , email_str);
     printf("Email id created succesfuly!\n");
     printf("\n------ Contact Created Successfully ✅------\n");

      addressBook->contactCount++;


}

 //sub validation of name
 int name_validate(char * name_str)
 {
    for(int i=0;i<strlen(name_str);i++)
        {
            if(!isalpha(name_str[i]) && name_str[i]!=' ')
            {
                
               return 0;
            }
        }
        return 1;
 }
   
// main validation of name
void is_validate_name(char * name_str)
{
    int valid;
    do
    {
        valid=1;
        printf("\nEnter the name : ");;
        scanf(" %[^\n]" ,name_str);
        valid=name_validate(name_str);
        if(!valid)
        {
            printf("Invalid name! Only alphabets and spaces allowed.❌\n");

        }
    }
    while (!valid);
}

//sub validation of phone
int phone_validate(char * phone_str, AddressBook *addressbook)
{
    if(strlen(phone_str) == 10)
        {
            
            for(int i=0;i<strlen(phone_str);i++)
            {
                
                if(!isdigit(phone_str[i]))
                {
                    printf("Invalid: Your phone should be Digit only !..❌\n");
                    return 0;
                }
            }
            //to check uniqe phone number
             // 🔎 Check uniqueness
        for(int i=0; i< addressbook->contactCount; i++)
        {
            if(strcmp(addressbook->contacts[i].phone, phone_str) == 0)
            {
                printf("Error: Phone number already exists for %s!\n", addressbook->contacts[i].name);
                return 0;
            }
        }

        //if true return 1
            return 1;
        }
        else if ((strlen(phone_str)>10))
        {
            
            printf("Error: Your Entered phone number have more than 10 digits\n");
            return 0;
        }
        else if ((strlen(phone_str)<10))
        {
            
            printf("Error: Your Entered phone number have less than 10 digits\n");
            return 0;
        }
        

}

// main validation of phone
void is_validate_phone(char * phone_str,AddressBook *addressbook)
{
    int valid;
    do{
        
        printf("\nEnter the phone number : ");
        scanf(" %[^\n]",phone_str);
        valid = phone_validate(phone_str,addressbook);
        if(valid !=0)
        {
            break;
        }
    }
    while(!valid);
}

///sub validation of email
int email_validate(char *email_str, AddressBook*addressbook)
{
    //make sure email didnt contain any upper case
    int i=0;
    while (email_str[i]!= '\0')
    {
        if(!islower(email_str[i])&& isalpha(email_str[i]))
        {
            printf("Invalid Email ID : should be small letters only! ❌\n");
            return 0;//invalid
        } 
        i++;
    }
    
    char *at = strchr(email_str, '@');
    char *dot = strrchr(email_str, '.'); // last dot

        // must contain both '@' and '.'
        if (!at || !dot || at > dot) 
        {
            printf("Error: Invalid Email! Must contain '@' and '.' in correct order. ❌\n");
            return 0;
        }

        // check at least one char before @
        if (at == email_str || !isalnum(*(at - 1))) 
        {
            
            printf("Error: Invalid Email! Character before @ must be alphanumeric.❌\n");
            return 0;
        }

        // check at least one char before dot
        if (dot == email_str || !isalnum(*(dot - 1))) 
        {
            
            printf("Error: Invalid Email! Character before '.' must be alphanumeric.❌\n");
            return 0;
        }
		//dont allow if email has captial letters

         // 🔎 Check uniqueness of email id
        for(int i=0; i<addressbook->contactCount; i++)
        {
            if(strcmp(addressbook->contacts[i].email, email_str) == 0)
            {
                printf("Error: Email ID already exists for %s ! ❌\n", addressbook->contacts[i].name);
                return 0;
            }
        }
        return 1;
}

// main validation of Email id
void  is_validate_email(char *email_str,AddressBook *addressbook)
{
    int valid;
    int i=0,small=1;
    do{
        printf("\nEnter the Email id: ");
          scanf(" %s", email_str);
		 
		  
          	valid=email_validate(email_str,addressbook);
		  
         	 if(valid!=0)//means valid equals to 1 only breaks
          	{
            	break;
          	}
        
		

    }
    while(!valid);
}


//search contacts
int searchContact(AddressBook *addressBook,int contact_index[]) 
{
    /* Define the logic for search */
    int c;
    char search_name[20];
    char search_phone[20];
    char search_email[20];
    int j=0;
   // int contact_index[50];
    int found=0;
    int count=0;
    printf("\n---------------------\n");
    printf("----: Search Menu :----\n");
    printf("1. Search by name\n2. Search by Phone no.\n3. Search by Email id\n4. Exit\n");
    printf("Enter your Choice : ");
    scanf("%d",&c);
    switch(c)
    {
        case 1://if user enter 1
        printf("Enter a name : ");
        scanf(" %[^\n]",search_name);
        printf("\n-------------------------------------------------------------------------------\n");
        printf("%-5s %-23s %-15s %-30s\n", "Sl.No.", "Name", "Phone", "Email");
        printf("-------------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
           char *ret= strcasestr(addressBook->contacts[i].name,search_name);
            
           if(ret != NULL)//same name found , then ret returns 0
           {
                contact_index[j]=i;
                j++;
                //here j is concidered as my slno(i+1 as index value)
                printf("%-5d %-23s %-15s %-30s\n",j ,addressBook->contacts[i].name, addressBook->contacts[i].phone ,
                     addressBook->contacts[i].email);
                
                found=1;
                count++;
           }
        }
        printf("-------------------------------------------------------------------------------\n");
        
        break;
        


    //if user enter 2(phone.no)
        case 2:
        printf("Enter the phone number to search : ");
        scanf(" %s",search_phone);
        printf("\n-------------------------------------------------------------------------------\n");
        printf("%-5s %-23s %-15s %-30s\n", "Sl.No.", "Name", "Phone", "Email");
        printf("-------------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
           if(strcmp(search_phone,addressBook->contacts[i].phone)==0)
           {
                contact_index[j]=i;
                j++;
            printf("%-5d %-23s %-15s %-30s\n",j ,addressBook->contacts[i].name, addressBook->contacts[i].phone ,addressBook->contacts[i].email);
                found=1;
                count++;
           }
        }
        printf("-------------------------------------------------------------------------------\n");
        
        break;

        //search by email(is user enter 3)
        case 3:
        printf("Enter the Email id to search: ");
        scanf(" %s",search_email);
        printf("\n-------------------------------------------------------------------------------\n");
        printf("%-5s %-23s %-15s %-30s\n", "Sl.No.", "Name", "Phone", "Email");
        printf("-------------------------------------------------------------------------------\n");
         for(int i=0;i<addressBook->contactCount;i++)
         {
           if(strcmp(search_email,addressBook->contacts[i].email)==0)
           {
                contact_index[j]=i;
                j++;
           
                printf("%-5d %-23s %-15s %-30s\n",j ,addressBook->contacts[i].name, addressBook->contacts[i].phone ,
                     addressBook->contacts[i].email);
                found=1;
                count++;
           }
        }
       printf("-------------------------------------------------------------------------------\n");
        
        break;
        
        //exit(if user enter 4)
        case 4:
        return 0;

        default :
        printf("\nYou Entered Wrong choice! ❌\n");

    }
     if(!found)
     printf("\nContact not found ❌\n");
     return count;
            
}

//editing of contacts
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    char new_name[20];
    char new_phone[20];
    char new_email[20];
    int contact_index[100];
    int sl_no;
   int matches  =  searchContact(addressBook, contact_index);///here matches same as count(function returns count)

   
   printf("----: Edit Menu :----\n");
   int choice;
   printf("1. Edit Name\n2. Edit Phone Number\n3. Edit Email\n4. Exit\n");
   scanf(" %d",&choice);
//operation based on choice


switch(choice)
{   // 1.edit name ,
    case 1:


    do{
    
    printf("Enter New name : ");
    scanf(" %[^\n]",new_name);
    int ret = name_validate(new_name);
    if(ret!=0)
    {
        if(matches>1)
        {
            printf("Multiple matches found! Enter the number of the contact to edit (slno.: 1-%d)..: ", matches);
            scanf(" %d",&sl_no);
            int select= contact_index[sl_no - 1];
            strcpy(addressBook->contacts[select].name ,new_name);
             
        }
        else{
            strcpy(addressBook->contacts[contact_index[0]].name ,new_name);
            
        }
         printf("Name updated successfully ✅\n");
         break;
        
    }
    else{
        printf("Invalid name! Only alphabets and spaces allowed.❌\n");
    }
    }
    while(1);
    break;

    //case2 if user enterd phone number to edit;
    case 2:
     do{
    
    printf("Enter New phone number : ");
    scanf(" %[^\n]",new_phone);
    int ret = phone_validate(new_phone,addressBook);
    if(ret!=0)
    {
        if(matches>1)
        {
            printf("Multiple matches found! Enter the number of the contact to edit (1-%d)..: ", matches);
            scanf(" %d",&sl_no);
            int select= contact_index[sl_no - 1];
            strcpy(addressBook->contacts[select].phone ,new_phone);
            
        }
        else{
            strcpy(addressBook->contacts[contact_index[0]].phone ,new_phone);
            
        }
         printf("phone Number updated successfully ✅\n");
         break;
    }
    else{
        printf("Invalid phone number!... Try Again.❌\n");
    }
    }
    while(1);
    break;


    //Case 3 if user entered email for edit
    case 3:
    do{
    
    printf("Enter New Email id : ");
    scanf(" %[^\n]",new_email);
    int ret = email_validate(new_email,addressBook);
    if(ret!=0)
    {
        if(matches>1)
        {
            printf("Multiple matches found! Enter the number of the contact to edit (1-%d)..: ", matches);
            scanf(" %d",&sl_no);
            int select= contact_index[sl_no - 1];
            strcpy(addressBook->contacts[select].email ,new_email);
            
        }
        else{
            strcpy(addressBook->contacts[contact_index[0]].email ,new_email);
            
        }
         printf("Email id updated successfully ✅\n");
         break;
    }
    else{
        printf("Invalid Email!... Try Again.❌\n");
    }
    }
    while(1);
    break;

///if user entered 4, exit the menu;
    case 4:
    return ;

    default :
    printf("You Entered Wrong choice for Edit ! ❌\n");

}
}

//deleting of contacts
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int contact_index[100];
    int sl_no;
    if(addressBook->contactCount>0)
    {
         int matches = searchContact(addressBook, contact_index);//search contacts return the total number of matched contacts

        if(matches>1)
        {
            printf("Multiple matches found! Enter the number of the contact to delete(sl.no: 1-%d)..: ", matches);
            scanf(" %d",&sl_no);
            //selected contains the index value of the selected contact slno.

            printf("\n---------------------------------------------------\n");
            printf("Contact to be deleted:\n");
            printf("Name : %s\n", addressBook->contacts[contact_index[sl_no-1]].name);
            printf("Phone: %s\n", addressBook->contacts[contact_index[sl_no-1]].phone);
            printf("Email: %s\n", addressBook->contacts[contact_index[sl_no-1]].email);
            printf("---------------------------------------------------\n");

            char conf;
          printf("Are you sure you want to delete this contact? (y/n): ");

            scanf(" %c",&conf);

            if(conf== 'y'|| conf == 'Y')
            {
                int selected = contact_index[sl_no-1];
                for(int i=selected;i<addressBook->contactCount-1 ;i++)
                {
                    strcpy(addressBook->contacts[i].name , addressBook->contacts[i+1].name);
                    strcpy(addressBook->contacts[i].phone , addressBook->contacts[i+1].phone);
                    strcpy(addressBook->contacts[i].email , addressBook->contacts[i+1].email);
                }
                addressBook->contactCount--;
                printf("Contact Deleted Successfully ✅");
            }
            else
            {
                return ;
            }

        }
        else if(matches==1)
        {
             char conf;
            printf("Are you sure you want to delete this contact? (y/n): ");
            scanf(" %c",&conf);
            
            if(conf== 'y'|| conf == 'Y')
            {
            for(int i=contact_index[0];i<(addressBook->contactCount)-1;i++)
            {
                strcpy(addressBook->contacts[i].name , addressBook->contacts[i+1].name);
                strcpy(addressBook->contacts[i].phone , addressBook->contacts[i+1].phone);
                strcpy(addressBook->contacts[i].email , addressBook->contacts[i+1].email);
            }
            addressBook->contactCount--;
            printf("Contact Deleted Successfully ✅");
            
            }
            else
            {
                return ;
            }
        }
        else
        {
            printf("No contacts available to delete ❌\n");
        }
   
    }
}
