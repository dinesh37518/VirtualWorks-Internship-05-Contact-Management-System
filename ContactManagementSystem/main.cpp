#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Constant for the permanent storage file
const string DATA_FILE = "contacts.txt";

// Structure to represent a single contact record
struct Contact {
    int id;
    string name;
    string phone;
    string email;
    string address;
};

// -------------------- Utility & Validation Helpers --------------------

// Removes leading and trailing whitespace characters
string trim(const string& text) {
    const string whitespace = " \t\r\n";
    size_t start = text.find_first_not_of(whitespace);
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

// Converts a string to lowercase for case-insensitive comparisons
string toLower(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.length(); ++i) {
        result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

// Checks whether a string contains the file delimiter '|'
bool containsDelimiter(const string& text) {
    return text.find('|') != string::npos;
}

// Parses a positive integer safely without crashing on bad input or overflow
bool parsePositiveInt(const string& input, int& value) {
    string cleaned = trim(input);
    if (cleaned.empty()) {
        return false;
    }

    long long parsed = 0;
    for (size_t i = 0; i < cleaned.length(); ++i) {
        if (!isdigit(static_cast<unsigned char>(cleaned[i]))) {
            return false;
        }
        int digit = cleaned[i] - '0';
        if (parsed > (numeric_limits<int>::max() - digit) / 10) {
            return false; // Integer overflow
        }
        parsed = parsed * 10 + digit;
    }

    if (parsed <= 0) {
        return false;
    }

    value = static_cast<int>(parsed);
    return true;
}

// Validates phone numbers: optional leading '+', digits/spaces/hyphens, 7 to 15 digits
bool isValidPhone(const string& phone) {
    string cleaned = trim(phone);
    if (cleaned.empty() || containsDelimiter(cleaned)) {
        return false;
    }

    int digitCount = 0;
    for (size_t i = 0; i < cleaned.length(); ++i) {
        unsigned char ch = static_cast<unsigned char>(cleaned[i]);
        if (isdigit(ch)) {
            ++digitCount;
        } else if (ch == '+' && i == 0) {
            continue;
        } else if (ch == ' ' || ch == '-') {
            continue;
        } else {
            return false;
        }
    }

    return digitCount >= 7 && digitCount <= 15;
}

// Validates basic email format (local@domain.tld, no spaces or delimiter)
bool isValidEmail(const string& email) {
    string cleaned = trim(email);
    if (cleaned.empty() || containsDelimiter(cleaned)) {
        return false;
    }

    if (cleaned.find(' ') != string::npos || cleaned.find('\t') != string::npos) {
        return false;
    }

    size_t atPos = cleaned.find('@');
    if (atPos == string::npos || atPos == 0 || atPos == cleaned.length() - 1) {
        return false;
    }

    // Reject multiple '@' symbols
    if (cleaned.find('@', atPos + 1) != string::npos) {
        return false;
    }

    string localPart = cleaned.substr(0, atPos);
    string domainPart = cleaned.substr(atPos + 1);

    size_t dotPos = domainPart.find('.');
    if (dotPos == string::npos || dotPos == 0 || domainPart.back() == '.') {
        return false;
    }

    if (localPart.front() == '.' || localPart.back() == '.') {
        return false;
    }

    if (cleaned.find("..") != string::npos) {
        return false;
    }

    return true;
}

// Checks whether a contact ID already exists in the list
bool idExists(const vector<Contact>& contacts, int id) {
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (contacts[i].id == id) {
            return true;
        }
    }
    return false;
}

// Generates a unique contact ID greater than any existing ID
int generateNextId(const vector<Contact>& contacts) {
    int maxId = 0;
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (contacts[i].id > maxId) {
            maxId = contacts[i].id;
        }
    }
    int nextId = maxId + 1;
    while (idExists(contacts, nextId)) {
        ++nextId;
    }
    return nextId;
}

// -------------------- Safe Console Input Helpers --------------------

// Clears any leftover error state or buffered characters from std::cin
void resetInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads a line safely and handles unexpected EOF
bool readLineSafe(string& line) {
    if (!getline(cin, line)) {
        if (cin.fail() && !cin.eof()) {
            resetInputStream();
        }
        return false;
    }
    return true;
}

// Reads a validated integer within [minVal, maxVal]
bool readValidatedInt(const string& prompt, int minVal, int maxVal, int& outValue) {
    string input;
    while (true) {
        cout << prompt;
        if (!readLineSafe(input)) {
            return false;
        }

        int parsed = 0;
        if (parsePositiveInt(input, parsed) && parsed >= minVal && parsed <= maxVal) {
            outValue = parsed;
            return true;
        }

        cout << "Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// Reads a positive integer (used for Contact IDs)
bool readPositiveId(const string& prompt, int& outId) {
    return readValidatedInt(prompt, 1, numeric_limits<int>::max(), outId);
}

// Reads a non-empty text field without the '|' delimiter
bool readNonEmptyField(const string& prompt, const string& fieldName, string& outValue) {
    string input;
    while (true) {
        cout << prompt;
        if (!readLineSafe(input)) {
            return false;
        }

        string cleaned = trim(input);
        if (cleaned.empty()) {
            cout << fieldName << " cannot be empty. Please try again.\n";
            continue;
        }
        if (containsDelimiter(cleaned)) {
            cout << fieldName << " cannot contain the '|' character. Please try again.\n";
            continue;
        }

        outValue = cleaned;
        return true;
    }
}

// Reads a yes/no confirmation safely
bool readConfirmation(const string& prompt, bool& confirmed) {
    string input;
    while (true) {
        cout << prompt;
        if (!readLineSafe(input)) {
            return false;
        }

        string answer = toLower(trim(input));
        if (answer == "y" || answer == "yes") {
            confirmed = true;
            return true;
        }
        if (answer == "n" || answer == "no") {
            confirmed = false;
            return true;
        }

        cout << "Invalid choice. Please enter 'y' for yes or 'n' for no.\n";
    }
}

// -------------------- File Handling Functions --------------------

// Creates the data file safely if it does not exist yet
bool initializeDataFile(const string& filename) {
    ifstream checkFile(filename);
    if (checkFile.is_open()) {
        checkFile.close();
        return true;
    }

    ofstream createFile(filename);
    if (!createFile.is_open()) {
        cerr << "Error: Unable to create data file '" << filename << "'.\n";
        return false;
    }
    createFile.close();
    return true;
}

// Loads all contact records from the data file into the vector
bool loadContacts(vector<Contact>& contacts, const string& filename) {
    contacts.clear();

    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error: Unable to open '" << filename << "' for reading.\n";
        return false;
    }

    string line;
    int lineNumber = 0;
    while (getline(inFile, line)) {
        ++lineNumber;
        string cleanedLine = trim(line);
        if (cleanedLine.empty()) {
            continue;
        }

        stringstream ss(cleanedLine);
        string idStr, name, phone, email, address;

        if (!getline(ss, idStr, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, phone, '|') ||
            !getline(ss, email, '|') ||
            !getline(ss, address)) {
            cerr << "Warning: Skipping malformed record at line " << lineNumber << ".\n";
            continue;
        }

        int parsedId = 0;
        if (!parsePositiveInt(idStr, parsedId)) {
            cerr << "Warning: Skipping record with invalid ID at line " << lineNumber << ".\n";
            continue;
        }

        if (idExists(contacts, parsedId)) {
            cerr << "Warning: Skipping duplicate contact ID " << parsedId
                 << " at line " << lineNumber << ".\n";
            continue;
        }

        Contact c;
        c.id = parsedId;
        c.name = trim(name);
        c.phone = trim(phone);
        c.email = trim(email);
        c.address = trim(address);
        contacts.push_back(c);
    }

    inFile.close();
    return true;
}

// Writes the full contact list to the file (used after deleting a record)
bool saveContacts(const vector<Contact>& contacts, const string& filename) {
    ofstream outFile(filename, ios::trunc);
    if (!outFile.is_open()) {
        cerr << "Error: Unable to open '" << filename << "' for writing.\n";
        return false;
    }

    for (size_t i = 0; i < contacts.size(); ++i) {
        outFile << contacts[i].id << "|"
                << contacts[i].name << "|"
                << contacts[i].phone << "|"
                << contacts[i].email << "|"
                << contacts[i].address << "\n";

        if (!outFile) {
            cerr << "Error: Failed while writing contact records to '" << filename << "'.\n";
            outFile.close();
            return false;
        }
    }

    outFile.close();
    return true;
}

// Appends a single new contact to the file without overwriting existing records
bool appendContact(const Contact& contact, const string& filename) {
    // Check if the existing file is non-empty and lacks a trailing newline
    bool needsNewline = false;
    fstream checkStream(filename, ios::in | ios::binary);
    if (checkStream.is_open()) {
        checkStream.seekg(0, ios::end);
        streampos fileSize = checkStream.tellg();
        if (fileSize > 0) {
            checkStream.seekg(-1, ios::end);
            char lastChar = '\0';
            if (checkStream.get(lastChar) && lastChar != '\n') {
                needsNewline = true;
            }
        }
        checkStream.close();
    }

    ofstream outFile(filename, ios::app);
    if (!outFile.is_open()) {
        cerr << "Error: Unable to open '" << filename << "' for appending.\n";
        return false;
    }

    if (needsNewline) {
        outFile << "\n";
    }

    outFile << contact.id << "|"
            << contact.name << "|"
            << contact.phone << "|"
            << contact.email << "|"
            << contact.address << "\n";

    if (!outFile) {
        cerr << "Error: Failed to save the new contact to '" << filename << "'.\n";
        outFile.close();
        return false;
    }

    outFile.close();
    return true;
}

// -------------------- Display Functions --------------------

void displayMainMenu() {
    cout << "\n========================================\n"
         << "       CONTACT MANAGEMENT SYSTEM\n"
         << "========================================\n"
         << "1. Add New Contact\n"
         << "2. View All Contacts\n"
         << "3. Search Contact\n"
         << "4. Delete Contact\n"
         << "5. Exit\n"
         << "========================================\n";
}

void displayContactDetails(const Contact& contact) {
    cout << "Contact ID: " << contact.id << "\n"
         << "Name:       " << contact.name << "\n"
         << "Phone:      " << contact.phone << "\n"
         << "Email:      " << contact.email << "\n"
         << "Address:    " << contact.address << "\n";
}

void displayContactsTable(const vector<Contact>& contacts) {
    size_t idWidth = 4;
    size_t nameWidth = 15;
    size_t phoneWidth = 14;
    size_t emailWidth = 22;
    size_t addressWidth = 15;

    for (size_t i = 0; i < contacts.size(); ++i) {
        string idStr = to_string(contacts[i].id);
        if (idStr.length() > idWidth) idWidth = idStr.length();
        if (contacts[i].name.length() > nameWidth) nameWidth = contacts[i].name.length();
        if (contacts[i].phone.length() > phoneWidth) phoneWidth = contacts[i].phone.length();
        if (contacts[i].email.length() > emailWidth) emailWidth = contacts[i].email.length();
        if (contacts[i].address.length() > addressWidth) addressWidth = contacts[i].address.length();
    }

    // Add spacing padding between columns
    idWidth += 2;
    nameWidth += 2;
    phoneWidth += 2;
    emailWidth += 2;
    addressWidth += 2;

    size_t totalWidth = idWidth + nameWidth + phoneWidth + emailWidth + addressWidth;
    string divider(totalWidth, '-');

    cout << "\n" << divider << "\n";
    cout << left
         << setw(static_cast<int>(idWidth)) << "ID"
         << setw(static_cast<int>(nameWidth)) << "Name"
         << setw(static_cast<int>(phoneWidth)) << "Phone"
         << setw(static_cast<int>(emailWidth)) << "Email"
         << setw(static_cast<int>(addressWidth)) << "Address"
         << "\n";
    cout << divider << "\n";

    for (size_t i = 0; i < contacts.size(); ++i) {
        cout << left
             << setw(static_cast<int>(idWidth)) << contacts[i].id
             << setw(static_cast<int>(nameWidth)) << contacts[i].name
             << setw(static_cast<int>(phoneWidth)) << contacts[i].phone
             << setw(static_cast<int>(emailWidth)) << contacts[i].email
             << setw(static_cast<int>(addressWidth)) << contacts[i].address
             << "\n";
    }

    cout << divider << "\n";
    cout << "Total contacts: " << contacts.size() << "\n";
}

// -------------------- Core Feature Functions --------------------

void addContact(vector<Contact>& contacts, const string& filename) {
    cout << "\n--- Add New Contact ---\n";

    // Sync with file before generating the next unique ID
    loadContacts(contacts, filename);

    Contact newContact;
    newContact.id = generateNextId(contacts);

    if (!readNonEmptyField("Enter Full Name: ", "Full Name", newContact.name)) {
        return;
    }

    while (true) {
        string phoneInput;
        cout << "Enter Phone Number: ";
        if (!readLineSafe(phoneInput)) {
            return;
        }
        string cleanedPhone = trim(phoneInput);
        if (isValidPhone(cleanedPhone)) {
            newContact.phone = cleanedPhone;
            break;
        }
        cout << "Invalid phone number. Enter 7 to 15 digits (optional leading '+' or '-' / spaces).\n";
    }

    while (true) {
        string emailInput;
        cout << "Enter Email Address: ";
        if (!readLineSafe(emailInput)) {
            return;
        }
        string cleanedEmail = trim(emailInput);
        if (isValidEmail(cleanedEmail)) {
            newContact.email = cleanedEmail;
            break;
        }
        cout << "Invalid email format. Please enter a valid email (e.g., rahul@gmail.com).\n";
    }

    if (!readNonEmptyField("Enter Address: ", "Address", newContact.address)) {
        return;
    }

    if (appendContact(newContact, filename)) {
        contacts.push_back(newContact);
        cout << "\nContact added successfully!\n";
        cout << "Contact ID: " << newContact.id << "\n";
        cout << "Name: " << newContact.name << "\n";
    } else {
        cout << "\nFailed to save contact permanently.\n";
    }
}

void viewContacts(vector<Contact>& contacts, const string& filename) {
    cout << "\n--- All Saved Contacts ---\n";

    if (!loadContacts(contacts, filename)) {
        return;
    }

    if (contacts.empty()) {
        cout << "No contacts found. The contact list is empty.\n";
        return;
    }

    displayContactsTable(contacts);
}

void searchContact(vector<Contact>& contacts, const string& filename) {
    cout << "\n--- Search Contact ---\n";

    if (!loadContacts(contacts, filename)) {
        return;
    }

    if (contacts.empty()) {
        cout << "No contacts found. The contact list is empty.\n";
        return;
    }

    cout << "1. Search by Contact ID\n"
         << "2. Search by Name\n"
         << "3. Search by Phone Number\n"
         << "4. Back to Main Menu\n";

    int searchChoice = 0;
    if (!readValidatedInt("Enter search option (1-4): ", 1, 4, searchChoice)) {
        return;
    }

    if (searchChoice == 4) {
        return;
    }

    vector<Contact> matches;

    if (searchChoice == 1) {
        int targetId = 0;
        if (!readPositiveId("Enter Contact ID to search: ", targetId)) {
            return;
        }
        for (size_t i = 0; i < contacts.size(); ++i) {
            if (contacts[i].id == targetId) {
                matches.push_back(contacts[i]);
            }
        }
    } else if (searchChoice == 2) {
        string query;
        if (!readNonEmptyField("Enter Name (or part of name) to search: ", "Search term", query)) {
            return;
        }
        string lowerQuery = toLower(query);
        for (size_t i = 0; i < contacts.size(); ++i) {
            if (toLower(contacts[i].name).find(lowerQuery) != string::npos) {
                matches.push_back(contacts[i]);
            }
        }
    } else if (searchChoice == 3) {
        string query;
        if (!readNonEmptyField("Enter Phone Number to search: ", "Phone number", query)) {
            return;
        }
        for (size_t i = 0; i < contacts.size(); ++i) {
            if (contacts[i].phone.find(query) != string::npos) {
                matches.push_back(contacts[i]);
            }
        }
    }

    if (matches.empty()) {
        cout << "\nNo matching contact found.\n";
        return;
    }

    cout << "\nFound " << matches.size() << " matching contact(s):\n";
    for (size_t i = 0; i < matches.size(); ++i) {
        cout << "----------------------------------------\n";
        displayContactDetails(matches[i]);
    }
    cout << "----------------------------------------\n";
}

void deleteContact(vector<Contact>& contacts, const string& filename) {
    cout << "\n--- Delete Contact ---\n";

    if (!loadContacts(contacts, filename)) {
        return;
    }

    if (contacts.empty()) {
        cout << "No contacts found. The contact list is empty.\n";
        return;
    }

    int targetId = 0;
    if (!readPositiveId("Enter Contact ID to delete: ", targetId)) {
        return;
    }

    size_t matchIndex = contacts.size();
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (contacts[i].id == targetId) {
            matchIndex = i;
            break;
        }
    }

    if (matchIndex == contacts.size()) {
        cout << "\nContact with ID " << targetId << " was not found.\n";
        return;
    }

    cout << "\nContact found:\n"
         << "----------------------------------------\n";
    displayContactDetails(contacts[matchIndex]);
    cout << "----------------------------------------\n";

    bool confirmed = false;
    if (!readConfirmation("Are you sure you want to delete this contact? (y/n): ", confirmed)) {
        return;
    }

    if (!confirmed) {
        cout << "\nDeletion cancelled. Contact was not removed.\n";
        return;
    }

    Contact backup = contacts[matchIndex];
    contacts.erase(contacts.begin() + static_cast<ptrdiff_t>(matchIndex));

    if (saveContacts(contacts, filename)) {
        cout << "\nContact deleted successfully!\n";
    } else {
        // Restore in-memory vector if disk update failed
        contacts.insert(contacts.begin() + static_cast<ptrdiff_t>(matchIndex), backup);
        cout << "\nError: Could not update the data file. Contact was not deleted.\n";
    }
}

// -------------------- Application Entry Point --------------------

int main() {
    vector<Contact> contacts;

    if (!initializeDataFile(DATA_FILE)) {
        cout << "Failed to initialize storage file. Exiting.\n";
        return 1;
    }

    loadContacts(contacts, DATA_FILE);

    int choice = 0;
    while (true) {
        displayMainMenu();
        if (!readValidatedInt("Enter your choice: ", 1, 5, choice)) {
            cout << "\nInput stream closed. Exiting safely.\n";
            break;
        }

        switch (choice) {
            case 1:
                addContact(contacts, DATA_FILE);
                break;
            case 2:
                viewContacts(contacts, DATA_FILE);
                break;
            case 3:
                searchContact(contacts, DATA_FILE);
                break;
            case 4:
                deleteContact(contacts, DATA_FILE);
                break;
            case 5:
                cout << "\nThank you for using the Contact Management System.\n"
                     << "All contacts have been safely preserved. Goodbye!\n";
                return 0;
        }
    }

    return 0;
}
