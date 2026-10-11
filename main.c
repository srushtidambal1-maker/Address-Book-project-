/*
Description :
Name            : Srushti S D
Roll No         : 26012_120
Start date      : 19/07/2026
End date        : 28/07/2026
Sample input    : 
========== Address Book Menu ==========
1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List All Contacts
6. Exit
=======================================
Enter your choice  : 1

Sample output   : 
Enter your choice  : 1

Enter Name         : ram

Enter Phone Number : 8765434560

Enter Email        : ram@gmail.com

Contact Created Successfully
*/


#include <stdio.h>      // Standard Input Output functions
#include "contact.h"    // Contains structure definitions and function declarations

// Main function - execution starts from here
int main() {
    int choice;                 // Stores the user's menu choice
    AddressBook addressBook;    // Creates an AddressBook variable
    initialize(&addressBook);   // Initialize the address book (load contacts from file)

    // Repeat the menu until the user chooses Exit
    do {
        // Display the main menu
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        // Read the user's choice
        scanf("%d", &choice);

        // Perform the operation based on the user's choice
        switch (choice) {

            // Create a new contact
            case 1:
                createContact(&addressBook);
                break;

            // Search for a contact
            case 2:
                searchContact(&addressBook);
                break;

            // Edit an existing contact
            case 3:
                editContact(&addressBook);
                break;

            // Delete a contact
            case 4:
                deleteContact(&addressBook);
                break;

            // Display all contacts after sorting
            case 5:
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");

                // Stores the sorting option
                int sortChoice;

                // Read sorting choice
                scanf("%d", &sortChoice);

                // Display contacts based on selected sorting criteria
                listContacts(&addressBook, sortChoice);
                break;

            // Exit the program
            case 6:
                printf("Saving and Exiting...\n");

                // Saving is already handled elsewhere
                //saveContactsToFile(&addressBook);
                break;

            // Executes if the user enters an invalid choice
            default:
                printf("Invalid choice. Please try again.\n");
        }

    // Continue until the user selects Exit
    } while (choice != 6);

    // Return 0 indicates successful execution
    return 0;
}