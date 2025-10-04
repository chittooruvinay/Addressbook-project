#include <stdio.h>
#include "contact.h"
#include <string.h>
#include <ctype.h>


/* Function definitions */
void init_intitalization(AddressBook *addressbook)
{
    // file pointer 
    FILE *fptr = fopen("contacts.csv","r"); 
    if(fptr == NULL){
        printf("no contacts found in phonebook");
        return;
    }
    // displaying the contact count
    fscanf(fptr,"#%d\n",&addressbook->contact_count);
    for(int i = 0; i < addressbook->contact_count; i++)
    {
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",
            addressbook->contact_details[i].Name,
            addressbook->contact_details[i].Mobile_number,
            addressbook->contact_details[i].Mail_ID);
    }
    fclose(fptr);
}
//Name validations 
int name_validation(const char *name)
{
    if(strlen(name) == 0)
    {
        printf("Name cannot be empty.\n");
        return 0;
    }
    for(int i=0; name[i] != '\0'; i++)
    {
        if(!(isalpha(name[i]) || name[i] ==' '))
        {
            printf("Please enter alphabets only\n");
            return 0;
        }
    }
    return 1;
}
//Mobile validations
int Mobile_validation(const char *mobile)
{
    //length should be 10 digits
    if(strlen(mobile) != 10)
    {
        printf("Mobile number should be 10 digits\n");
        return 0;
    }
    //mobile number starts from digit 6
    if(mobile[0] < '6')
    {
        printf("Mobile number starts from 6\n");
        return 0;
    }
    //checking whether any special character or alphabets are included in the mobile number
    for(int i=0; mobile[i]!='\0'; i++)
    {
            
        if(!(isdigit(mobile[i])))
        {
            printf("Mobile number should be numeric only\n");
            return 0;
        }

    }
    return 1;
}
//Email validations
int Mail_validation(const char *mail)
{
    const char *at = strchr(mail, '@');

    // First character must be alphabet
    if (!isalpha(mail[0]))
    {
        printf("Only alphabets allowed at first character\n");
        return 0;
    }

    // Character-by-character validation
    for (int i = 0; mail[i] != '\0'; i++)
    {
        char c = mail[i];

        if (c == ' ')
        {
            printf("Spaces not allowed in mail id.\n");
            return 0;
        }

        // Allowed: lowercase letters, digits, @, .
        if (!((c >= 'a' && c <= 'z') || 
              (c >= '0' && c <= '9') || 
              c == '@' || 
              c == '.'))
        {
            printf("Invalid character '%c' in mail id\n", c);
            return 0;
        }
    }

    int len = strlen(mail);

    // Must contain @ and end with ".com"
    if (!at || len < 5 || strcmp(mail + len - 4, ".com") != 0)
    {
        printf("mail must contain '@' and end with '.com'\n");
        return 0;
    }

    // Ensure ".com" occurs only once
    char *first_com = strstr(mail, ".com");
    if (first_com != mail + len - 4)
    {
        printf("'.com' must appear only once and at the end\n");
        return 0;
    }

    // Must have at least one char between @ and .com
    if ((mail + len - 4) - (at + 1) < 1)
    {
        printf("There must be at least one character between '@' and '.com'\n");
        return 0;
    }

    // Avoid consecutive '.' or consecutive '@'
    for (int i = 0; mail[i] != '\0'; i++)
    {
        if ((mail[i] == '.' && mail[i+1] == '.') ||
            (mail[i] == '@' && mail[i+1] == '@'))
        {
            printf("Consecutive '.' or '@' not allowed\n");
            return 0;
        }
    }

    return 1;
}


//Dupliacte name checking 
int duplicate_name(AddressBook *addressbook,const char *name)
{
    for(int i=0; i<addressbook->contact_count; i++)
    {
        if(strcmp(addressbook->contact_details[i].Name,name)==0)
        {
            return 1;
        }
    }
    return 0;
}
//Dupliacte mobile checking 
int duplicate_mobile(AddressBook *addressbook,const char *mobile)
{
    for(int i=0; i<addressbook->contact_count; i++)
    {
        if(strcmp(addressbook->contact_details[i].Mobile_number,mobile)==0)
        {
            return 1;
        }
    }
    return 0;
}
//Dupliacte mail checking 
int duplicate_mail(AddressBook *addressbook,const char *mail)
{
    for(int i=0; i<addressbook->contact_count; i++)
    {
        if(strcmp(addressbook->contact_details[i].Mail_ID,mail)==0)
        {
            return 1;
        }
    }
    return 0;
}

int create_contact(AddressBook *addressbook)
{
    
    Contacts temp; // temp varible which stores the details
    char add; //it is for Yes or no part

    while(1)
    { 
    do
    {
        printf("Enter the name :");
        scanf(" %[^\n]",temp.Name);

    }while(!name_validation(temp.Name)); //validating the name
      
    do
    {
        printf("Enter the mobile number :");
        scanf(" %[^\n]",temp.Mobile_number);

        if (duplicate_mobile(addressbook, temp.Mobile_number))
        {
            printf("Mobile number already exists in phonebook\n");
            continue;
        }
        
        
    }while(!Mobile_validation(temp.Mobile_number) || duplicate_mobile(addressbook,temp.Mobile_number));
    //validating the mobile number with dupliacte checking

    do
    {
        printf("Enter the Email id:");
        scanf(" %[^\n]",temp.Mail_ID);

        if (duplicate_mail(addressbook, temp.Mail_ID))
        {
            printf("Mail id already exists in phonebook\n");
            continue;
        }

    }while(!Mail_validation(temp.Mail_ID) || duplicate_mail(addressbook,temp.Mail_ID));
    //validating the Email id with dupliacte checking

    addressbook->contact_details[addressbook->contact_count] = temp;
    addressbook->contact_count++;

    printf("contact saved successfully\n");
    
    printf("Do you want to add one more contact? Y / N \n");
    scanf(" %c",&add);

    if(add == 'N' || add=='n')
    {
        break;
    }
    }
    return 0;

}

//Displaying the all contact details
void list_contacts(AddressBook *addressbook)
{
    if (addressbook->contact_count == 0)
    {
        printf("No contacts to display.\n");
        return;
    }

    printf("\nContacts list:\n");
    // Double line top border
    printf("╔═════╦════════════════╦════════════════╦═══════════════════════════╗\n");
    printf("║ %-3s ║ %-14s ║ %-14s ║ %-25s ║\n", "No", "Name", "Mobile", "Email");
    // Double line header separator
    printf("╠═════╬════════════════╬════════════════╬═══════════════════════════╣\n");

    for (int i = 0; i < addressbook->contact_count; i++)
    {
        printf("║ %-3d ║ %-14s ║ %-14s ║ %-25s ║\n",
               i + 1,
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }

    // Double line bottom border
    printf("╚═════╩════════════════╩════════════════╩═══════════════════════════╝\n");
}


//printing the contact details which are matched
void contact_print(Contacts *contact, int i)
{
    printf("╔══════════════════════════════════════════╗\n");
    printf("║ Contact %-2d                               ║\n", i);
    printf("╠══════════════════════════════════════════╣\n");
    printf("║ Name   : %-30s  ║\n", contact->Name);
    printf("║ Mobile : %-30s  ║\n", contact->Mobile_number);
    printf("║ Email  : %-30s  ║\n", contact->Mail_ID);
    printf("╚══════════════════════════════════════════╝\n\n");
}

//Searching the contact details
int search_contacts(AddressBook *addressbook)
{
    while (1)
    {
        printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
        char option;
        char search[50];
        scanf(" %c", &option);

        int found = 0;
        int count = 0; // local numbering for results
        int valid = 1;
        switch (option)
        {
        case '1':
            // search by Name
            printf("Enter the Name to search: ");
            scanf(" %[^\n]", search);
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Name, search) == 0)
                {
                    contact_print(&addressbook->contact_details[i], count + 1);
                    //printing the matched contacts
                    count++;
                    found = 1;
                }
            }
            break;

        case '2':
            // search by Mobile number
            printf("Enter the Mobile number to search: ");
            scanf(" %[^\n]", search);
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Mobile_number, search) == 0)
                {
                    contact_print(&addressbook->contact_details[i], count + 1);
                    //printing the matched contact
                    count++;
                    found = 1;
                }
            }
            break;

        case '3':
            // search by Mail ID
            printf("Enter the Mail ID to search: ");
            scanf(" %[^\n]", search);
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Mail_ID, search) == 0)
                {
                    contact_print(&addressbook->contact_details[i], count + 1);
                    //printing the matched contact
                    count++;
                    found = 1;
                }
            }
            break;

        case '4':
            // Exit from search
            return 0;

        default:
            printf("Invalid option\n");
            valid = 0;
        }

        if (valid && !found)
        {
            printf("No contact found with given input\n");
        }
    }
}
//Contact edit part
int edit_contact(AddressBook *addressbook)
{
    while (1)
    {
        printf("\nEdit Contact menu : \n1.Search by Name \n2.Search by Mobile number\n3.Search by Mail ID\n4.Exit\nEnter the option : ");
        char choice;
        scanf(" %c", &choice);

        char check[50]; // search input
        char new[50];   // new value
        int matched[50];
        int count = 0, index = -1, valid = 1;

        switch (choice)
        {
        case '1': // Search by Name
            printf("Enter the name to edit: ");
            scanf(" %[^\n]", check);
            count = 0;
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Name, check) == 0)
                {
                    matched[count] = i; // store actual index
                    contact_print(&addressbook->contact_details[i], count + 1); // local numbering
                    count++;
                }
            }
            break;

        case '2': // Search by Mobile
            printf("Enter the mobile number to edit: ");
            scanf(" %[^\n]", check);
            count = 0;
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Mobile_number, check) == 0)
                {
                    matched[count] = i;
                    contact_print(&addressbook->contact_details[i], count + 1); // local numbering
                    count++;
                }
            }
            break;

        case '3': // Search by Email
            printf("Enter the Email to edit: ");
            scanf(" %[^\n]", check);
            count = 0;
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Mail_ID, check) == 0)
                {
                    matched[count] = i;
                    contact_print(&addressbook->contact_details[i], count + 1); // local numbering
                    count++;
                }
            }
            break;

        case '4':
            //exit from the edit menu
            return 0;

        default:
            printf("Invalid option\n");
            valid = 0;
        }

        if (valid && count == 0)
        {
            printf("No contact found with given input\n");
            continue;
        }

        if (!valid)
        {
            continue;
        }

        // Select index if multiple contacts found
        if (count == 1)
        {
            index = matched[0];
        }
        else
        {
            int edit;
            printf("Multiple contacts found. Enter the contact index number to edit : ");
            scanf("%d", &edit);
            if (edit < 1 || edit > count)
            {
                printf("Invalid choice!\n");
                continue;
            }
            index = matched[edit - 1];
        }

            // Ask user which field to edit
            char field_choice;
            printf("\nWhat do you want to edit?\n1.Name\n2.Mobile\n3.Email\n4.All details\n5.Exit\nEnter option: ");
            scanf(" %c", &field_choice);

            switch (field_choice)
            {
            case '1': // Edit Name
                do
                {
                    printf("Enter new name: ");
                    scanf(" %[^\n]", new);
                } while (!name_validation(new));

                strcpy(addressbook->contact_details[index].Name, new);
                printf("Name updated successfully\n");
                break;

            case '2': // Edit Mobile
                do
                {
                    printf("Enter new mobile number: ");
                    scanf(" %[^\n]", new);
                    if (duplicate_mobile(addressbook, new))
                    {
                        printf("Mobile number already exists with another contact\n");
                        continue;
                    }
                } while (!Mobile_validation(new) || duplicate_mobile(addressbook, new));

                strcpy(addressbook->contact_details[index].Mobile_number, new);
                printf("Mobile number updated successfully\n");
                break;

            case '3': // Edit Email
                do
                {
                    printf("Enter new Mail ID: ");
                    scanf(" %[^\n]", new);
                    if (duplicate_mail(addressbook, new))
                    {
                        printf("Mail ID already exists with another contact\n");
                        continue;
                    }
                } while (!Mail_validation(new) || duplicate_mail(addressbook, new));

                strcpy(addressbook->contact_details[index].Mail_ID, new);
                printf("Mail ID updated successfully\n");
                break;

            case '4': // Edit all details together
                // Name
                do
                {
                    printf("Enter new name: ");
                    scanf(" %[^\n]", new);
                } while (!name_validation(new));
                strcpy(addressbook->contact_details[index].Name, new);

                // Mobile
                do
                {
                    printf("Enter new mobile number: ");
                    scanf(" %[^\n]", new);
                    if (duplicate_mobile(addressbook, new))
                    {
                        printf("Mobile number already exists with another contact\n");
                        continue;
                    }
                } while (!Mobile_validation(new) || duplicate_mobile(addressbook, new));
                strcpy(addressbook->contact_details[index].Mobile_number, new);

                // Email
                do
                {
                    printf("Enter new Mail ID: ");
                    scanf(" %[^\n]", new);
                    if (duplicate_mail(addressbook, new))
                    {
                        printf("Mail ID already exists with another contact\n");
                        continue;
                    }
                } while (!Mail_validation(new) || duplicate_mail(addressbook, new));
                strcpy(addressbook->contact_details[index].Mail_ID, new);

                printf("All details updated successfully\n");
                break;
            case '5':
                return 0;

            default:
                printf("Invalid option!\n");
                valid = 0;
            }

            if (!valid)
            {
                continue;
            }
    }
}

//deletion of contact
int delete_contact(AddressBook *addressbook)
{
    while (1)
    {
        printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
        char opt;
        scanf(" %c", &opt);

        char checker[50];
        int matched[50];   // store indices of matched contacts
        int count = 0, del, index;

        switch (opt)
        {
        case '1': // delete by Name
            printf("Enter the name to delete: ");
            scanf(" %[^\n]", checker);
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Name, checker) == 0)
                {
                    matched[count] = i;
                    contact_print(&addressbook->contact_details[i], count + 1);
                    count++;
                }
            }
            break;

        case '2': // delete by Mobile
            printf("Enter the Mobile number to delete: ");
            scanf(" %[^\n]", checker);
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Mobile_number, checker) == 0)
                {
                    matched[count] = i;
                    contact_print(&addressbook->contact_details[i], count + 1);
                    count++;
                }
            }
            break;

        case '3': // delete by Mail ID
            printf("Enter the Mail ID to delete: ");
            scanf(" %[^\n]", checker);
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(addressbook->contact_details[i].Mail_ID, checker) == 0)
                {
                    matched[count] = i;
                    contact_print(&addressbook->contact_details[i], count + 1);
                    count++;
                }
            }
            break;

        case '4':
            return 0;

        default:
            printf("Invalid option\n");
            continue;
        }

        // 🔹 Common part for all 3 cases
        if (count == 0)
        {
            printf("No contact found!\n");
            continue;
        }

        if (count == 1)
        {
            index = matched[0];
        }
        else
        {
            printf("Multiple contacts found. Enter the contact index number to delete: ");
            scanf("%d", &del);

            if (del < 1 || del > count)
            {
                printf("Invalid choice!\n");
                continue;
            }
            index = matched[del - 1];
        }

        // 🔹 Confirmation step
        char confirm;
        printf("\nDo you want to delete this contact? Y / N: ");
        scanf(" %c", &confirm);

        if (confirm == 'Y' || confirm == 'y')
        {
            for (int j = index; j < addressbook->contact_count - 1; j++)
            {
                addressbook->contact_details[j] = addressbook->contact_details[j + 1];
            }
            addressbook->contact_count--;
            printf("Contact deleted successfully!\n");
        }
        else
        {
            printf("Deletion cancelled.\n");
        }
    }
}


//saving the contacts to file
int save_contacts(AddressBook *addressbook)
{
    
    FILE *fptr = fopen("contacts.csv","w");
    if(fptr == NULL){
    printf("no contacts found in phonebook\n");
    addressbook->contact_count = 0;
    return 0;
}

    fprintf(fptr, "#%d\n", addressbook->contact_count);

    for (int i = 0; i < addressbook->contact_count; i++) {
        fprintf(fptr, "%s,%s,%s\n",
                addressbook->contact_details[i].Name,
                addressbook->contact_details[i].Mobile_number,
                addressbook->contact_details[i].Mail_ID);
    }

    fclose(fptr);
    printf("Contacts saved successfully to contacts.csv\n");
    return 1;
}