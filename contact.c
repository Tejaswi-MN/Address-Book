#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
void validate_name(char *name);
void validate_phonenumber(char *phonenumber);
void validate_email(char *email);
void validate_name(char *name)
{
    //validates name
    int attempts = 3;
    while (attempts > 0)
    {
        int valid = 1;
        int len = strlen(name);
        if (len < 4)
        {
            printf("Name must contain at least 4 characters.\n");
            valid = 0;
        }
        for (int i = 0; name[i] != '\0'; i++)
        {
            if (!isalpha(name[i]) && name[i] != ' ')
            {
                if (isdigit(name[i]))
                    printf("Numbers are not allowed in the name.\n");
                else
                    printf("Symbols are not allowed in the name.\n");

                valid = 0;
                break;
            }
        }
        if (valid)
            return;
        attempts--;
        if (attempts == 0)
        {
            printf("Maximum attempts reached.\n");
            exit(0);
        }
        printf("Attempts left : %d\n", attempts);
        printf("Enter Name : ");
        scanf(" %[^\n]", name);
    }
}
void validate_phonenumber(char *phone)
{
    //validates phonenumber
    int attempts = 3;

    while (attempts > 0)
    {
        int valid = 1;

        if (strlen(phone) != 10)
        {
            printf("Phone number must contain exactly 10 digits.\n");
            valid = 0;
        }
        if (phone[0] < '6' || phone[0] > '9')
        {
            printf("First digit must be between 6 and 9.\n");
            valid = 0;
        }
        for (int i = 0; phone[i] != '\0'; i++)
        {
            if (!isdigit(phone[i]))
            {
                if (isalpha(phone[i]))
                    printf("Alphabets are not allowed in phone number.\n");
                else
                    printf("Symbols are not allowed in phone number.\n");

                valid = 0;
                break;
            }
        }
        if (valid)
            return;

        attempts--;
        if (attempts == 0)
        {
            printf("Maximum attempts reached.\n");
            exit(0);
        }
        printf("Attempts left : %d\n", attempts);
        printf("Enter Phone Number : ");
        scanf("%s", phone);
    }
}
void validate_email(char *email)
{
    //validates emailid
    int attempts = 3;
    while (attempts > 0)
    {
        int valid = 1;
        int at_count = 0;

        char *at = strchr(email, '@');
        char *dot = strrchr(email, '.');
        /* Count @ symbols */
        for (int i = 0; email[i] != '\0'; i++)
        {
            if (email[i] == '@')
                at_count++;
        }
        if (at_count != 1)
        {
            printf("Email must contain exactly one '@'.\n");
            valid = 0;
        }
        else if (dot == NULL)
        {
            printf("Email must contain a '.'.\n");
            valid = 0;
        }
        else if (dot < at)
        {
            printf("'.' must come after '@'.\n");
            valid = 0;
        }
        else if ((dot - at) <= 1)
        {
            printf("There must be at least one character between '@' and '.'.\n");
            valid = 0;
        }
        else
        {
            /* Check allowed symbols */
            for (int i = 0; email[i] != '\0'; i++)
            {
                if (!isalnum(email[i]) &&
                    email[i] != '@' &&
                    email[i] != '.')
                {
                    printf("Invalid symbol in email.\n");
                    valid = 0;
                    break;
                }
            }
            /* Check characters after @ */
            if (valid)
            {
                if (isdigit(*(at + 1)))
                {
                    printf("Domain name cannot start with a number.\n");
                    valid = 0;
                }
                else
                {
                    for (char *p = at + 1; p < dot; p++)
                    {
                        if (!isalpha(*p))
                        {
                            printf("Only alphabets are allowed in the domain name.\n");
                            valid = 0;
                            break;
                        }
                    }
                }
            }
            /* Check extension */
            if (valid)
            {
                if (*(dot + 1) == '\0')
                {
                    printf("Domain extension missing.\n");
                    valid = 0;
                }
                else
                {
                    for (char *p = dot + 1; *p != '\0'; p++)
                    {
                        if (!isalpha(*p))
                        {
                            printf("Invalid characters after domain.\n");
                            valid = 0;
                            break;
                        }
                    }
                }
            }
        }
        if (valid)
            return;

        attempts--;
        if (attempts == 0)
        {
            printf("Maximum attempts reached.\n");
            exit(0);
        }
        printf("Attempts left : %d\n", attempts);
        printf("Enter Email : ");
        scanf("%s", email);
    }
}
void listContacts(AddressBook *addressBook)
{
    //used to list contacts in a tabular format
    if (addressBook->contactCount == 0)
    {
        printf("No Contacts Available.\n");
        return;
    }

    printf("\n-------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("Contact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
        printf("-------------------------------------------\n");
    }
}
void initialize(AddressBook *addressBook)
{
    //used to load the contacts from the text file
    addressBook->contactCount = 0;

     loadContactsFromFile(addressBook);
}
void saveAndExit(AddressBook *addressBook)
{
    //used to save the contacts in the text file
    saveContactsToFile(addressBook);
    
    exit(EXIT_SUCCESS);
    
}
void createContact(AddressBook *addressBook)
{
    //used to take user input for creating a new contact , takes name,phonenumber and email Id as the input 
    char name[50];
    char phone[15];
    char email[50];
    // Check if address book is full
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is Full.\n");
        return;
    }
    // Get Name
    printf("Enter Name : ");
    scanf(" %[^\n]", name);
    validate_name(name);
    // Get Phone Number
    while(1)
    {
        printf("Enter Phone Number : ");
        scanf("%s", phone);

        validate_phonenumber(phone);

        int duplicate = 0;

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                printf("Phone Number Already Exists.\n");
                duplicate = 1;
                break;
            }
        }
        if(!duplicate)
            break;
    }
    // Get Email
    while(1)
    {
        printf("Enter Email : ");
        scanf("%s", email);
        validate_email(email);
        int duplicate = 0;
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].email, email) == 0)
            {
                printf("Email Already Exists.\n");
                duplicate = 1;
                break;
            }
        }
        if(!duplicate)
            break;
    }
    // Store Contact
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    addressBook->contactCount++;
    printf("\nContact Added Successfully.\n");
}
void searchContact(AddressBook *addressBook)
{
    //used by the user to search the contacts present in the address book. The user can search using name,phonenumber and emailId
    int choice;
    char name[50];
    char phone[15];
    char email[50];
    int found = 0;
    printf("\n1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("4. Exit\n");
    printf("Enter Choice : ");
    scanf("%d", &choice);
    switch(choice)
    {
        case 1:
        {
            printf("Enter Name : ");
            scanf(" %[^\n]", name);
            validate_name(name);
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].name, name) == 0)
                {
                    printf("\nContact %d\n", found + 1);
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    printf("---------------------------------\n");
                    found++;
                }
            }
            if(found == 0)
                printf("Contact Not Found.\n");
            break;
        }
        case 2:
        {
            printf("Enter Phone Number : ");
            scanf("%s", phone);
            validate_phonenumber(phone);
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    printf("\nContact %d\n", found + 1);
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    printf("---------------------------------\n");
                    found++;
                }
            }
            if(found == 0)
                printf("Contact Not Found.\n");

            break;
        }
        case 3:
        {
            printf("Enter Email : ");
            scanf("%s", email);
            validate_email(email);
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, email) == 0)
                {
                    printf("\nContact %d\n", found + 1);
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    printf("---------------------------------\n");
                    found++;
                }
            }
            if(found == 0)
                printf("Contact Not Found.\n");

            break;
        }
        case 4:
        {
            return;
        }
        default:
        {
            printf("Invalid Choice.\n");
        }
    }
}
void editContact(AddressBook *addressBook)
{
    //used by the user to edit the uploaded contacts. The user can choose to edit name, phonenumber and EmailId
    int choice;
    int found = 0;
    int matchIndex[100];
    int index;
    char name[50];
    char phone[15];
    char email[50];
    printf("\n1. Edit by Name\n");
    printf("2. Edit by Phone\n");
    printf("3. Edit by Email\n");
    printf("4. Exit\n");
    printf("Enter Choice : ");
    scanf("%d",&choice);
    if(choice == 4)
        return;
    switch(choice)
    {
        case 1:
        {
            printf("Enter Name : ");
            scanf(" %[^\n]",name);
            validate_name(name);
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].name,name)==0)
                {
                    matchIndex[found] = i;

                    printf("\nContact %d\n",found+1);
                    printf("Name  : %s\n",addressBook->contacts[i].name);
                    printf("Phone : %s\n",addressBook->contacts[i].phone);
                    printf("Email : %s\n",addressBook->contacts[i].email);
                    found++;
                }
            }
            if(found==0)
            {
                printf("Contact Not Found.\n");
                return;
            }
            if(found==1)
            {
                index = matchIndex[0];
            }
            else
            {
                int select;
                printf("\nEnter Contact Number to Edit (1-%d): ",found);
                scanf("%d",&select);
                if(select<1 || select>found)
                {
                    printf("Invalid Selection.\n");
                    return;
                }
                index = matchIndex[select-1];
            }
            break;
        }
   
        case 2:
        {
            int found = 0;
            int matchIndex[100];
            int index;
            printf("Enter Phone Number : ");
            scanf("%s", phone);
            validate_phonenumber(phone);
            /* Search for matching contacts */
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    matchIndex[found] = i;
                    printf("\nContact %d\n", found + 1);
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    found++;
                }
            }
            if(found == 0)
            {
                printf("Contact Not Found.\n");
                break;
            }
            if(found == 1)
            {
                index = matchIndex[0];
            }
            else
            {
                int select;
                printf("\nEnter Contact Number to Edit (1-%d): ", found);
                scanf("%d", &select);
                if(select < 1 || select > found)
                {
                    printf("Invalid Selection.\n");
                    break;
                }
                index = matchIndex[select - 1];
            }
            while(1)
            {
                printf("Enter New Phone Number : ");
                scanf("%s", phone);
                validate_phonenumber(phone);
                int duplicate = 0;
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(i != index &&
                    strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        printf("Phone Number Already Exists.\n");
                        duplicate = 1;
                        break;
                    }
                }
                if(!duplicate)
                    break;
            }
            strcpy(addressBook->contacts[index].phone, phone);
            printf("Contact Updated Successfully.\n");
            break;
        }
      
        case 3:
        {
            int found = 0;
            int matchIndex[100];
            int index;
            printf("Enter Email : ");
            scanf("%s", email);
            validate_email(email);
            /* Search for matching contacts */
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email,email) == 0)
                {
                    matchIndex[found] = i;
                    printf("\nContact %d\n", found + 1);
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    found++;
                }
            }
            if(found == 0)
            {
                printf("Contact Not Found.\n");
                break;
            }
            if(found == 1)
            {
                index = matchIndex[0];
            }
            else
            {
                int select;
                printf("\nEnter Contact Number to Edit (1-%d): ", found);
                scanf("%d", &select);
                if(select < 1 || select > found)
                {
                    printf("Invalid Selection.\n");
                    break;
                }
                index = matchIndex[select - 1];
            }
            while(1)
            {
                printf("Enter New Email : ");
                scanf("%s", email);
                validate_email(email);
                int duplicate = 0;
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(i != index &&
                    strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        printf("Email Already Exists.\n");
                        duplicate = 1;
                        break;
                    }
                }
                if(!duplicate)
                    break;
            }
            strcpy(addressBook->contacts[index].email, email);
            printf("Contact Updated Successfully.\n");
            break;
        }
    }
}     
void deleteContact(AddressBook *addressBook)
{
    //used by the user to delete the contacts present in the address book. The user can delete the contact by either entering name ,phonenumber or EmailId.
    int choice;
    char name[50];
    char phone[15];
    char email[50];
    printf("\n1. Delete by Name\n");
    printf("2. Delete by Phone\n");
    printf("3. Delete by Email\n");
    printf("4. Exit\n");
    printf("Enter Choice : ");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
        {
            int found = 0;
            int matchIndex[100];
            int index;
            char confirm;
            printf("Enter Name : ");
            scanf(" %[^\n]",name);
            // validate_name(name);
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].name,name) == 0)
                {
                    matchIndex[found] = i;

                    printf("\nContact %d\n",found+1);
                    printf("Name  : %s\n",addressBook->contacts[i].name);
                    printf("Phone : %s\n",addressBook->contacts[i].phone);
                    printf("Email : %s\n",addressBook->contacts[i].email);
                    found++;
                }
            }
            if(found == 0)
            {
                printf("Contact Not Found.\n");
                break;
            }
            if(found == 1)
                index = matchIndex[0];
            else
            {
                int select;
                printf("\nEnter Contact Number to Delete (1-%d): ",found);
                scanf("%d",&select);
                if(select < 1 || select > found)
                {
                    printf("Invalid Selection.\n");
                    break;
                }
                index = matchIndex[select-1];
            }
            printf("Are you sure? (Y/N): ");
            scanf(" %c",&confirm);
            if(confirm=='Y' || confirm=='y')
            {
                for(int i=index;i<addressBook->contactCount-1;i++)
                    addressBook->contacts[i]=addressBook->contacts[i+1];
                addressBook->contactCount--;
                printf("Contact Deleted Successfully.\n");
            }
            else
                printf("Deletion Cancelled.\n");
            break;
        }

        case 2:
        {
            int found = 0;
            int matchIndex[100];
            int index;
            char confirm;
            printf("Enter Phone : ");
            scanf("%s",phone);
            // validate_phonenumber(phone);
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,phone)==0)
                {
                    matchIndex[found]=i;
                    printf("\nContact %d\n",found+1);
                    printf("Name  : %s\n",addressBook->contacts[i].name);
                    printf("Phone : %s\n",addressBook->contacts[i].phone);
                    printf("Email : %s\n",addressBook->contacts[i].email);
                    found++;
                }
            }
            if(found==0)
            {
                printf("Contact Not Found.\n");
                break;
            }
            if(found==1)
                index=matchIndex[0];
            else
            {
                int select;
                printf("\nEnter Contact Number to Delete (1-%d): ",found);
                scanf("%d",&select);
                if(select<1 || select>found)
                {
                    printf("Invalid Selection.\n");
                    break;
                }
                index=matchIndex[select-1];
            }
            printf("Are you sure? (Y/N): ");
            scanf(" %c",&confirm);
            if(confirm=='Y' || confirm=='y')
            {
                for(int i=index;i<addressBook->contactCount-1;i++)
                    addressBook->contacts[i]=addressBook->contacts[i+1];
                addressBook->contactCount--;
                printf("Contact Deleted Successfully.\n");
            }
            else
                printf("Deletion Cancelled.\n");
            break;
        }
        case 3:
        {
            int found=0;
            int matchIndex[100];
            int index;
            char confirm;
            printf("Enter Email : ");
            scanf("%s",email);
            // validate_email(email);
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].email,email)==0)
                {
                    matchIndex[found]=i;
                    printf("\nContact %d\n",found+1);
                    printf("Name  : %s\n",addressBook->contacts[i].name);
                    printf("Phone : %s\n",addressBook->contacts[i].phone);
                    printf("Email : %s\n",addressBook->contacts[i].email);
                    found++;
                }
            }
            if(found==0)
            {
                printf("Contact Not Found.\n");
                break;
            }
            if(found==1)
                index=matchIndex[0];
            else
            {
                int select;
                printf("\nEnter Contact Number to Delete (1-%d): ",found);
                scanf("%d",&select);
                if(select<1 || select>found)
                {
                    printf("Invalid Selection.\n");
                    break;
                }
                index=matchIndex[select-1];
            }
            printf("Are you sure? (Y/N): ");
            scanf(" %c",&confirm);
            if(confirm=='Y' || confirm=='y')
            {
                for(int i=index;i<addressBook->contactCount-1;i++)
                    addressBook->contacts[i]=addressBook->contacts[i+1];
                addressBook->contactCount--;
                printf("Contact Deleted Successfully.\n");
            }
            else
                printf("Deletion Cancelled.\n");
            break;
        }
        case 4:
            return;
        default:
            printf("Invalid Choice.\n");
    }
}