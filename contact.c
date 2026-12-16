#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
int validate_phone(AddressBook *addressBook,char temp[])
{
        if(temp[0]>'9'|| temp[0]<'6')
        {
            printf("Error:Invalid Phone Number\nPlease enter valid number\n");
            return 0;
        }
        if(strlen(temp)!=10)
        {
            printf("Error:Invalid phone number enter 10 digit number\n");
            return 0;
        }
            for(int i=0;temp[i]!='\0';i++)
            {
                if(temp[i]>='0'&& temp[i]<='9')
                {
                    continue;
                }
                else
                {
                    printf("Error:Invalid phone number.Don't enter special characters\n");
                    return 0;
                }
            }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,temp)==0)
            {
                return 2;
            }
        }
        return 1;
}
int validate_email(AddressBook *addressBook,char temp[])
{

    int ind=0,j=0;
    for(int i=0;temp[i]!='\0';i++)
    {
        if(temp[i]=='@')
        {
            ind=i;
            break;
        }
    }
    if(ind<3)
    {
        printf("Enter a proper email with atleast 4 or 3 character\n");
        return 0;
    }
    for(int i=ind;temp[i]!='\0';i++)
    {
        if(temp[i]=='.')
        {
            j=i;
            break;
        }
    }
    if((j-ind)<2)
    {
        printf("Add atleast 1 character between @ and .\n");
        return 0;
    }
    if(strstr(temp,".com")==NULL)
    {
        printf("ERROR:Add .com at the last.\n");
        return 0;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,temp)==0)
        {
            return 2;
        }
    }
    return 1;
}

void listContacts(AddressBook *addressBook) 
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("Name:%s\n",addressBook->contacts[i].name);
        printf("Phone Number:%s\n",addressBook->contacts[i].phone);
        printf("Email.Id:%s\n",addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
    printf("Contact Name : ");
	scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    int flag=0;
    while(flag!=1)
    {
        char temp[11];
        printf("Phone Number: ");
        scanf(" %s",temp);
        int result = validate_phone(addressBook,temp);
        if(result==1)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].phone,temp);
            flag=1;
        }
        else if(result==2)
        {
            printf("Duplicate Found\n");
        } 
    }
    flag=0;
    while(flag!=1)
    {
        char temp[50];
        printf("Email.id: ");
        scanf(" %s",temp);
        int res=validate_email(addressBook,temp);
        if(res==2)
        {
            printf("Duplicate Found\n");
        }
        if(res==1)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].email,temp);
            flag=1;
        }
    }
    (addressBook->contactCount)++;
}
void searchContact(AddressBook *addressBook) 
{
    char temp[25];
    int option;
    printf("Search Option\n");
    printf("1.Name\n2.Phone Number\n3.Email.id\n");
    printf("Enter your option\n");
    scanf("%d",&option);
    switch(option)
    {
        case 1:
        printf("Enter Name to Search\n");
        scanf(" %[^\n]",temp);
        int count=0;
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].name,temp)==0||strstr(addressBook->contacts[i].name,temp))
            {
                if(count==0)
                {
                printf("%-15s %-12s %-20s\n","Name","Phone Number","Email.Id");
                }
                printf("%-15s ",addressBook->contacts[i].name);
                printf("%-12s ",addressBook->contacts[i].phone);
                printf("%-20s\n",addressBook->contacts[i].email);
                count++;
            }
        }
        if(count==0)
        {
            printf("No Contact Found\n");
        }break;
        case 2:
        printf("Enter Phone Number to Search\n");
        scanf("%s",temp);
        if(validate_phone(addressBook,temp)==2)
        {
            printf("%-15s %-12s %-20s\n","Name","Phone Number","Email.Id");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,temp)==0)
                {
                    printf("%-15s ",addressBook->contacts[i].name);
                    printf("%-12s ",addressBook->contacts[i].phone);
                    printf("%-20s\n",addressBook->contacts[i].email);
                }
            }
        }
        else{
            printf("Contact Not Found\n");
        }break;
        
    }

}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
}
