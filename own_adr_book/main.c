#include <stdio.h>
#include "contact.h"

int main()
{
    adr_book adr_book;
    if (initialize(&adr_book)==FAILURE){
        printf("File opening failed.\n");
        return FAILURE;
    }

    //display menu
    int choice;
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                if(createContact(&adr_book)==FAILURE)   return FAILURE;
                break;
            case 2:
                searchContact(&adr_book);
                break;
            case 3:
                editContact(&adr_book);
                break;
            case 4:
                deleteContact(&adr_book);
                break;
            case 5:
                listContacts(&adr_book);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                return FAILURE;
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return SUCCESS;
}