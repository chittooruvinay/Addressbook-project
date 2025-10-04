/*
Name : chittooru vinay
Date : 28-09-2025
Description : 
The Address Book Project is a console-based C application to add, search, edit, delete, 
and display contacts. It demonstrates the use of structures, file handling, and string 
manipulation for efficient contact management.

->init_intitalization(AddressBook *addressbook)
Reads contacts from contacts.csv into the address book and sets the contact count. Ensures existing data is loaded at program start.

->create_contact(AddressBook *addressbook)
Adds a new contact after validating name, mobile, and email with duplicate checks. Allows multiple entries until the user exits.

->list_contacts(AddressBook *addressbook)
Displays all saved contacts in a tabular format with serial numbers. Provides a structured view of the address book.

->contact_print(Contacts *contact, int i)
Prints details of a single contact in a formatted box style. Used for displaying search or edit results.

->search_contacts(AddressBook *addressbook)
Allows searching for contacts by name, mobile, or email. Displays all matching results in a formatted way.

->edit_contact(AddressBook *addressbook)
Finds a contact by name, mobile, or email and allows editing name, mobile, or email fields with validation.
And also we can edit all the details at once with validation.

->delete_contact(AddressBook *addressbook)
Deletes a contact based on name, mobile, or email after confirmation. Shifts remaining contacts to maintain the list.

->save_contacts(AddressBook *addressbook)
Writes all contacts and their count into contacts.csv. Ensures data persistence between program runs. 
*/

#include <stdio.h>
#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    char option;
    AddressBook addressbook;
    addressbook.contact_count = 0;

    init_intitalization(&addressbook);

    while (1)
    {
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n");
        printf("Enter the option : ");
        scanf(" %c", &option);

        switch (option) /* Based on choosed option */
        {
        case '1':
        {
            create_contact(&addressbook);
            break;
        }

        case '2':
        {
            search_contacts(&addressbook);
            break;
        }
        case '3':

            edit_contact(&addressbook);
            break;

        case '4':
        {

            delete_contact(&addressbook);
            break;
        }
        case '5':
        {
            
            list_contacts(&addressbook);
            break;
        }

        case '6':
        {
             printf("Saving contacts\n");
             save_contacts(&addressbook);
             break;
        }
        case '7':
        {
             printf("INFO : Save and Exit...\n");
             save_contacts(&addressbook);
             return 0;
        }

        default:{
            printf("Invalid option \n");
        }
        }
    }
    return 0;
}
