#ifndef CONTACT_H
#define CONTACT_H
#include <stdio.h>
#include <string.h>
#include <stdio_ext.h>
#include <ctype.h>

// Structures for the Fields
struct Contacts
{
    char Name[20];
    char Mobile_number[11];
    char Mail_ID[50];
};

// Structures foe the Contact deatils
struct AddressBook   
{
    // Array of structures for the Fields sturucture
    struct Contacts contact_details[100];
    // To keep the track no of contact count
    int contact_count;
};

/* Function declarations */

void create_contact(struct AddressBook *);              // Function to create a new contact
void search_contacts(struct AddressBook *,int);        // Function to search for contacts
void edit_contact(struct AddressBook *,int);           // Function to edit a contact
void delete_contact(struct AddressBook *,int);         // Function to delete a contact
void list_contacts(struct AddressBook *);              // Function to display all contacts
void save_contacts(struct AddressBook *);              // Function to save contacts to a file
void save_contacts_and_exit(struct AddressBook *);     // Function to save contacts and exit the program
void load_contacts(struct AddressBook *);             // Function to load contacts from a file

#endif
// CONTACT_H
// CONTACT_H