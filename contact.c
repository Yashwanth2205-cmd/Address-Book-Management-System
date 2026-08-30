#include "contact.h"

char Name[20],Mobile_number[11],Mail_ID[20];

//Functions for validate Name
int validate_name(const char *name)
{
    // Check if the name starts with an alphabet
    if(!isalpha (name[0]))
    {
        printf("Invalid name\nName should be alphabets only\n");
        return 0;
    }

// Check if the name contains only alphabets and spaces

    for(int i=0;name[i]!='\0';i++)

    {
        if(!isalpha(name[i]) && name[i]!=' ')
        {
            printf("Invalid name\nName should be alphabets only\n");
            printf("\nPlease enter the valid name\n");
            return 0;
        }
    }
    return 1;
}

// Function to validate the mobile number
int validate_mobile_number(const char *mobile)
{
    if (strlen(mobile) != 10)
    {
        printf("Invalid Mobile number\nMobile number must contain 10 digits\n");
        return 0;
    }
    else
    {
        // Check each character
        for (int i = 0; mobile[i] != '\0'; i++)
        {
            if (!isdigit(mobile[i]))
            {
                printf("Invalid Mobile number\nMobile number must contain only digits\n");
                return 0;
            }
        }
    }
    return 1; // Valid mobile number
}
// Function to validate the email ID
int validate_email_id(const char *email_id)
{
    int at_count=0,dot_count=0;

    // Count the number of '@' and '.' in the email ID

    for(int i=0;email_id[i]!='\0';i++)
    {
        if(email_id[i]=='@')
        {
            at_count++;
        }
        else if(email_id[i]=='.')
        {
            dot_count++;
        }
    }

    // check if it contains @ and . and only one @ and at least one dot

    if(at_count!=1 || dot_count!=1)
    {
        printf("Invalid email ID\nEmail ID should contain @ and .\n");
        printf("\nPlease enter the valid email ID\n");
        return 0;
    }

    // check if it starts with @ or .

    if(email_id[0]=='@' || email_id[0]=='.')
    {
        printf("Invalid email ID\nEmail ID should not start with @ or .\n");
        printf("\nPlease enter the valid email ID\n");
        return 0;
    }

    // find the @ position

    char *at_pos = strchr(email_id, '@');

    // check if there is at least one character immediately after @

    if (*(at_pos + 1) == '\0' || *(at_pos + 1) == '.')
    {
        printf("Invalid email ID\nThere should be at least one character after @\n");
        printf("\nPlease enter the valid email ID\n");
        return 0;
    }

    // check if there is a dot after @

    char *dot_pos = strchr(at_pos, '.');
    if (dot_pos == NULL)
    {
        return 0;                                                                                        // No . symbol found after @
    }

    // check if there is at least one character between @ and .

     if (dot_pos - at_pos < 2)  
    {
        printf("Invalid email ID\nEmail ID should contain a character between @ and .\n");
        printf("\nPlease enter the valid email ID\n");
        return 0; // No character between @ and .
    }

    // check if the extension after dot is "com"

    if (strcmp(dot_pos + 1, "com") != 0)
    {
        printf("Invalid email ID\nEmail ID extension should be .com\n");
        printf("\nPlease enter the valid email ID\n");
        return 0;
    }

    // email id should contain only lowercase letters, digits, @ and .

    for (int i = 0; email_id[i] != '\0'; i++)
    {
        if (!islower(email_id[i]) && !isdigit(email_id[i]) && email_id[i] != '@' && email_id[i] != '.')
        {
            printf("Invalid email ID\nEmail ID should contain only lowercase letters, digits, @ and .\n");
            printf("\nPlease enter the valid email ID\n");
            return 0; // Email ID should contain only lowercase letters, digits, @ and .
        }
    }  
    
    return 1;
}
// Function to load contacts from file in read moode & scan the data from file using contact count 

// generate loop upto contact count times close the file

void load_contacts(struct AddressBook *addressbook)
{
    FILE *fp = fopen("contacts.txt", "r");
    if (fp == NULL) 
    {
        printf("No existing contacts found. Starting with an empty address book.\n");
        return;
    }
    fscanf(fp, "#%d\n", &addressbook->contact_count);
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fscanf(fp, "%[^,], %[^,], %[^\n]\n",
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }
    fclose(fp);
}

// Function Definitions for create_contact, search_contacts, edit_contact, delete_contact, list_contacts, save_contacts, save_contacts_and_exit

void create_contact(struct AddressBook *addressbook)
{
    // validate Name
    while (1)
    {
        __fpurge(stdin);
        printf("Enter the Name: ");
        scanf("%[^\n]", Name);
        if (validate_name(Name))
        {
            strcpy(addressbook->contact_details[addressbook->contact_count].Name, Name);
            break;
        }
    }

    // validate Mobile number
    while (1)
    {
        __fpurge(stdin);
        printf("Enter the Mobile number: ");
        scanf("%[^\n]", Mobile_number);
        int flag = 0;
        if (validate_mobile_number(Mobile_number))
        {
            int duplicate = 0;
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(Mobile_number, addressbook->contact_details[i].Mobile_number) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }

            // If no duplicate found, copy the Mobile number to the contact details

            if (!duplicate)
            {
                strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, Mobile_number);
                flag = 1;
            }
        }
        if (flag)
        {
            break;
        }
    }

    // validate Mail ID
    while (1)
    {
        __fpurge(stdin);
        printf("Enter the Mail ID: ");
        scanf("%[^\n]", Mail_ID);
        int flag = 0;
        if (validate_email_id(Mail_ID))
        {
            int duplicate = 0;
            for (int i = 0; i < addressbook->contact_count; i++)
            {
                if (strcmp(Mail_ID, addressbook->contact_details[i].Mail_ID) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }

            // If no duplicate found, copy the Mail ID to the contact details

            if (!duplicate)
            {
                strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID, Mail_ID);
                flag = 1;
            }
        }
        if (flag)
        {
            break;
        }
    }
    addressbook->contact_count++;
    printf("Contact created successfully!\n");
}

void search_contacts(struct AddressBook *addressbook,int opt)
{
    if (addressbook->contact_count == 0)
    {
        printf("\nNo contacts to search!\n");
        return;
    }

    // Switch case for search by Name, Mobile number, Mail ID

    switch (opt)
    {

        // Switch case for search by Name

        case 1:
            {
                FILE *fp = fopen("contacts.txt", "r");
                if (fp == NULL)
                {
                    printf("No existing contacts found. Starting with an empty address book.\n");
                    return;
                }
                while (1)
                {
                    __fpurge(stdin);
                    printf("\nEnter the Name: ");
                    scanf("%[^\n]", Name);
                    int flag = 0;
                    if (validate_name(Name))
                    {
                        for(int i = 0; i < addressbook->contact_count; i++)
                        {
                            if(strcmp(Name, addressbook->contact_details[i].Name) == 0)
                            {
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n",
                                    addressbook->contact_details[i].Name,
                                    addressbook->contact_details[i].Mobile_number,
                                    addressbook->contact_details[i].Mail_ID);
                                flag = 1;
                            }
                        }
                        // If no contact found with the given Name, prompt the user to try again or exit
                        if (!flag)
                        {
                            int choice;
                            printf("Contact not found with that given name.\n");
                            printf("1. Try again\n2. Back to main menu\nEnter the option : ");
                            scanf("%d", &choice);
                            if (choice == 2)
                            {
                                fclose(fp);
                                return;
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }
    fclose(fp);
    break;
}
        
        // Switch case for search by Mobile number

        case 2:
        {
            FILE *fp = fopen("contacts.txt", "r");
            if (fp == NULL)
            {
                printf("No existing contacts found. Starting with an empty address book.\n");
                return;
            }
            while (1)
            {
                __fpurge(stdin);
                printf("\nEnter the Mobile number: ");
                scanf("%[^\n]", Mobile_number);
                int flag = 0;
                if (validate_mobile_number(Mobile_number))
                    {
                        for(int i=0;i<addressbook->contact_count;i++)
                        {
                            if(strcmp(Mobile_number,addressbook->contact_details[i].Mobile_number)==0)
                            {
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                                flag = 1;
                            }
                        }
                        // If a contact was found, break out of the loop; otherwise, prompt the user to try again or return to the main menu
                        if (!flag)
                        {
                            int choice;
                            printf("Contact not found with that given mobile number.\n");
                            printf("1. Try again\n2. Back to main menu\nEnter the option : ");
                            scanf("%d", &choice);
                            if (choice == 2)
                            {
                                fclose(fp);
                                return;
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }
            break;
            fclose(fp);
        }

        // Switch case for search by Mail ID

        case 3:
        {
            FILE *fp = fopen("contacts.txt", "r");
            if (fp == NULL)
            {
                printf("No existing contacts found. Starting with an empty address book.\n");
                return;
            }
            while (1)
            {
                __fpurge(stdin);
                printf("\nEnter the Mail ID: ");
                scanf("%[^\n]", Mail_ID);
                int flag = 0;
                if (validate_email_id(Mail_ID))
                    {
                        for(int i=0;i<addressbook->contact_count;i++)
                        {
                            if(strcmp(Mail_ID,addressbook->contact_details[i].Mail_ID)==0)
                            {
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                                flag = 1;
                            }
                        }
                        // If no contact was found with the given Mail ID, prompt the user to try again or go back to the main menu
                        if (!flag)
                        {
                            int choice;
                            printf("Contact not found with that given mail ID.\n");
                            printf("1. Try again\n2. Back to main menu\nEnter the option : ");
                            scanf("%d", &choice);
                            if (choice == 2)
                            {
                                fclose(fp);
                                return;
                            }
                        }
                    }
                }
            break;
            fclose(fp);
        }
        case 4:
        {
            printf("\nExit\n");
            return;
        }
        default:
        {
            printf("\nInvalid option\nRe-Enter the option\n");
            break;
        }
    }
    return;
}

// Function to edit a contact based on option 

void edit_contact(struct AddressBook *addressbook,int opt)
{
    if (addressbook->contact_count == 0)
    {
        printf("\nNo contacts to edit!\n"); 
        return;
    }
    switch (opt)
    {
        case 1:
        {
            FILE *fp = fopen("contacts.txt", "r");
            if (fp == NULL)
            {
                printf("No existing contacts found. Starting with an empty address book.\n");
                return;
            }
            while (1)
            {
                __fpurge(stdin);
                printf("Enter the name: ");
                scanf("%[^\n]",Name);
                int flag = 0;
                if (validate_name(Name))
                    {
                        for(int i=0;i<addressbook->contact_count;i++)
                        {
                            // Compare the entered name with the names in the contact list

                            if(strcmp(Name,addressbook->contact_details[i].Name)==0)
                            {
                                int opt;
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                                printf("\nEdit Contact field menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
                                scanf("%d", &opt);
                                switch(opt)
                                {
                                case 1:

                                // Edit Name

                                    {
                                        __fpurge(stdin);
                                    printf("Enter the new name: ");
                                    scanf("%[^\n]",Name);
                                        if(validate_name(Name))
                                    {
                                        strcpy(addressbook->contact_details[i].Name,Name);
                                        flag = 1;
                                        printf("Name updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Name\nName should contain only alphabets and spaces\n");
                                    }
                                    break;
                                    
                            }   
                            case 2:

                            // Edit Mobile number

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new Mobile number: ");
                                    scanf("%[^\n]",Mobile_number);
                                    if(validate_mobile_number(Mobile_number))
                                    {
                                        strcpy(addressbook->contact_details[i].Mobile_number,Mobile_number);
                                        flag = 1;
                                        printf("Mobile number updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Mobile number\nMobile number should contain 10 digits and only digits\n");
                                    }
                                    break;
                                }
                                case 3:

                                // Edit Mail ID


                                {
                                    __fpurge(stdin);
                                    printf("Enter the new Mail ID: ");
                                    scanf("%[^\n]",Mail_ID);
                                    if(validate_email_id(Mail_ID))
                                    {
                                        strcpy(addressbook->contact_details[i].Mail_ID,Mail_ID);
                                        flag = 1;
                                        printf("Mail ID updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Mail ID\nMail ID should be in correct format and domain should be gmail\n");
                                    }
                                    break;
                                }
                                // Exit the edit contact menu
                                case 4:
                                {
                                    printf("Exit\n");
                                    break;
                                }
                                default:
                                {
                                    printf("Invalid option\nRe-Enter the option\n");
                                    break;
                                }
                            }
                            break;
                            fclose(fp);
                        }
                    }
                    // If no contact was found with the given name, prompt the user to try again or go back to the main menu
                     if (!flag)
                        {
                            int choice;
                            printf("Contact not found with that given mail ID.\n");
                            printf("1. Try again\n2. Back to main menu\nEnter the option : ");
                            scanf("%d", &choice);
                            if (choice == 2)
                            {
                                fclose(fp);
                                return;
                            }
                        }
                    }
                }
            break;
        }

        // Switch case for edit by Mobile number

        case 2:
        {
            FILE *fp = fopen("contacts.txt", "r");
            if (fp == NULL)
            {
                printf("No existing contacts found. Starting with an empty address book.\n");
                return;
            }
            while (1)       
            {
                __fpurge(stdin);
            printf("Enter the Mobile number: ");
            scanf("%[^\n]",Mobile_number);
            int flag = 0;
            if (validate_mobile_number(Mobile_number))
                {
                    for(int i=0;i<addressbook->contact_count;i++)
                    {
                        // Compare the entered Mobile number with the Mobile numbers in the contact list

                        if(strcmp(Mobile_number,addressbook->contact_details[i].Mobile_number)==0)
                        {
                            int opt;
                            printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                            printf("\nEdit Contact field menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
                            scanf("%d", &opt);
                            switch(opt)
                            {
                                case 1:
                                // Edit Name

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new name: ");
                                    scanf("%[^\n]",Name);
                                    if (validate_name(Name))
                                    {
                                        strcpy(addressbook->contact_details[i].Name, Name);
                                        flag = 1;
                                        printf("Name updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Name\nName should contain only alphabets and spaces\n");
                                    }
                                    break;
                                }
                                case 2:
                                // Edit Mobile number

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new Mobile number: ");
                                    scanf("%[^\n]",Mobile_number);
                                    if (validate_mobile_number(Mobile_number))
                                    {
                                        strcpy(addressbook->contact_details[i].Mobile_number, Mobile_number);
                                        flag = 1;
                                        printf("Mobile number updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Mobile number\nMobile number should contain 10 digits and only digits\n");
                                    }
                                    break;
                                }
                                case 3:
                                // Edit Mail ID

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new Mail ID: ");
                                    scanf("%[^\n]",Mail_ID);
                                    if (validate_email_id(Mail_ID))
                                    {
                                        strcpy(addressbook->contact_details[i].Mail_ID, Mail_ID);
                                        flag = 1;
                                        printf("Mail ID updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Mail ID\nMail ID should be in correct format and domain should be gmail\n");
                                    }
                                    break;
                                }
                                // Exit the edit contact menu
                                case 4:
                                {
                                    printf("Exit\n");
                                    break;
                                }
                                // Default case for invalid option
                                default:
                                {
                                    printf("Invalid option\nRe-Enter the option\n");
                                    break;                              
                                }
                            }
                            break;
                            fclose(fp);
                        }    
                    }
                    // If no contact was found with the given Mobile number, prompt the user to try again or go back to the main menu
                    if (!flag)
                    {
                        int choice;
                        printf("Contact not found with that given mobile number.\n");
                        printf("1. Try again\n2. Back to main menu\nEnter the option : ");
                        scanf("%d", &choice);
                        if (choice == 2)
                        {
                            fclose(fp);
                            return;
                        }
                    }
                }
            }
            break;
        }
        case 3:
        // Switch case for edit by Mail ID
        {
            FILE *fp = fopen("contacts.txt", "r");
            if (fp == NULL)
            {
                printf("No existing contacts found. Starting with an empty address book.\n");
                return;
            }
            while (1)
            {
                __fpurge(stdin);
                printf("Enter the Mail ID: ");
                scanf("%[^\n]",Mail_ID);
                int flag = 0;
                if (validate_email_id(Mail_ID))
                {
                    for(int i=0;i<addressbook->contact_count;i++)
                    {
                        // Compare the entered Mail ID with the Mail IDs in the contact list

                        if(strcmp(Mail_ID,addressbook->contact_details[i].Mail_ID)==0)
                        {
                            int opt;
                            printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                            printf("\nEdit Contact field menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
                            scanf("%d", &opt);
                            switch(opt)
                            {
                                case 1:
                                // Edit Name

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new name: ");
                                    scanf("%[^\n]",Name);
                                    if (validate_name(Name))
                                    {
                                        strcpy(addressbook->contact_details[i].Name, Name);
                                        flag = 1;
                                        printf("Name updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Name\nName should contain only alphabets and spaces\n");
                                    }
                                    break;
                                }
                                case 2:
                                // Edit Mobile number

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new Mobile number: ");
                                    scanf("%[^\n]",Mobile_number);
                                    if (validate_mobile_number(Mobile_number))
                                    {
                                        strcpy(addressbook->contact_details[i].Mobile_number, Mobile_number);
                                        flag = 1;
                                        printf("Mobile number updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Mobile number\nMobile number should contain 10 digits and only digits\n");
                                    } 
                                    break;
                                }
                                case 3:
                                // Edit Mail ID

                                {
                                    __fpurge(stdin);
                                    printf("Enter the new Mail ID: ");
                                    scanf("%[^\n]",Mail_ID);
                                    if (validate_email_id(Mail_ID))
                                    {
                                        strcpy(addressbook->contact_details[i].Mail_ID, Mail_ID);
                                        flag = 1;
                                        printf("Mail ID updated successfully!\n");
                                    }
                                    else
                                    {
                                        printf("Invalid Mail ID\nMail ID should be in correct format and domain should be gmail\n");
                                    }
                                    break;
                                }
                                case 4:
                                //  Exit the edit contact menu
                                {
                                    printf("Exit\n");
                                    return;
                                }   
                                default:
                                {
                                    printf("Invalid option\nRe-Enter the option\n");
                                    break;
                                }
                            }
                            break;
                            fclose(fp);
                        } 
                    }
                    // If no contact was found with the given Mail ID, prompt the user to try again or go back to the main menu
                    if (!flag)
                    {
                        int choice;
                        printf("Contact not found with that given mail ID.\n");
                        printf("1. Try again\n2. Back to main menu\nEnter the option : ");
                        scanf("%d", &choice);
                        if (choice == 2)
                        {
                            fclose(fp);
                            return;
                        }
                    }
                }
            }
            break;
            fclose(fp);
        }
        // Exit the edit contact menu
        case 4:
        {
            printf("\nExit\n");
            return;
        }
            // Default case for invalid option
        default:
        {
            printf("\nInvalid option\nRe-Enter the option\n");
            break;
        }
    }
    return;
}

// Function to delete a contact based on option
void delete_contact(struct AddressBook *addressbook,int opt)
{
    // Check if there are any contacts to delete
    if (addressbook->contact_count == 0)
    {
        printf("\nNo contacts to delete!\n");
        return;
    }
    // Switch case for delete by Name, Mobile number, Mail ID
    switch(opt)
    {
        case 1:
        {
            while (1)
            {
                __fpurge(stdin);
                printf("\nEnter the Name: ");
                scanf("%[^\n]",Name);
                int flag = 0;
                if (validate_name(Name))
                {
                    for (int i = 0; i < addressbook->contact_count; i++)
                    {
                        if (strcmp(addressbook->contact_details[i].Name, Name) == 0)
                        {
                            char ch;                            
                            while(1)
                            {
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                                printf("Do you want to delete this contact? (y/n): ");
                                scanf(" %c", &ch);
                                if (ch == 'y' || ch == 'Y')
                                {
                                    // Shift all subsequent contacts to fill the gap
                                    for (int j = i; j < addressbook->contact_count - 1; j++)
                                    {
                                        addressbook->contact_details[j] = addressbook->contact_details[j + 1];
                                    }
                                    addressbook->contact_count--;
                                    flag = 1;
                                    printf("Contact deleted successfully!\n");
                                    break;
                                }
                                // If the user chooses not to delete the contact, cancel the deletion process
                                else if(ch == 'n' || ch == 'N')
                                {
                                    printf("Contact deletion cancelled.\n");
                                    flag = 1;
                                    break;
                                }
                                // If the user enters an invalid input, prompt them to enter 'y' or 'n'
                                else
                                {
                                    printf("Invalid input. Please enter 'y' or 'n'.\n\n");
                                }
                            }
                        }                        
                    }
                    // If a contact was found and deleted, break out of the loop; otherwise, prompt the user to try again or return to the delete menu
                    if (flag)
                    {
                        break;
                    }
                    else
                    {
                        int choice;
                        printf("Contact not found with the given Name.\n");
                        printf("1. Try again\n2. Back to delete menu\nEnter the option : ");
                        scanf("%d", &choice);
                        if (choice == 2)
                        {
                            return;
                        }
                    }
                }
            }
            break;
        }
        // Switch case for delete by Mobile number
        case 2:
        {
            while (1)
            {
                __fpurge(stdin);
                printf("\nEnter the Mobile number: ");
                scanf("%[^\n]", Mobile_number);
                int flag = 0;
                if (validate_mobile_number(Mobile_number))
                {
                    for (int i = 0; i < addressbook->contact_count; i++)
                    {                        
                        if (strcmp(addressbook->contact_details[i].Mobile_number, Mobile_number) == 0)
                        {      
                            char ch;
                            while(1)
                            {                      
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                                printf("Do you want to delete this contact? (y/n): ");
                                scanf(" %c", &ch);
                                if (ch == 'y' || ch == 'Y')
                                {
                                    // Shift all subsequent contacts to fill the gap
                                    for (int j = i; j < addressbook->contact_count - 1; j++)
                                    {
                                        addressbook->contact_details[j] = addressbook->contact_details[j + 1];
                                    }
                                    addressbook->contact_count--;
                                    flag = 1;
                                    printf("Contact deleted successfully!\n");
                                    break;
                                }
                                // If the user chooses not to delete the contact, cancel the deletion process
                                else if(ch == 'n' || ch == 'N')
                                {
                                    printf("Contact deletion cancelled.\n");
                                    flag = 1;
                                    break;
                                }
                                // If the user enters an invalid input, prompt them to enter 'y' or 'n'
                                else
                                {
                                    printf("Invalid input. Please enter 'y' or 'n'.\n\n");                                
                                }
                            }
                        }
                        
                    }
                    // If a contact was found and deleted, break out of the loop; otherwise, prompt the user to try again or return to the delete menu
                    if (flag)
                    {
                        break;
                    }
                    // If no contact was found with the given Mobile number, prompt the user to try again or return to the delete menu
                    else
                    {
                        int choice;
                        printf("Contact not found with the given Mobile number.\n");
                        printf("1. Try again\n2. Back to delete menu\nEnter the option : ");
                        scanf("%d", &choice);
                        if (choice == 2)
                        {                                
                            return;
                        }
                    }
                }
            }
            break;
        }
        // Switch case for delete by Mail ID
        case 3:
        {
            while (1)
            {
                __fpurge(stdin);
                printf("\nEnter the Mail ID: ");
                scanf("%[^\n]", Mail_ID);
                int flag = 0;
                if (validate_email_id(Mail_ID))
                {
                    for (int i = 0; i < addressbook->contact_count; i++)
                    {                        
                        if (strcmp(addressbook->contact_details[i].Mail_ID, Mail_ID) == 0)
                        {
                            char ch;
                            while(1)
                            {
                                printf("Name: %s, Mobile number: %s, Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
                                printf("Do you want to delete this contact? (y/n): ");
                                scanf(" %c", &ch);
                                if (ch == 'y' || ch == 'Y')
                                {
                                    // Shift all subsequent contacts to fill the gap
                                    for (int j = i; j < addressbook->contact_count - 1; j++)
                                    {
                                        addressbook->contact_details[j] = addressbook->contact_details[j + 1];
                                    }
                                    addressbook->contact_count--;
                                    flag = 1;
                                    printf("Contact deleted successfully!\n");
                                    break;
                                }
                                // If the user chooses not to delete the contact, cancel the deletion process
                                else if(ch == 'n' || ch == 'N')
                                {
                                    printf("Contact deletion cancelled.\n");
                                    flag = 1;
                                    break;
                                }
                                // If the user enters an invalid input, prompt them to enter 'y' or 'n'
                                else
                                {
                                    printf("Invalid input. Please enter 'y' or 'n'.\n\n");                                                                   
                                }
                            }
                        }                        
                    }
                    // If a contact was found and deleted, break out of the loop; otherwise, prompt the user to try again or return to the delete menu
                    if (flag)
                    {
                        break;
                    }
                    // If no contact was found with the given Mail ID, prompt the user to try again or return to the delete menu
                    else
                    {
                        int choice;
                        printf("Contact not found with the given Mail ID.\n");
                        printf("1. Try again\n2. Back to delete menu\nEnter the option : ");
                        scanf("%d", &choice);
                        if (choice == 2)
                        {                                
                            return;
                        }
                    }
                }
            }
            break;
        }
        // 
        case 4:
        {
            printf("\nExit\n");
            return;
        }
        // Default case for invalid option
        default:
            printf("\nInvalid option\nRe-Enter the option\n");
            break;
    }
    return;
}

// Function to list all contacts in the address book

void list_contacts(struct AddressBook *addressbook)
{
    FILE *fp = fopen("contacts.txt", "r");
    if (fp == NULL)
    {
        printf("No existing contacts found. Starting with an empty address book.\n");
        return;
    }
    // Check if there are any contacts to display
    if (addressbook->contact_count == 0)
    {
        printf("\nNo contacts to display!\n");
        return;
    }

    printf("\nContact List:\n");
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        printf("Name: %s | Mobile number: %s | Mail ID: %s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
    }
    fclose(fp);
    return;

}

// Function to save contacts to a file

void save_contacts(struct AddressBook *addressbook)
{   
    // Open the file in write mode to save the contacts

    FILE *fp = fopen("contacts.txt", "w");
        if (fp == NULL) 
        {
            printf("Error opening file for writing.\n");
            return;
        }
        // Write the contact count and contact details to the file

        fprintf(fp, "#%d\n", addressbook->contact_count);
        for(int i=0;i<addressbook->contact_count;i++)
        {
            fprintf(fp, "%s, %s, %s\n", addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
        }
        // Close the file after writing the contacts
        fclose(fp);
}

// Function to save contacts and exit the program

void save_contacts_and_exit(struct AddressBook *addressbook)
{
    // Save the contacts to the file before exiting
    save_contacts(addressbook);
    printf("Contacts saved successfully. Exiting the program.\n");
    return;
}