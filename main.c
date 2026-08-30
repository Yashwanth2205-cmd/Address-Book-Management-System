/*
Name: Yashwanth G

Project Name : Address Book Management System in C

Date: 18/06/2026

Batch Name: ECEP26005B

Description:

This project is a console-based Address Book Management System developed in the C programming language. 
It allows users to efficiently manage contact details such as name, phone number, and email.

The system supports the following functionalities:
Add new contacts with validation for name, phone number, and email
Search contacts by name, number, or email with duplicate handling
Edit existing contact details with validation checks
Delete contacts safely with confirmation
Display all stored contacts in a formatted structure
Save contacts to a file and load them on program start (file handling)
*/



#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    int option;
    struct AddressBook addressbook;
    addressbook.contact_count = 0;

     /* Load contacts from file */

    load_contacts(&addressbook);  

    // Main loop for the address book menu

    while (1)
    {
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Save contact and Exit\n8.Exit\n");
        printf("Enter the option : ");
        scanf("%d", &option);

        switch (option) /* Based on choosed option */
        {
            // Add contact option
            case 1:
            {
                create_contact(&addressbook);
                break;
            }
            // Search contact option
            case 2:
            {
                while (1)
                {
                    int option;
                    printf("\nSearch Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
                    scanf("%d", &option);

                    // Exit submenu loop if user chooses to exit

                    if (option == 4)
                    {
                        break; 
                    }
                    search_contacts(&addressbook,option);
                }
                break;
            }

            // Edit contact option
            case 3:
            {
                while (1)
                {
                    int sub_option;
                    printf("Edit Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
                    scanf("%d", &sub_option);

                    if (sub_option == 4)
                    break;                      // Exit submenu loop
                    edit_contact(&addressbook, sub_option);
                }
                break;
            }
            // Delete contact option
            case 4:
            {
                while (1)
                {
                    int sub_option;
                    printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
                    scanf("%d", &sub_option);

                    if (sub_option == 4)
                    break;                      // Exit submenu loop
                    delete_contact(&addressbook, sub_option);
                }
                break;
            }
            // Display contact option
            case 5:
            {
                list_contacts(&addressbook);
                break;
            }
            // Save contact option
            case 6:
            {
                save_contacts(&addressbook);
                printf("Contacts saved.\n");
                break;
            }
            // Save contact and exit option
            case 7:
            {
                save_contacts_and_exit(&addressbook);
                printf("Contacts saved and exiting the program.\n");
                return 0;
            }
            // Exit option
            case 8:
            {
                printf("Exiting the program.\n");
                return 0;
            }
            // Default case for invalid option
            default:
                printf("Invalid option \n");
                break;
            }
        }
    return 0;
}