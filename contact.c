#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    if(addressBook->contactCount==0)
    {
        printf("\nNo contacts found.\n");
        return;
    }
    printf("\n%-5s %-20s %-15s %-30s\n","Sno.","Name","Phone","Email");
    printf("--------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d %-20s %-15s %-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("--------------------------------------------------------------\n");
    printf("Total contacts: %d\n",addressBook->contactCount);
    
}
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    int count=addressBook->contactCount;
    if(addressBook->contactCount>=MAX_CONTACTS)
    {
        printf("Contact list is full\n");
    }
    Validate_name(addressBook->contacts[addressBook->contactCount].name);
    Validate_phone(addressBook->contacts,addressBook->contactCount,count);
    Validate_email(addressBook->contacts,addressBook->contactCount,count);
    printf("----------Contact Added Successfully----------\n");
    //printf("%d",addressBook->contactCount);
    //int count=addressBook->contactCount;
    addressBook->contactCount++;
    
}

void searchContact(AddressBook *addressBook) 
{
  int choice;
  char nen[50];
  int flag;
  int index[100];
  int count=0;//for counting how many similar contacts are there
  printf("Search by\n1.Name\n2.Phone number\n3.Email\n4.Exit\nEnter the choice: ");
  select:scanf("%d",&choice);
  switch(choice)
  {
    case 1:
    printf("Enter the name you want to search: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 2:
    printf("Enter the phone number you want to search: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 3:
    printf("Enter the email you want to search: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 4:
    printf("---------------Exited Successfully---------------");
    return;
    break;
    default :
    printf("Invalid choice. Enter the correct choice\n");
    goto select;
    break;
  }
  for(int i=0;i<addressBook->contactCount;i++)
  {
    flag=0;
    switch(choice)
    {
        case 1:
        if(!strcmp(addressBook->contacts[i].name,nen))
        flag=1;
        break;
        case 2:
        if(!strcmp(addressBook->contacts[i].phone,nen))
        flag=1;
        break;
        case 3:
        if(!strcmp(addressBook->contacts[i].email,nen))
        flag=1;
        break;
    }
    if(flag==1)
    {
        index[count++]=i;
    }
  }
  if(count==0)
  {
    printf("Contact Not Found\n");
  }
  else
  {
printf("%-10s %-12s %-18s %-30s\n", "Sl No", "Name", "Phone Number", "Email");
printf("------------------------------------------------------------------------\n");
    for(int i=0;i<count;i++)
    {
         printf("%-8d %-15s %-15s %-30s\n",
           i + 1,
           addressBook->contacts[index[i]].name,
           addressBook->contacts[index[i]].phone,
           addressBook->contacts[index[i]].email);
    }
  }
}

void editContact(AddressBook *addressBook)
{
	int choice;
  char nen[50];
  int flag;
  int index[100];
  int count=0;//for counting how many similar contacts are there
  printf("Search by\n1.Name\n2.Phone number\n3.Email\n4.Exit\nEnter the choice: ");
  select:scanf("%d",&choice);
  switch(choice)
  {
    case 1:
    printf("Enter the name you want to search: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 2:
    printf("Enter the phone number you want to search: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 3:
    printf("Enter the email you want to search: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 4:
    printf("---------------Exited Successfully---------------");
    return;
    break;
    default :
    printf("Invalid choice. Enter the correct choice\n");
    goto select;
    break;
  }
  for(int i=0;i<addressBook->contactCount;i++)
  {
    flag=0;
    switch(choice)
    {
        case 1:
        if(!strcmp(addressBook->contacts[i].name,nen))
        flag=1;
        break;
        case 2:
        if(!strcmp(addressBook->contacts[i].phone,nen))
        flag=1;
        break;
        case 3:
        if(!strcmp(addressBook->contacts[i].email,nen))
        flag=1;
        break;
    }
    if(flag==1)
    {
        index[count++]=i;
    }
  }
  if(count==0)
  {
    printf("Contact Not Found\n");
    return;
  }
  int choiceIndex=1;
  printf("--------------------------Old Details--------------------------\n");
  printf("%-10s %-12s %-18s %-30s\n", "Sl No", "Name", "Phone Number", "Email");
printf("-----------------------------------------------------------------\n");
    for(int i=0;i<count;i++)
    {
         printf("%-8d %-15s %-15s %-30s\n",
           i + 1,
           addressBook->contacts[index[i]].name,
           addressBook->contacts[index[i]].phone,
           addressBook->contacts[index[i]].email);
    }
    printf("\n");
  if(count > 1)
   {
    
        printf("Multiple contacts found. Enter the Sl No to edit: ");
        slno:scanf("%d",&choiceIndex);
        if(choiceIndex>count)
        {
        printf("Invallid number. Please enter valied Sl No: ");
        goto slno;
        }
        printf("You selected Sl No %d\n",choiceIndex);
   }
   int editchoice;
   edit:printf("What you want to edit\n1.Name\n2.Phone number\n3.Email\nEnter the choice: ");
   scanf("%d",&editchoice);
   printf("Enter the new detail:\n");
   switch(editchoice)
   {

   case 1:Validate_name(addressBook->contacts[index[choiceIndex-1]].name);
   break;
   case 2:Validate_phone(addressBook->contacts,index[choiceIndex-1],addressBook->contactCount);
   break;
   case 3:Validate_email(addressBook->contacts,index[choiceIndex-1],addressBook->contactCount);
   break;
   default:printf("Invalid choice\n");
   goto edit;
   break;
   }
   printf("----------Contact Edited Successfully----------\n");

}
void deleteContact(AddressBook *addressBook)
{
   int choice;
  char nen[50];
  int flag;
  int index[100];
  int count=0;//for counting how many similar contacts are there
  printf("Choice\n1.Name\n2.Phone number\n3.Email\n4.Exit\nEnter the choice: ");
  select:scanf("%d",&choice);
  switch(choice)
  {
    case 1:
    printf("Enter the name : ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 2:
    printf("Enter the phone number : ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 3:
    printf("Enter the email id: ");
    getchar();
    scanf("%[^\n]",nen);
    break;
    case 4:
    printf("---------------Exited Successfully---------------");
    return;
    break;
    default :
    printf("Invalid choice. Enter the correct choice\n");
    goto select;
    break;
  }
  for(int i=0;i<addressBook->contactCount;i++)
  {
    flag=0;
    switch(choice)
    {
        case 1:
        if(!strcmp(addressBook->contacts[i].name,nen))
        flag=1;
        break;
        case 2:
        if(!strcmp(addressBook->contacts[i].phone,nen))
        flag=1;
        break;
        case 3:
        if(!strcmp(addressBook->contacts[i].email,nen))
        flag=1;
        break;
    }
    if(flag==1)
    {
        index[count++]=i;
    }
  }
  if(count==0)
  {
    printf("Contact Not Found\n");
    return;
  }
  int choiceIndex=1;
  printf("-----------------------Searched Details-----------------------\n");
  printf("%-10s %-12s %-18s %-30s\n", "Sl No", "Name", "Phone Number", "Email");
printf("-----------------------------------------------------------------\n");
    for(int i=0;i<count;i++)
    {
         printf("%-8d %-15s %-15s %-30s\n",
           i + 1,
           addressBook->contacts[index[i]].name,
           addressBook->contacts[index[i]].phone,
           addressBook->contacts[index[i]].email);
    }
    printf("\n");
  if(count > 1)
   {
    
        printf("Multiple contacts found. Enter the Sl that you want to delete: ");
        slno:scanf("%d",&choiceIndex);
        if(choiceIndex>count)
        {
        printf("Invallid number. Please enter valied Sl No: ");
        goto slno;
        }
        printf("You selected Sl No %d\n",choiceIndex);
   }
   for(int j=index[choiceIndex-1];j<addressBook->contactCount-1;j++)
   {
    addressBook->contacts[j]=addressBook->contacts[j+1];
   }
   addressBook->contactCount--;
   printf("----------Contact Deleted Successfully----------\n");
}
void Validate_name(char *name)
{
    printf("Enter the name: ");
    name:getchar();
    scanf("%[^\n]",name);
    for(int i=0;name[i]!='\0';i++)
    {
        if(!(isalpha(name[i]) || name[i]==' '))
        {
            printf("The name should contain only alphabets and spaces. Please enter valied name:\n");
            goto name;
            break;
        }
    }
}
void Validate_phone(Contact * c,int contactcount,int count)//to check phone number valid or not
{
    printf("Enter the phone number: ");
    phone:getchar();
    scanf("%[^\n]",c[contactcount].phone);
    for(int i=0;c[contactcount].phone[i]!='\0';i++)

        {
            if(!(c[contactcount].phone[i]>='0' && c[contactcount].phone[i]<='9'))
            {
                printf("The number should contain only digits please enter valied phone number:\n");
                goto phone;
                break;
            }
        }
    if(strlen(c[contactcount].phone)==10)
    {
        if(c[contactcount].phone[0]<'6')
        {
            printf("The number should start from 6 to 9 only. Please enter valied phone number:\n");
            goto phone;
        }
    }
    else if(strlen(c[contactcount].phone)>10)
    {
        printf("You entered extra digits. Please enter 10 digits only:\n");
        goto phone;
    }
    else
    {
        printf("You entered lessthan 10 digits. Please enter 10 digits number:\n");
        goto phone;
    }
    for(int i=0;i<count;i++)
    {
        if(!strcmp(c[contactcount].phone,c[i].phone) && i!=contactcount)
        {
            printf("Phone number already exist. Please enter unique number:\n");
            goto phone;
        }
    }
}
void Validate_email(Contact *c,int contactcount,int count)
{
    printf("Enter the  email id: ");
    email:getchar();
    scanf("%[^\n]",c[contactcount].email);
    int len=strlen(c[contactcount].email);
    int dotcount=0;
    int atcount=0;
    if(strcmp(c[contactcount].email+(len-4),".com")==0 )
    {
        for(int i=0;c[contactcount].email[i]!='\0';i++)
        {
            if(c[contactcount].email[i]>='A' && c[contactcount].email[i]<='Z')
            {
                printf("Email shuld only contain small letter alphabets or digits (except @ and .).Please enter valied one:\n");
                goto email;
            }
            else
            {
                if(c[contactcount].email[i]=='.')
                dotcount++;
                if(c[contactcount].email[i]=='@')
                atcount++;
            }
        }
        if(!(dotcount==1 && atcount==1))
        {
            printf("Invalid email Id. Please enter valied email:\n");
            goto email;

        }
    }
    else
    {
        printf("Invalid,email should contain .com at the end. Please enter valied email:\n");
        goto email;
    }
    for(int i=0;i<count;i++)
    {
        if(!strcmp(c[contactcount].email,c[i].email) && i!=contactcount)
        {
            printf("Email already exist. Please enter unique email id:\n");
            goto email;
        }
    }
}
