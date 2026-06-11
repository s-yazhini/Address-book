#ifndef CONTACT_H
#define CONTACT_H

#define MAX 50
#define SUCCESS 0
#define FAILURE -1
#define DATA_NOT_FOUND -2

//structure 1 for single contact
typedef struct contact
{
    char name[20];
    char num[15];
    char email[20];
}contact;

//structure 2 for adrs book which has many contacts.
typedef struct address_book
{
    contact contacts[MAX]; //array of structure
    int count;
}adr_book;

//function prototypes
int initialize(adr_book *adr_book);
int saveContactsToFile(adr_book* adr_book);
int createContact(adr_book* adr_book);
int searchContact(adr_book* adr_book);
void editContact(adr_book *adr_book);
void deleteContact(adr_book* adr_book);
void listContacts(adr_book* adr_book);
#endif
