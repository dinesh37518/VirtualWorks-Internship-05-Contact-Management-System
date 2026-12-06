<div align="center">

# 📇 CONTACT MANAGEMENT SYSTEM

### *"A Simple and Efficient Contact Organizer Built with C++"*

[![C++](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![File Handling](https://img.shields.io/badge/Storage-File%20Handling-2EA44F?style=for-the-badge)](ContactManagementSystem/contacts.txt)
[![Console Application](https://img.shields.io/badge/Interface-Console%20Application-4B5563?style=for-the-badge)](#application-preview)
[![Internship Project](https://img.shields.io/badge/VirtualWorks-Internship%20Task%205-F59E0B?style=for-the-badge)](#author-and-internship-information)

</div>

---

## 📖 Project Overview

The **Contact Management System** is a menu-driven, console-based C++ application developed for **Task 5** of the **VirtualWorks C++ Programming Internship**. It manages personal and professional contact records in memory using `std::vector<Contact>` while keeping all data permanently synchronized with a local text file (`contacts.txt`).

Users can:

- ➕ **Add new contacts** with full name, phone number, email address, and street/city address.
- 📋 **View all saved contacts** in a cleanly aligned console table.
- 🔍 **Search contacts** by Contact ID, Name (case-insensitive partial match), or Phone Number.
- 🗑️ **Delete existing contacts** safely after reviewing contact details and confirming removal.
- 💾 **Store and retrieve records permanently** across application restarts using C++ file handling.

---

## ✨ Key Features

- **Add Contact**: Prompts for contact details, assigns an auto-generated unique Contact ID, and appends the new record to `contacts.txt` without overwriting existing records.
- **View All Contacts**: Reloads records from `contacts.txt` and displays them in a dynamically sized ASCII table with `ID`, `Name`, `Phone`, `Email`, and `Address` columns.
- **Search Contact**: Offers dedicated search options by Contact ID, case-insensitive Name substring, or Phone Number substring, with clear handling when no matches exist.
- **Delete Contact**: Looks up a record by ID, displays full details, requires explicit `y`/`n` confirmation, removes only the selected contact, and preserves all remaining records.
- **Permanent File Storage**: Saves records in a consistent pipe-delimited (`|`) format in `contacts.txt`, handling spaces in names and addresses cleanly.
- **Automatic Contact Loading**: Automatically initializes `contacts.txt` if missing and loads existing contacts when the application starts.
- **Unique Contact IDs**: Generates sequential IDs based on `maxId + 1` and verifies uniqueness so deleted IDs do not cause collisions.
- **Input Validation**: Rejects empty fields, `|` delimiter characters in user input, malformed phone numbers, invalid emails, out-of-range menu choices, and non-numeric IDs without crashing.
- **Interactive Menu System**: Runs an organized, continuously looping console menu until the user selects **Exit**.

---

<a id="application-preview"></a>

## 🖥️ Application Preview

### Main Menu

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
Enter your choice:
```

### Adding a Contact

```text
--- Add New Contact ---
Enter Full Name: Rahul Sharma
Enter Phone Number: 9876543210
Enter Email Address: rahul@gmail.com
Enter Address: Chennai

Contact added successfully!
Contact ID: 1
Name: Rahul Sharma
```

### Viewing All Contacts

```text
--- All Saved Contacts ---

--------------------------------------------------------------------------------
ID    Name             Phone           Email                   Address
--------------------------------------------------------------------------------
1     Rahul Sharma     9876543210      rahul@gmail.com         Chennai
2     Priya Nair       +91 9123456789  priya.nair@example.com  Bengaluru
--------------------------------------------------------------------------------
Total contacts: 2
```

### Searching for a Contact

```text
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
```

---

## 🛠️ Technology Stack

| Technology | Purpose |
| :--- | :--- |
| **C++** | Main programming language (`C++17`, compatible with `C++98`/`C++11`) |
| **`<iostream>`** | Console input and output (`std::cin`, `std::cout`, `std::cerr`) |
| **`<fstream>`** | File storage and retrieval (`std::ifstream`, `std::ofstream`, `std::fstream`) |
| **`<string>`** | Storing and manipulating contact names, phones, emails, and addresses |
| **`<vector>`** | Dynamic in-memory management of `Contact` records |
| **`<iomanip>`** | Column alignment and formatted table output (`std::setw`, `std::left`) |
| **`<limits>`** | Numeric overflow checks and input stream clearing (`std::numeric_limits`) |
| **`<sstream>`** | Parsing pipe-delimited records and integer-to-string formatting |
| **`<cctype>` & `<cstddef>`** | Character validation (`std::isdigit`, `std::tolower`) and `ptrdiff_t` |
| **G++ (MinGW-W64)** | Compilation of `main.cpp` into the standalone console executable |

---

## 🧩 Application Modules

### 1. Contact Creation
Implemented in `addContact()`, `generateNextId()`, `readNonEmptyField()`, `isValidPhone()`, and `isValidEmail()`.
- Syncs with `contacts.txt`, computes a unique ID (`maxId + 1`), validates non-empty name/address, 7–15 digit phone numbers (optional leading `+`, spaces, or `-`), and basic `local@domain.tld` email format, and appends the record permanently.

### 2. Contact Display
Implemented in `viewContacts()`, `displayContactsTable()`, and `displayContactDetails()`.
- Reloads all saved records from `contacts.txt`, calculates column widths dynamically so long values remain aligned, and prints a formatted table (or an informative empty-list message).

### 3. Contact Search
Implemented in `searchContact()`, `toLower()`, and `readPositiveId()`.
- Lets users search by exact **Contact ID**, case-insensitive **Name** substring, or **Phone Number** substring, displaying every matching contact in detail or notifying when no match is found.

### 4. Contact Deletion
Implemented in `deleteContact()`, `readConfirmation()`, and `saveContacts()`.
- Prompts for a Contact ID, displays the located contact, requires explicit `y`/`n` confirmation, removes the record from `vector<Contact>`, rewrites `contacts.txt`, and restores the in-memory record if writing fails.

### 5. File Storage and Retrieval
Implemented in `initializeDataFile()`, `loadContacts()`, `appendContact()`, and `saveContacts()`.
- Ensures `contacts.txt` exists at startup, safely parses records on load (ignoring blank lines, malformed lines, or duplicate IDs), appends new records safely, and updates the file on deletion.

---

## 🏗️ System Architecture

```mermaid
flowchart TD
    A["User Starts Application (main)"] --> B["Initialize & Load contacts.txt"]
    B --> C["Display Main Menu"]
    C --> D{"User Choice (1-5)"}
    D -->|1| E["addContact(): Validate Input & Generate ID"]
    D -->|2| F["viewContacts(): Read File & Format Table"]
    D -->|3| G["searchContact(): Search by ID / Name / Phone"]
    D -->|4| H["deleteContact(): Locate ID & Confirm (y/n)"]
    D -->|5| I["Exit Application Safely"]
    E --> J["appendContact(): Append Record to contacts.txt"]
    F --> K["Display Results"]
    G --> K
    H -->|Confirmed| L["saveContacts(): Update contacts.txt"]
    H -->|Cancelled / Not Found| K
    J --> K
    L --> K
    K --> C
```

---

## 📁 Project Structure

```text
VirtualWorks-Internship-05-Contact-Management-System/
├── .gitignore
├── README.md
└── ContactManagementSystem/
    ├── main.cpp       # Complete modular C++ source code
    ├── contacts.txt   # Persistent pipe-delimited contact storage file
    └── README.md      # Project documentation
```

- **`main.cpp`**: Contains `struct Contact`, input validation helpers, file I/O functions, menu handlers, and `main()`.
- **`contacts.txt`**: Stores saved contact records permanently across runs (initialized empty with no pre-populated fake records).
- **`README.md`**: Complete technical and usage documentation for the project.

---

## 💾 File Handling and Permanent Storage

Contacts are stored in **`contacts.txt`** using a consistent pipe-delimited (`|`) line format:

```text
ID|Name|Phone|Email|Address
```

Example record:

```text
1|Rahul Sharma|9876543210|rahul@gmail.com|Chennai
```

How persistence works in `main.cpp`:

1. **Startup Initialization & Loading**: `initializeDataFile()` checks whether `contacts.txt` exists and creates an empty file if missing. `loadContacts()` opens the file with `std::ifstream`, parses each line using `std::stringstream` and `std::getline(..., '|')`, skips blank/malformed lines and duplicate IDs, and populates `vector<Contact>`.
2. **Preserving Existing Contacts on Add**: `appendContact()` inspects the end of `contacts.txt` using `std::fstream` to ensure a trailing newline exists, then appends only the new contact via `std::ofstream(filename.c_str(), ios::app)` without overwriting existing records.
3. **Removing Deleted Records Safely**: `deleteContact()` confirms deletion, removes the selected item from `vector<Contact>`, and calls `saveContacts()`, which writes all remaining records using `std::ofstream(filename.c_str(), ios::trunc)`. If writing fails, the backed-up record is restored in memory.
4. **Persistence Across Restarts**: Because every add and delete operation updates `contacts.txt` immediately on disk, closing and restarting the program reloads all saved contacts automatically.
5. **Delimiter Protection**: Input validation rejects `|` in user-entered fields so spaces in names and addresses work safely without corrupting the pipe-delimited format.

---

## ⚙️ Installation and Execution

### 1. Clone the Repository

```bash
git clone https://github.com/dinesh37518/VirtualWorks-Internship-05-Contact-Management-System.git
```

### 2. Navigate into the Project Directory

```bash
cd VirtualWorks-Internship-05-Contact-Management-System/ContactManagementSystem
```

### 3. Compile with G++

```bash
g++ -std=c++17 main.cpp -o contact_manager
```

*(On Windows with MinGW, you can add `-static` to bundle runtime libraries into a standalone executable:)*

```powershell
g++ -std=c++17 -static main.cpp -o contact_manager.exe
```

### 4. Run the Application

- **Windows (PowerShell / CMD)**:

  ```powershell
  .\contact_manager.exe
  ```

- **Linux / macOS**:

  ```bash
  ./contact_manager
  ```

---

## 📘 How to Use

1. **Launch the application** from the `ContactManagementSystem` directory so `contacts.txt` is read and updated in the project folder.
2. **Add a contact**: Enter `1` at the Main Menu and provide a valid Full Name, Phone Number, Email Address, and Address.
3. **View contacts**: Enter `2` to load and view all saved contacts in a formatted table.
4. **Search for a contact**: Enter `3`, choose search by **Contact ID (`1`)**, **Name (`2`)**, or **Phone Number (`3`)**, and enter your search term.
5. **Delete a contact**: Enter `4`, provide the Contact ID, verify the displayed contact details, and enter `y` to confirm (or `n` to cancel).
6. **Exit**: Enter `5` to exit safely with all contacts preserved in `contacts.txt`.

---

## 🧪 Testing

| Test Scenario | Expected Result |
| :--- | :--- |
| **Add contact** | Contact saved successfully with a unique ID and appended to `contacts.txt` |
| **View contacts** | All saved contacts displayed in an aligned table (or empty-list message if none) |
| **Search existing contact** | Matching contact(s) displayed for ID, case-insensitive Name, or Phone search |
| **Search nonexistent contact** | `"No matching contact found."` message displayed |
| **Delete contact** | Confirmation prompted (`y`/`n`); confirmed contact removed while others stay intact |
| **Restart application** | Previously saved contacts retrieved automatically from `contacts.txt` |
| **Invalid input** | Appropriate error message displayed and user re-prompted without crashing |

---

## 📚 C++ Concepts Used

- **Structures (`struct`)**: Groups each contact's `id`, `name`, `phone`, `email`, and `address` inside `struct Contact`.
- **Modular Functions**: Separates validation, file I/O, formatting, and menu operations into single-purpose functions.
- **Vectors (`std::vector`)**: Stores and manages dynamic lists of `Contact` records in memory.
- **File Handling (`ifstream`, `ofstream`, `fstream`)**: Reads, appends, and updates `contacts.txt` for permanent storage.
- **String Handling**: Uses `std::string`, `std::stringstream`, and `std::ostringstream` for trimming, case-insensitive comparison, delimiter checking, and record parsing.
- **Loops & Conditionals**: Drives the interactive menu loop, search filtering, record iteration, and validation prompts.
- **Input Validation**: Uses `<limits>` (`numeric_limits`) and `<cctype>` (`isdigit`, `tolower`) to guard against invalid types, integer overflow, empty inputs, and malformed phone numbers or emails.

---

## 🎓 Learning Outcomes

Building this project reinforces core C++ software engineering fundamentals:

- Designing a clean record schema (`struct Contact`) and serializing/deserializing structured text records reliably.
- Managing persistent storage with `std::ifstream`, `std::ofstream`, and `std::fstream` without overwriting or corrupting existing data.
- Handling real-world console input edge cases safely (spaces in names/addresses, invalid menu options, integer overflow, and stream EOF).
- Organizing a multi-feature console program into clean, reusable functions suitable for portfolio and internship evaluation.

---

## 🚀 Future Improvements

The following enhancements are not currently implemented and can be added in future versions:

- **Edit Contact**: Update an existing contact's name, phone number, email, or address by Contact ID.
- **Import and Export Contacts**: Support importing from and exporting to CSV or vCard formats.
- **Contact Sorting**: Sort displayed contacts alphabetically by name or numerically by ID.
- **Advanced Search Filters**: Search across multiple fields or filter by city/domain.
- **Graphical User Interface**: Build a desktop GUI using Qt or Dear ImGui.
- **Contact Group Management**: Categorize contacts into groups such as Family, Friends, or Work.

---

<a id="author-and-internship-information"></a>

## 👨‍💻 Author and Internship Information

- **Author:** [@dinesh37518](https://github.com/dinesh37518)
- **GitHub Profile:** https://github.com/dinesh37518
- **Project:** Contact Management System
- **Internship:** C++ Programming Internship
- **Organization:** VirtualWorks
- **Programming Language:** C++
