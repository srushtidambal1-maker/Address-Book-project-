#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// This function displays all contacts after sorting them
// sortCriteria decides whether sorting is by name, phone, or email
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // switch selects the sorting method chosen by the user
    switch(sortCriteria)
    {
        // Case 1: Sort contacts alphabetically by name
        case 1 : printf("Sorting based on name : \n");

            // Outer loop performs multiple passes through the contacts
            for(int i=0;i<addressBook->contactCount -1;i++)
            {
                // Inner loop compares adjacent contacts
                for(int j=0;j<addressBook->contactCount - i-1;j++)
                {
                    // strcmp compares two names
                    // If the first name comes after the second name,
                    // the contacts need to be swapped
                    if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                    {
                        // Store the complete contact temporarily
                        Contact temp = addressBook->contacts[j];

                        // Move the next contact to the current position
                        addressBook->contacts[j]=addressBook->contacts[j+1];

                        // Put the original contact into the next position
                        addressBook->contacts[j+1] = temp;
                    }
                }
            }

            // Display the column headings
            printf(" index\t\tName\t\tPhone\t\tEmail\n");

            // Loop through all contacts and display them
            for(int i=0;i<addressBook->contactCount;i++)
            {
                // i starts from 0, so i + 1 displays the contact number from 1
                printf(" %d\t\t%s\t\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }

            // Exit case 1
            break;

        // Case 2: Sort contacts by phone number
        case 2 : printf("Sorting based on phone : \n");

            // Outer loop performs sorting passes
            for(int i=0;i<addressBook->contactCount -1;i++)    
            {
                // Inner loop compares adjacent phone numbers
                for(int j=0;j<addressBook->contactCount - i-1;j++)
                {
                    // Compare two phone numbers as strings
                    if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                    {
                        // Temporarily store the complete contact
                        Contact temp = addressBook->contacts[j];

                        // Swap the two complete contacts
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1] = temp;
                    }
                }
            }

            // Display the column headings
            printf(" index\t\tName\t\tPhone\t\tEmail\n");

            // Display all contacts after sorting
            for(int i=0;i<addressBook->contactCount;i++)
            {
                printf(" %d\t\t%s\t\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }

            // Exit case 2
            break;

        // Case 3: Sort contacts by email
        case 3 : printf("Sorting based on email : \n");

            // Outer loop performs sorting passes
            for(int i=0;i<addressBook->contactCount -1;i++)
            {
                // Inner loop compares adjacent email IDs
                for(int j=0;j<addressBook->contactCount - i-1;j++)
                {
                    // Compare two email strings
                    if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                    {
                        // Temporarily store the complete contact
                        Contact temp = addressBook->contacts[j];

                        // Swap the two complete contacts
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1] = temp;
                    }
                }
            }

            // Display the column headings
            printf(" index\t\tName\t\tPhone\t\tEmail\n");

            // Display all contacts after sorting
            for(int i=0;i<addressBook->contactCount;i++)
            {
                printf(" %d\t\t%s\t\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }

            // Exit case 3
            break;

        // If the user enters any choice other than 1, 2, or 3
        default : printf("Invalid entry,try again");
    }
    
}

// This function initializes the address book
void initialize(AddressBook *addressBook) {
    // Initially, there are zero contacts
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

// This function saves all contacts and exits the program
void saveAndExit(AddressBook *addressBook) {
    // Save all current contacts into the file
    saveContactsToFile(addressBook); // Save contacts to file

    // Exit the program successfully
    exit(EXIT_SUCCESS); // Exit the program
}


// This function validates the name entered by the user
int validateName(char name[])
{
    // Find the length of the entered name
    int len = strlen(name);

    // Name must contain at least 3 characters
    if(len < 3)
    {
        printf("Error: Name must contain at least 3 characters\n");
        return 0;
    }

    // Check every character in the name
    for(int i = 0; i < len; i++)
    {
        // Only alphabets and spaces are allowed
        if(!(isalpha(name[i]) || name[i] == ' '))
        {
            printf("Error: Name should contain only alphabets\n");
            return 0;
        }
    }

    // Return 1 when the name is valid
    return 1;
}


// This function validates the phone number
int validatePhone(AddressBook *addressBook, char phone[])
{
    // Phone number must contain exactly 10 characters
    if(strlen(phone) != 10)
    {
        printf("Error: Phone number must contain exactly 10 digits\n");
        return 0;
    }

    // First digit must be from 6 to 9
    if(phone[0] < '6' || phone[0] > '9')
    {
        printf("Error: First digit must be between 6 and 9\n");
        return 0;
    }

    // Check every character of the phone number
    for(int i = 0; phone[i] != '\0'; i++)
    {
        // Every character must be a digit
        if(!isdigit(phone[i]))
        {
            printf("Error: Phone number should contain only digits\n");
            return 0;
        }
    }
   
    // Check whether the phone number already exists
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        // strcmp returns 0 when both phone numbers are equal
        if(strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("Error: Phone number already exists\n");
            return 0;
        }
    }

    // Return 1 when the phone number is valid and unique
    return 1;
}


// This function validates the email ID
int validateEmail(AddressBook *addressBook, char email[])
{
    // Variables to count @ and .
    int at = 0, dot = 0;

    // Variables to store the positions of @ and .
    int atPos = -1, dotPos = -1;

    // Check every character of the email
    for(int i = 0; email[i] != '\0'; i++)
    {
        // Count @ and store its position
        if(email[i] == '@')
        {
            at++;
            atPos = i;
        }

        // Count . and store its position
        if(email[i] == '.')
        {
            dot++;
            dotPos = i;
        }
    }

    // There must be exactly one @
    if(at != 1)
    {
        printf("Error: Email must contain exactly one @\n");
        return 0;
    }

    // There must be exactly one .
    if(dot != 1)
    {
        printf("Error: Email must contain exactly one .\n");
        return 0;
    }

    // The dot must come after @
    if(dotPos < atPos)
    {
        printf("Error: . must come after @\n");
        return 0;
    }

    // At least one character must be present between @ and .
    if(dotPos - atPos <= 1)
    {
        printf("Error: There must be at least one character between @ and .\n");
        return 0;
    }

    // Email must end with .com
    if(strcmp(email + dotPos, ".com") != 0)
    {
        printf("Error: Email must end with .com\n");
        return 0;
    }

    // Check whether the email already exists
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        // Compare the entered email with existing emails
        if(strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("Error: Email already exists\n");
            return 0;
        }
    }

    // Return 1 when the email is valid and unique
    return 1;
}


// This function creates a new contact
void createContact(AddressBook *addressBook)
{
	char name[50];
    char phone[20];
    char email[50];

    // Store the current contact count as the index of the new contact
    int i=addressBook->contactCount;

    /* the logic to create a Contacts */

    // Keep asking for the name until a valid name is entered
    do
    {
        printf("Enter Name: ");
        scanf(" %[^\n]", name);
    }while(!validateName(name));

    // Copy the valid name into the contact
    strcpy(addressBook->contacts[i].name,name); 

    // Increase the number of contacts
    addressBook->contactCount++;  

    // Keep asking for the phone number until a valid phone is entered
    do
    {
        printf("Enter Phone: ");
        scanf("%s", phone);
    } while(!validatePhone(addressBook, phone));

    // Copy the valid phone number into the contact
    strcpy(addressBook->contacts[i].phone,phone); 

    // Increase the number of contacts
    addressBook->contactCount++;  
 
    // Keep asking for the email until a valid email is entered
    do
    {
        printf("Enter Email: ");
        scanf("%s", email);
    } while(!validateEmail(addressBook, email));

    // Copy the valid email into the contact
    strcpy(addressBook->contacts[i].email,email); 

    // Increase the number of contacts
    addressBook->contactCount++;

    // Save the contacts to the file
    saveContactsToFile(addressBook);
    
    printf("created successfully\n");
    // Save and exit the program
    saveAndExit(addressBook);  
}


// This function searches for contacts
void searchContact(AddressBook *addressBook)
{
    // Stores the user's search choice
    int choice;

    // Arrays to store the search values
    char name[50], phone[20], email[50];

    // Loop variable and variable to track whether a contact was found
    int i, found = 0;

    // Display the search menu
    printf("\nSearch Contacts By\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("4. Exit\n");

    // Read the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the operation based on the selected choice
    switch(choice)
    {
        // Search by name
        case 1:
            printf("Enter Name: ");
            scanf(" %[^\n]", name);

            // Initially assume no contact has been found
            found = 0;

            // Search through all contacts
            for(i = 0; i < addressBook->contactCount; i++)
            {
                // strstr checks whether the entered text exists inside the contact name
                if(strstr(addressBook->contacts[i].name, name) != NULL)
                {
                    // Display the matching contact
                    printf("\n----------------------------\n");
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);

                    // Mark that at least one contact was found
                    found = 1;
                }
            }

            // If no contact matched the search value
            if(found == 0)
            {
                printf("Contact Not Found\n");
            }
            break;

        // Search by phone number
        case 2:
            printf("Enter Phone: ");
            scanf("%s", phone);

            // Reset found status
            found = 0;

            // Search through all contacts
            for(i = 0; i < addressBook->contactCount; i++)
            {
                // Check whether the entered phone text is present
                if(strstr(addressBook->contacts[i].phone, phone) != NULL)
                {
                    // Display the matching contact
                    printf("\n----------------------------\n");
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);

                    // Mark contact as found
                    found = 1;
                }
            }

            // Display message if no match is found
            if(found == 0)
            {
                printf("Contact Not Found\n");
            }
            break;

        // Search by email
        case 3:
            printf("Enter Email: ");
            scanf("%s", email);

            // Reset found status
            found = 0;

            // Search through all contacts
            for(i = 0; i < addressBook->contactCount; i++)
            {
                // Check whether the entered text exists in the email
                if(strstr(addressBook->contacts[i].email, email) != NULL)
                {
                    // Display the matching contact
                    printf("\n----------------------------\n");
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);

                    // Mark contact as found
                    found = 1;
                }
            }

            // Display message if no match is found
            if(found == 0)
            {
                printf("Contact Not Found\n");
            }
            break;

        // Exit the search function
        case 4:
            return;

        // Handle invalid choices
        default:
            printf("Invalid Choice\n");
    }
}


// This function edits an existing contact
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */

    // Stores the method used to find the contact
    int searchChoice;

    // Stores the field the user wants to edit
    int editChoice;

    // Counts the matching contacts
    int found = 0;

    // Stores the selected contact number
    int selected;

    // Stores the search text
    char searchValue[50];

    // Display the edit search menu
    printf("Edit contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");

    // Read the search choice
    printf("Enter your choice: ");
    scanf("%d", &searchChoice);

    // Exit if the user chooses 4
    if(searchChoice == 4)
    {
        return;
    }

    // Read the search value
    printf("Enter search value: ");
    scanf(" %[^\n]", searchValue);

    // Search through every contact
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        // Search by name
        if(searchChoice == 1 &&
           strstr(addressBook->contacts[i].name, searchValue) != NULL)
        {
            // Display the matching contact
            printf("%d. %s %s %s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            // Increase the number of matches
            found++;
        }

        // Search by phone
        else if(searchChoice == 2 &&
                strstr(addressBook->contacts[i].phone, searchValue) != NULL)
        {
            // Display the matching contact
            printf("%d. %s %s %s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            // Increase the number of matches
            found++;
        }

        // Search by email
        else if(searchChoice == 3 &&
                strstr(addressBook->contacts[i].email, searchValue) != NULL)
        {
            // Display the matching contact
            printf("%d. %s %s %s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            // Increase the number of matches
            found++;
        }
    }

    // If there are no matching contacts
    if(found == 0)
    {
        printf("Contact Not Found\n");
        return;
    }

    // Ask the user to select one matching contact
    printf("Enter contact index to edit: ");
    scanf("%d", &selected);

    // Convert the displayed contact number to an array index
    selected = selected - 1;

    // Display the fields that can be edited
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");

    // Read the edit choice
    printf("Enter your choice: ");
    scanf("%d", &editChoice);

    // Perform the selected editing operation
    switch(editChoice)
    {
    // Edit name
    case 1:
    {
        // Temporary array to store the new name
        char name[50];

        // Read the new name
        printf("Enter new name: ");
        scanf(" %[^\n]", name);

        // Validate the new name
        if(validateName(name))
        {
            // Copy the new name into the selected contact
            strcpy(addressBook->contacts[selected].name, name);

            // Display success message
            printf("Name updated successfully\n");
        }

        // Save the updated address book
        saveContactsToFile(addressBook);

        // Exit this case
        break;
    }

    // Edit phone number
    case 2:
    {
        // Temporary array to store the new phone number
        char phone[20];

        // Read the new phone number
        printf("Enter new phone: ");
        scanf("%s", phone);

        // Validate the new phone number
        if(validatePhone(addressBook, phone))
        {
            // Copy the new phone number into the selected contact
            strcpy(addressBook->contacts[selected].phone, phone);

            // Display success message
            printf("Phone updated successfully\n");
        }

        // Save the updated address book
        saveContactsToFile(addressBook);

        // Exit this case
        break;
    }

    // Edit email
    case 3:
    {
        // Temporary array to store the new email
        char email[50];

        // Read the new email
        printf("Enter new email: ");
        scanf("%s", email);

        // Validate the new email
        if(validateEmail(addressBook, email))
        {
            // Copy the new email into the selected contact
            strcpy(addressBook->contacts[selected].email, email);

            // Display success message
            printf("Email updated successfully\n");
        }

        // Save the updated address book
        saveContactsToFile(addressBook);

        // Exit this case
        break;
    }

    // Exit the edit menu
    case 4:
        return;

    // Handle invalid choices
    default:
        printf("Invalid choice\n");
}
}


// This function deletes a contact
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

    // Stores the method used to find the contact
    int searchChoice;

    // Counts the matching contacts
    int found = 0;

    // Stores the selected contact number
    int selected;

    // Stores the search value
    char searchValue[50];

    // Display the delete search menu
    printf("Delete contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");

    // Read the search choice
    printf("Enter your choice: ");
    scanf("%d", &searchChoice);

    // Exit the delete function
    if(searchChoice == 4)
    {
        return;
    }

    // Read the search value
    printf("Enter search value: ");
    scanf(" %[^\n]", searchValue);

    // Search through all contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        // Search by name
        if(searchChoice == 1 &&
           strstr(addressBook->contacts[i].name, searchValue) != NULL)
        {
            // Display the matching contact
            printf("%d. %s %s %s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            // Increase the number of matches
            found++;
        }

        // Search by phone
        else if(searchChoice == 2 &&
                strstr(addressBook->contacts[i].phone, searchValue) != NULL)
        {
            // Display the matching contact
            printf("%d. %s %s %s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            // Increase the number of matches
            found++;
        }

        // Search by email
        else if(searchChoice == 3 &&
                strstr(addressBook->contacts[i].email, searchValue) != NULL)
        {
            // Display the matching contact
            printf("%d. %s %s %s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            // Increase the number of matches
            found++;
        }
    }

    // If no matching contact is found
    if(found == 0)
    {
        printf("Contact Not Found\n");
        return;
    }

    // Ask the user which matching contact should be deleted
    printf("Enter contact index to delete: ");
    scanf("%d", &selected);

    // Convert the displayed number into an array index
    selected = selected - 1;

    // Shift every contact after the deleted contact one position to the left
    for(int i = selected; i < addressBook->contactCount - 1; i++)
    {
        // Copy the next contact into the current position
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    // Reduce the number of contacts by one
    addressBook->contactCount--;

    // Save the updated contact list into the file
    saveContactsToFile(addressBook);

    // Display success message
    printf("Contact deleted successfully\n");
   
}