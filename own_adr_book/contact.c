#include <stdio.h>
#include <string.h>
#include "contact.h"

//function 1
int initialize(adr_book *adr_book)
{
    adr_book->count = 0;
    FILE* fp = fopen("contacts.dat", "rb");
    if(fp == NULL)  return 0;

    //to update already existing contacts in file (hdd) to structure (RAM)
    fread(&adr_book->count, sizeof(int), 1, fp);
    //as contacts is array name(which is base adr) we don't use &
    fread(adr_book->contacts, sizeof(contact), adr_book->count, fp);
    
    fclose(fp);
}

//function 2
int saveContactsToFile(adr_book* adr_book)
{
    //overwrite the file each time to keep it simple and consistent.
    //so not in append mode but in write mode.
    FILE *fp = fopen("contact.dat", "wb");

    if(fp == NULL) 
    {
        printf("Error opening file\n");
        return FAILURE;
    }
    fwrite(&adr_book->count, sizeof(int), 1, fp);
    fwrite(adr_book->contacts, sizeof(contact), adr_book->count, fp);
    fclose(fp);
    return SUCCESS;
}

//function 3
int createContact(adr_book* adr_book)
{
    if (adr_book->count >= MAX)
    {
        printf("Address Book is full\n");
        return FAILURE;
    }
    
    //pointer to traverse in array
    //if already 2 data is there (count = 2) pointer to insert new data should point start from a[2] that is 3rd index
    contact *c = &adr_book->contacts[adr_book->count];

    printf("Enter the name: ");
    scanf(" %19[^\n]", c->name);

    printf("Enter the phone number: ");
    scanf(" %14[^\n]", c->num);

    printf("Enter the email id: ");
    scanf(" %19[^\n]", c->email);

    adr_book->count++;
    saveContactsToFile(adr_book);

    printf("contact created successfully\n");
    return SUCCESS;
}

//function 4
int searchContact(adr_book* adr_book)
{
    int option;

    printf("Enter option: \n");
    printf("1. Search by name: \n");
    printf("2. Search by number: \n");

    scanf("%d", &option);

    //pointer to traverse in array
    contact *c = adr_book->contacts;

    switch(option){
        case 1:
        {
            char input_name[20];
            printf("Enter the name to search: ");
            scanf(" %[^\n]", input_name);
            for(int i=0; i<adr_book->count; i++)
            {
                //adr_book->contacts[i].name
                //note when we use index it means it is a structure obj not pointer.
                //. operator not ->operator
                if(strcmp(input_name, c[i].name)==0)
                {
                    printf("Found details:\n");
                    printf("%s %s %s\n", c[i].name, c[i].num, c[i].email);
                    return SUCCESS;
                }
            }
            printf("Data not found\n");
            return DATA_NOT_FOUND;
        }

        case 2:
        {
            char input_num[20];
            printf("Enter the phone number to search: ");
            scanf(" %[^\n]", input_num);
            for(int i=0; i<adr_book->count; i++)
            {
                if(strcmp(input_num, c[i].num)==0)
                {
                    printf("Found details:\n");
                    printf("%s %s %s\n", c[i].name, c[i].num, c[i].email);
                    return SUCCESS;
                }
            }
            printf("Data not found\n");
            return DATA_NOT_FOUND;
        } 
    } 
}

//function 5
void editContact(adr_book *adr_book)
{
    char searchName[50];
    printf("Enter name to edit: ");
    scanf(" %[^\n]", searchName);

    for (int i = 0; i < adr_book->count; i++)
    {
        if (strcmp(adr_book->contacts[i].name, searchName) == 0)
        {
            printf("Enter new phone: ");
            scanf(" %[^\n]", adr_book->contacts[i].num);

            printf("Enter new email: ");
            scanf(" %[^\n]", adr_book->contacts[i].email);

            saveContactsToFile(adr_book);
            printf("Contact updated\n");
            return;
        }
    }

    printf("Contact not found\n");
}

//function 6
void deleteContact(adr_book* adr_book)
{
    char searchName[20];
    printf("Enter name to edit: ");
    scanf(" %[^\n]", searchName);

    for(int i=0; i<adr_book->count; i++)
    {
        if(strcmp(searchName, adr_book->contacts[i].name)==0)
        {
            for(int j=i; j<adr_book->count-1; j++)
            {
                adr_book->contacts[j] = adr_book->contacts[j+1];
            }
            adr_book->count--;
            saveContactsToFile(adr_book);
            printf("deleted successfully\n");
            return;
        }
    }
    printf("Contact not found\n");
}

//function 7
void listContacts(adr_book* adr_book)
{
    for(int i=0; i<adr_book->count; i++)
    {
        printf("%s %s %s\n", adr_book->contacts[i].name, adr_book->contacts[i].num, adr_book->contacts[i].email);
    }
}