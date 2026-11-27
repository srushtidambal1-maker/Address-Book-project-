# Address Book Management System

A command-line **Address Book** application written in **C** using structures, pointers, and file handling for persistent contact management.

## Features
- **Add Contact:** Stores new contacts with input validation for unique phone numbers, valid email formatting, and non-duplicate entries.
- **Search Contact:** Looks up contacts by name, phone number, or email ID.
- **Edit Contact:** Updates existing contact details (name, phone number, or email) after locating the matching record.
- **Delete Contact:** Removes selected records from the address book and shifts remaining entries cleanly.
- **List Contacts:** Displays all saved contacts in a clean, formatted table.
- **Save & Exit:** Persists all contact records to a `.csv` / `.txt` file so data is retained across program runs.

## Technical Implementation
- **Data Representation:** Uses nested C `struct` definitions (`Contact` and `AddressBook`) to organize contact fields and track total entry count.
- **Input Validation:** Verifies 10-digit numeric phone numbers, `@` and `.com` email syntax, and duplicate checks before saving.
- **Persistent Storage:** Reads existing records into memory on startup and writes updated records back to disk using standard file I/O (`fopen`, `fscanf`, `fprintf`).

## Build & Run
Compile using `gcc` on Linux/WSL:

```bash
gcc *.c -o address_book
./address_book
