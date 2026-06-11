#include <stdio.h>
#include "contact.h"
void exportContactsToText(adr_book *adr_book)
{
    FILE *bin = fopen("contact.dat", "rb");
    FILE *txt = fopen("contact.txt", "w");

    if (!bin || !txt)
    {
        printf("File error\n");
        return;
    }

    fread(&adr_book->count, sizeof(int), 1, bin);
    fread(adr_book->contacts, sizeof(contact),
          adr_book->count, bin);

    for (int i = 0; i < adr_book->count; i++)
    {
        fprintf(txt, "%s,%s,%s\n",
                adr_book->contacts[i].name,
                adr_book->contacts[i].num,
                adr_book->contacts[i].email);
    }

    fclose(bin);
    fclose(txt);

    printf("Contacts exported to text file\n");
}
