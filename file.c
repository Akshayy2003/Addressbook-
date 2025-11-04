#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *file=fopen("contact.txt","w");
    if(file==NULL)
    {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(file, "%s, %s, %s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(file);
    printf("Contacts saved to file.\n");
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *file=fopen("contact.txt","r");
    if(file==NULL)
    {
        printf("No existing contacts.\n");
        return ;
    }  
    addressBook->contactCount=0;

    while(addressBook->contactCount<MAX_CONTACTS)
    {
        char name[50],phone[20],email[50];
        int matched=fscanf(file," %49[^,], %19[^,], %49[^\n]", name, phone, email);
        if(matched==3)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name,name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
            strcpy(addressBook->contacts[addressBook->contactCount].email,email);
            addressBook->contactCount++;
        }

        else
        {
            break;
        }
    }
    fclose(file);
    printf("Contacts loaded from file.\n");
}
