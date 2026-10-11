#include <stdio.h>      // Standard Input Output functions
#include "file.h"       // Contains function declarations and AddressBook structure

// Function to save all contacts into the contacts.csv file
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fptr;     // Declare a file pointer

    // Open contacts.csv in write mode
    // "w" creates the file if it doesn't exist
    // If it exists, previous contents are erased
    fptr = fopen("contacts.csv", "w");

    // Check whether the file opened successfully
    if(fptr == NULL)
    {
        // Print an error message if file opening fails
        fprintf(stderr,"No File Found\n");

        // Exit the function
        return ;
    }

    // Loop through all contacts in the address book
    for(int i=0;i<addressBook->contactCount;i++)
    {
        // Write one contact into the file
        // Format:
        // Name,Phone,Email
        fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    // Close the file after writing all contacts
    fclose(fptr);
  
}

// Function to load contacts from contacts.csv into the AddressBook
void loadContactsFromFile(AddressBook *addressBook)
{
    // Open contacts.csv in read mode
    FILE *fptr = fopen("contacts.csv", "r");

    // Check whether the file exists
    if (fptr == NULL)
    {
        // Print error message if file is not found
        fprintf(stderr,"File not found!\n");

        // Exit the function
        return;
    }

    // Initially there are no contacts loaded
    addressBook->contactCount = 0;

    // Read one contact at a time until fscanf fails
    // fscanf returns 3 when Name, Phone and Email are read successfully
    while (fscanf(fptr, " %[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        // Increase the number of contacts after reading one contact
        addressBook->contactCount++;
    }

    // Close the file after reading all contacts
    fclose(fptr);
    
}