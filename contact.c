#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
int arr[100]={0};
int arr_size = 0;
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

    int ind=0,j=0,count=0;
    for(int i=0;temp[i]!='\0';i++)
    {
        if(temp[i]=='@')
        {
            ind=i;
            count++;
        }
    }
    if(ind<3||count!=1)
    {
        printf("Enter a proper email with atleast 4 or 3 character and only one @ character.\n");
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
    printf("%-5s %-15s %-15s %-20s\n","sl.no","Name","Phone","Email");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d ",i+1);
        printf("%-15s ", addressBook->contacts[i].name);
        printf("%-15s ", addressBook->contacts[i].phone);
        printf("%-20s\n", addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {  
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
    printf("------------- ADD NEW CONTACT -----------\n");
    printf("Enter Contact Name : ");
	scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    int flag=0;
    while(flag!=1)
    {
        char temp[11];
        printf("Enter Phone Number: ");
        scanf(" %s",temp);
        int result = validate_phone(addressBook,temp);
        if(result==1)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].phone,temp);
            flag=1;
        }
        else if(result==2)
        {
            printf("This phone number already exists. Please enter a different number.\n");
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
            printf("This email  already exists. Please enter a different number.\n");
        }
        if(res==1)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].email,temp);
            flag=1;
        }
    }
    printf("Contact added successfully!\n");
    (addressBook->contactCount)++;
}
void searchContact(AddressBook *addressBook) 
{
    char temp[25];
    int option;
    arr_size=0;
    printf("\n------------- SEARCH CONTACT -----------\n");
    printf("Search By: \n");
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
                    printf("Search Results\n");
                    printf("\n----------------------------------------------------------------\n");
                    printf("%-5s %-15s %-15s %-20s\n","sl.no","Name","Phone Number","Email.Id");
                    printf("----------------------------------------------------------------\n");
                }
                printf("%-5d",count+1);
                printf("%-15s ",addressBook->contacts[i].name);
                printf("%-15s ",addressBook->contacts[i].phone);
                printf("%-20s\n",addressBook->contacts[i].email);
                arr[count]=i;
                count++;
            }
        }
        arr_size=count;
        if(count==0)
        {
            printf("No Matching Contacts Found.\n");
        }
        break;
        case 2:
        printf("Enter Phone Number to Search\n");
        scanf("%s",temp);
        if(validate_phone(addressBook,temp)==2)
        {
            printf("Search Results\n");
            printf("\n----------------------------------------------------------------\n");
            printf("%-5s %-15s %-15s %-20s\n","sl.no","Name","Phone Number","Email.Id");
            printf("----------------------------------------------------------------\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,temp)==0)
                {
                    printf("%-15s ",addressBook->contacts[i].name);
                    printf("%-15s ",addressBook->contacts[i].phone);
                    printf("%-20s\n",addressBook->contacts[i].email);
                    arr[0]=i;
                    arr_size=1;
                    break;
                }
            }
        }
        else{
            printf("No Matching Contacts Found.\n");
        }
        break;
        case 3:
        printf("Enter email id to Search\n");
        scanf("%s",temp);
        if(validate_email(addressBook,temp)==2)
        {
            printf("Search Results\n");
            printf("\n----------------------------------------------------------------\n");
            printf("%-5s %-15s %-15s %-20s\n","sl.no","Name","Phone Number","Email.Id");
            printf("----------------------------------------------------------------\n");
            //printf("%-15s %-15s %-20s\n","Name","Phone Number","Email.Id");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].email,temp)==0)
                {
                    printf("%-15s ",addressBook->contacts[i].name);
                    printf("%-15s ",addressBook->contacts[i].phone);
                    printf("%-20s\n",addressBook->contacts[i].email);
                    arr[0]=i;
                    arr_size=1;
                    break;
                }
            }
        }
        else{
            printf("No Matching Contacts Found.\n");
        }
        break;
    }

}

void editContact(AddressBook *addressBook)
{
    searchContact(addressBook);
    int choice=1;
    int option;
    char y_or_n='y';
    char temp[50];
    if(arr_size>=1)
    {
        if(arr_size>1)
        {
            printf("Enter sl.no you want to edit: \n");
            scanf("%d",&choice);
            if(choice>arr_size)
            {
                printf("Invalid option");
                return;
            }
        }
        int index = arr[choice-1];
        while(y_or_n=='y')
        {
            printf("------------- EDIT CONTACT --------------\n");
            printf("Select the field you want to update: \n");
            printf("1.Name\n2.Phone Number\n3.Email.id\n");
            printf("Enter your choice: ");
            scanf("%d",&option);
            switch(option)
            {
                case 1:
                //temp[50];
                printf("Enter Updated name: ");
                scanf(" %[^\n]",temp);
                strcpy(addressBook->contacts[index].name,temp);
                printf("Contact updated successfully!\n");
                break;
                case 2:
                //temp[50];
                printf("Enter updated phone Number: ");
                scanf(" %s",temp);
                if(validate_phone(addressBook,temp)==1)
                {
                    strcpy(addressBook->contacts[index].phone,temp);
                    printf("Contact updated successfully!\n");
                }
                break;
                case 3:
                printf("Enter updated email id: ");
                scanf(" %s",temp);
                if(validate_email(addressBook,temp)==1)
                {
                    strcpy(addressBook->contacts[index].email,temp);
                    printf("Contact updated successfully!\n");
                }
                break;
                default:
                printf("Invalid Selection\n");
                break;
            }
            printf("Would you like to update another field? (Y/N): ");
            scanf(" %c",&y_or_n);
            if(y_or_n=='y'||y_or_n=='Y')
            {
                printf("1.Name\n2.Phone Number\n3.Email.id\n");
            }
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
    printf("------------- DELETE CONTACT ------------\n");
	searchContact(addressBook);
    int choice=1;
    if(arr_size>=1){
        if(arr_size>1){
            printf("Enter the serial number of the contact to delete: ");
            scanf("%d",&choice);
            if(choice>arr_size){
                printf("Invalid option\n");
                return;
            }
        }
        char ch;
        printf("Are you sure you want to delete this contact? (Y/N): ");
        scanf(" %c",&ch);
        if(ch=='y'){
            for(int i=arr[choice-1];i<(addressBook->contactCount)-1;i++){
                addressBook->contacts[i]=addressBook->contacts[i+1];
            }
            (addressBook->contactCount)--;
            printf("Contact Deleted Successfully!\n");
        }
    }
}
