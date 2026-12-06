# Contact Management System (C++)

**VirtualWorks C++ Programming Internship — Task 5**

A console-based, file-backed Contact Management System written in standard C++. Contact records are stored permanently in `contacts.txt` so data persists across application restarts.

## Project Structure

```text
ContactManagementSystem/
├── main.cpp             # Complete C++ source code
├── contacts.txt         # Persistent pipe-delimited contact data file
├── README.md            # Project documentation and usage guide
└── contact_manager.exe  # Compiled Windows executable (after compilation)
```

## Features

- **Add New Contact**: Collects full name, phone number, email address, and address with input validation, generates a unique Contact ID, and appends the record to `contacts.txt` without overwriting existing records.
- **View All Contacts**: Loads saved contacts from `contacts.txt` and displays them in a dynamically aligned console table.
- **Search Contact**: Supports searching by Contact ID, Name (case-insensitive partial match), or Phone Number.
- **Delete Contact**: Finds a contact by ID, displays its full details, asks for confirmation (`y`/`n`), removes the record while preserving all others, and saves the updated list back to `contacts.txt`.
- **Safe Input & File Handling**: Prevents crashes from non-numeric or empty inputs, validates phone and email formats, prevents duplicate IDs, and handles missing or empty `contacts.txt` files safely.

## Technologies Used

- **Language**: C++ (C++17)
- **Standard Libraries**: `<iostream>`, `<fstream>`, `<string>`, `<vector>`, `<iomanip>`, `<limits>`, `<sstream>`, `<cctype>`
- **Compiler**: GCC / G++ (tested with MinGW-W64 `g++` 8.1.0)

## Compilation & Execution

Navigate to the `ContactManagementSystem` directory and compile using `g++`:

```bash
cd ContactManagementSystem
g++ -std=c++17 -Wall -Wextra -pedantic -static main.cpp -o contact_manager.exe
```

On Linux / macOS:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o contact_manager
./contact_manager
```

On Windows (PowerShell):

```powershell
.\contact_manager.exe
```

> **Note for Code::Blocks MinGW on Windows**: If `g++` is not in your system `PATH`, add `C:\Program Files\CodeBlocks\MinGW\bin` to `PATH` before compiling:
>
> ```powershell
> $env:PATH = "C:\Program Files\CodeBlocks\MinGW\bin;" + $env:PATH
> g++ -std=c++17 -Wall -Wextra -pedantic -static main.cpp -o contact_manager.exe
> ```

## Program Design & Architecture

### Data Structure

```cpp
struct Contact {
    int id;
    string name;
    string phone;
    string email;
    string address;
};
```

### Key Functions

- `initializeDataFile()` — Checks whether `contacts.txt` exists; creates an empty file safely if missing.
- `loadContacts()` — Reads `contacts.txt` using `ifstream`, parses pipe-delimited fields with `stringstream`, skips blank/malformed lines and duplicate IDs, and populates `vector<Contact>`.
- `appendContact()` — Checks for a trailing newline using `fstream` and appends a single new contact using `ofstream` with `ios::app`, preserving all existing records.
- `saveContacts()` — Rewrites `contacts.txt` cleanly using `ofstream` (`ios::trunc`) when updating the list after deletion.
- `addContact()` — Validates name, phone, email, and address, assigns `maxId + 1` via `generateNextId()`, and persists the new record.
- `viewContacts()` — Reloads records from `contacts.txt` and prints an aligned table using `<iomanip>` (`setw`, `left`).
- `searchContact()` — Provides search by Contact ID, case-insensitive Name substring, or Phone Number.
- `deleteContact()` — Locates a contact by ID, displays its details, requires `y`/`n` confirmation, removes only that contact, and updates `contacts.txt` (restoring the in-memory entry if the write fails).
- `main()` — Initializes `contacts.txt`, loads existing records, and runs the menu loop until Exit (`5`) is selected.

## File Storage Format

Each contact is saved as a single line in `contacts.txt` using a pipe (`|`) delimiter:

```text
ID|Name|Phone|Email|Address
```

Example:

```text
1|Rahul Sharma|9876543210|rahul@gmail.com|Chennai
```

- Using `|` as a delimiter allows spaces in full names and addresses while keeping `contacts.txt` human-readable.
- Input validation disallows `|` inside user fields so records are never corrupted.

## Sample Console Output

```text
========================================
       CONTACT MANAGEMENT SYSTEM
========================================
1. Add New Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit
========================================
Enter your choice: 1

--- Add New Contact ---
Enter Full Name: Rahul Sharma
Enter Phone Number: 9876543210
Enter Email Address: rahul@gmail.com
Enter Address: Chennai

Contact added successfully!
Contact ID: 1
Name: Rahul Sharma

========================================
       CONTACT MANAGEMENT SYSTEM
========================================
1. Add New Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit
========================================
Enter your choice: 2

--- All Saved Contacts ---

--------------------------------------------------------------------------------
ID    Name             Phone           Email                   Address          
--------------------------------------------------------------------------------
1     Rahul Sharma     9876543210      rahul@gmail.com         Chennai          
--------------------------------------------------------------------------------
Total contacts: 1

========================================
       CONTACT MANAGEMENT SYSTEM
========================================
1. Add New Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit
========================================
Enter your choice: 3

--- Search Contact ---
1. Search by Contact ID
2. Search by Name
3. Search by Phone Number
4. Back to Main Menu
Enter search option (1-4): 2
Enter Name (or part of name) to search: rahul

Found 1 matching contact(s):
----------------------------------------
Contact ID: 1
Name:       Rahul Sharma
Phone:      9876543210
Email:      rahul@gmail.com
Address:    Chennai
----------------------------------------

========================================
       CONTACT MANAGEMENT SYSTEM
========================================
1. Add New Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit
========================================
Enter your choice: 4

--- Delete Contact ---
Enter Contact ID to delete: 1

Contact found:
----------------------------------------
Contact ID: 1
Name:       Rahul Sharma
Phone:      9876543210
Email:      rahul@gmail.com
Address:    Chennai
----------------------------------------
Are you sure you want to delete this contact? (y/n): y

Contact deleted successfully!

========================================
       CONTACT MANAGEMENT SYSTEM
========================================
1. Add New Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit
========================================
Enter your choice: 5

Thank you for using the Contact Management System.
All contacts have been safely preserved. Goodbye!
```
