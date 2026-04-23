#include <conio.h>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <io.h>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "data.txt";
const string MASTER_FILE = "master.txt";
const char DELIMITER = '|';
const int XOR_KEY = 5;
const size_t MIN_PASSWORD_LENGTH = 8;
const size_t SALT_LENGTH = 6;
const string SALT_CHARACTERS = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!@#$%^&*_-+=";

string xorCipher(const string& text, int key) {
    string result = text;

    for (char& character : result) {
        character = character ^ key;
    }

    return result;
}

string toHex(const string& text) {
    stringstream stream;
    stream << hex << setfill('0');

    for (unsigned char character : text) {
        stream << setw(2) << static_cast<int>(character);
    }

    return stream.str();
}

bool isHexString(const string& text) {
    if (text.empty() || text.length() % 2 != 0) {
        return false;
    }

    for (unsigned char character : text) {
        if (!isxdigit(character)) {
            return false;
        }
    }

    return true;
}

string fromHex(const string& hexText) {
    if (!isHexString(hexText)) {
        throw invalid_argument("Invalid hexadecimal text.");
    }

    string result;

    for (size_t index = 0; index < hexText.length(); index += 2) {
        const string byteText = hexText.substr(index, 2);
        const char value = static_cast<char>(stoi(byteText, nullptr, 16));
        result.push_back(value);
    }

    return result;
}

string trim(const string& text) {
    const string whitespace = " \t\r\n";
    const size_t start = text.find_first_not_of(whitespace);

    if (start == string::npos) {
        return "";
    }

    const size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

bool containsFileBreakingCharacters(const string& text) {
    return text.find(DELIMITER) != string::npos
        || text.find('\n') != string::npos
        || text.find('\r') != string::npos;
}

bool endsWith(const string& text, const string& suffix) {
    if (suffix.length() > text.length()) {
        return false;
    }

    return text.compare(text.length() - suffix.length(), suffix.length(), suffix) == 0;
}

vector<string> splitLine(const string& text, char delimiter) {
    vector<string> parts;
    stringstream stream(text);
    string part;

    while (getline(stream, part, delimiter)) {
        parts.push_back(part);
    }

    return parts;
}

string generateSalt(size_t length = SALT_LENGTH) {
    static random_device randomDevice;
    static mt19937 generator(randomDevice());
    uniform_int_distribution<size_t> distribution(0, SALT_CHARACTERS.length() - 1);

    string salt;
    salt.reserve(length);

    for (size_t index = 0; index < length; ++index) {
        salt.push_back(SALT_CHARACTERS[distribution(generator)]);
    }

    return salt;
}

string buildMasterHash(const string& password) {
    if (password.empty()) {
        return "0__";
    }

    return to_string(password.length()) + password.front() + password.back();
}

bool canMaskInput() {
    return _isatty(_fileno(stdin)) != 0;
}

string readMaskedInput(const string& prompt) {
    cout << prompt;
    cout.flush();

    string input;

    if (!canMaskInput()) {
        getline(cin, input);
        return input;
    }

    while (true) {
        const int key = _getch();

        if (key == 13) {
            cout << '\n';
            break;
        }

        if (key == 8) {
            if (!input.empty()) {
                input.pop_back();
                cout << "\b \b";
            }
            continue;
        }

        if (key == 0 || key == 224) {
            _getch();
            continue;
        }

        if (isprint(static_cast<unsigned char>(key))) {
            input.push_back(static_cast<char>(key));
            cout << '*';
        }
    }

    return input;
}

bool validateTextField(const string& value, const string& label) {
    if (trim(value).empty()) {
        cout << label << " cannot be empty." << '\n';
        return false;
    }

    if (containsFileBreakingCharacters(value)) {
        cout << label << " cannot contain '" << DELIMITER << "' or line breaks." << '\n';
        return false;
    }

    return true;
}

bool validatePasswordValue(const string& password, const string& label) {
    if (password.length() < MIN_PASSWORD_LENGTH) {
        cout << label << " must be at least " << MIN_PASSWORD_LENGTH << " characters long." << '\n';
        return false;
    }

    if (containsFileBreakingCharacters(password)) {
        cout << label << " cannot contain '" << DELIMITER << "' or line breaks." << '\n';
        return false;
    }

    return true;
}

string promptForTextField(const string& prompt, const string& label) {
    while (true) {
        string value;
        cout << prompt;
        getline(cin, value);

        if (validateTextField(value, label)) {
            return value;
        }
    }
}

string promptForPasswordField(const string& prompt, const string& label) {
    while (true) {
        const string password = readMaskedInput(prompt);

        if (validatePasswordValue(password, label)) {
            return password;
        }
    }
}

bool ensureFileExists(const string& fileName) {
    ofstream file(fileName, ios::app);
    return file.is_open();
}

class PasswordEntry {
private:
    string website;
    string username;
    string password;
    string salt;

public:
    PasswordEntry(
        const string& websiteValue = "",
        const string& usernameValue = "",
        const string& passwordValue = "",
        const string& saltValue = ""
    )
        : website(websiteValue),
          username(usernameValue),
          password(passwordValue),
          salt(saltValue.empty() ? generateSalt() : saltValue) {
    }

    void display() const {
        cout << "Website: " << website << '\n';
        cout << "Username: " << username << '\n';
        cout << "Password: " << password << '\n';
        cout << "--------------------------" << '\n';
    }

    string getSerialized() const {
        return website + DELIMITER + username + DELIMITER + password;
    }

    string getEncryptedSerialized(int key) const {
        const string saltedPassword = password + salt;
        return website + DELIMITER + username + DELIMITER + salt + DELIMITER + toHex(xorCipher(saltedPassword, key));
    }

    static bool fromSerialized(const string& line, PasswordEntry& entry, int key) {
        const vector<string> parts = splitLine(line, DELIMITER);

        if (parts.size() == 4) {
            const string& websiteValue = parts[0];
            const string& usernameValue = parts[1];
            const string& saltValue = parts[2];
            const string& encryptedPasswordValue = parts[3];

            if (!validateTextField(websiteValue, "Website")
                || !validateTextField(usernameValue, "Username")
                || !validateTextField(saltValue, "Salt")
                || !isHexString(encryptedPasswordValue)) {
                return false;
            }

            const string decryptedPassword = xorCipher(fromHex(encryptedPasswordValue), key);

            if (!endsWith(decryptedPassword, saltValue)) {
                return false;
            }

            const string passwordValue = decryptedPassword.substr(0, decryptedPassword.length() - saltValue.length());

            if (!validatePasswordValue(passwordValue, "Password")) {
                return false;
            }

            entry = PasswordEntry(websiteValue, usernameValue, passwordValue, saltValue);
            return true;
        }

        if (parts.size() == 3) {
            const string& websiteValue = parts[0];
            const string& usernameValue = parts[1];
            const string& encryptedPasswordValue = parts[2];

            if (!validateTextField(websiteValue, "Website")
                || !validateTextField(usernameValue, "Username")) {
                return false;
            }

            const string storedPassword = isHexString(encryptedPasswordValue)
                ? fromHex(encryptedPasswordValue)
                : encryptedPasswordValue;

            const string passwordValue = xorCipher(storedPassword, key);

            if (!validatePasswordValue(passwordValue, "Password")) {
                return false;
            }

            entry = PasswordEntry(websiteValue, usernameValue, passwordValue);
            return true;
        }

        return false;
    }
};

class Vault {
private:
    vector<PasswordEntry> entries;

public:
    void loadFromFile() {
        if (!ensureFileExists(DATA_FILE)) {
            throw runtime_error("Could not create " + DATA_FILE + ".");
        }

        ifstream inputFile(DATA_FILE);

        if (!inputFile.is_open()) {
            throw runtime_error("Could not open " + DATA_FILE + " for reading.");
        }

        entries.clear();

        string line;
        int skippedEntries = 0;

        while (getline(inputFile, line)) {
            if (trim(line).empty()) {
                continue;
            }

            PasswordEntry entry;

            try {
                if (PasswordEntry::fromSerialized(line, entry, XOR_KEY)) {
                    entries.push_back(entry);
                } else {
                    ++skippedEntries;
                }
            } catch (const exception&) {
                ++skippedEntries;
            }
        }

        if (skippedEntries > 0) {
            cout << "Skipped " << skippedEntries << " invalid entr"
                 << (skippedEntries == 1 ? "y" : "ies")
                 << " while loading " << DATA_FILE << "." << '\n';
        }
    }

    void addEntry() {
        const string website = promptForTextField("Enter website: ", "Website");
        const string username = promptForTextField("Enter username: ", "Username");
        const string password = promptForPasswordField("Enter password: ", "Password");

        entries.push_back(PasswordEntry(website, username, password));
        cout << "Entry added to the vault." << '\n';
    }

    void listAll() const {
        if (entries.empty()) {
            cout << "No passwords saved yet." << '\n';
            return;
        }

        cout << '\n' << "Saved Passwords" << '\n';
        cout << "==========================" << '\n';

        for (const PasswordEntry& entry : entries) {
            entry.display();
        }
    }

    void saveToFile() const {
        ofstream outputFile(DATA_FILE);

        if (!outputFile.is_open()) {
            throw runtime_error("Could not open " + DATA_FILE + " for saving.");
        }

        for (const PasswordEntry& entry : entries) {
            outputFile << entry.getEncryptedSerialized(XOR_KEY) << '\n';
        }

        cout << "Vault saved to " << DATA_FILE << "." << '\n';
    }
};

bool verifyOrCreateMasterPassword() {
    const string enteredPassword = promptForPasswordField("Enter Master Password: ", "Master password");

    if (!ensureFileExists(MASTER_FILE)) {
        cout << "Could not create " << MASTER_FILE << "." << '\n';
        return false;
    }

    ifstream masterInput(MASTER_FILE);

    if (!masterInput.is_open()) {
        cout << "Could not open " << MASTER_FILE << "." << '\n';
        return false;
    }

    string savedLine;
    getline(masterInput, savedLine);

    if (trim(savedLine).empty()) {
        const string salt = generateSalt();
        const string saltedHash = buildMasterHash(enteredPassword + salt);

        ofstream masterOutput(MASTER_FILE, ios::trunc);

        if (!masterOutput.is_open()) {
            cout << "Could not write to " << MASTER_FILE << "." << '\n';
            return false;
        }

        masterOutput << salt << DELIMITER << saltedHash;
        cout << "Master password set." << '\n';
        return true;
    }

    const vector<string> parts = splitLine(savedLine, DELIMITER);

    if (parts.size() == 2) {
        const string& savedSalt = parts[0];
        const string& savedHash = parts[1];
        const string enteredHash = buildMasterHash(enteredPassword + savedSalt);

        if (savedHash != enteredHash) {
            cout << "Incorrect master password. Program closing." << '\n';
            return false;
        }

        cout << "Access granted." << '\n';
        return true;
    }

    if (parts.size() == 1) {
        const string enteredHash = buildMasterHash(enteredPassword);

        if (parts[0] != enteredHash) {
            cout << "Incorrect master password. Program closing." << '\n';
            return false;
        }

        cout << "Access granted. Your legacy master-password format is still supported." << '\n';
        return true;
    }

    cout << "The master-password file is corrupted. Please delete " << MASTER_FILE << " and set it again." << '\n';
    return false;
}

int main() {
    try {
        if (!verifyOrCreateMasterPassword()) {
            return 0;
        }

        Vault vault;
        vault.loadFromFile();

        while (true) {
            cout << '\n';
            cout << "Password Vault Menu" << '\n';
            cout << "1. Add a Password" << '\n';
            cout << "2. View All Passwords" << '\n';
            cout << "3. Save and Exit" << '\n';
            cout << "Choose an option: ";

            int choice = 0;
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a valid number." << '\n';
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
            case 1:
                vault.addEntry();
                break;
            case 2:
                vault.listAll();
                break;
            case 3:
                vault.saveToFile();
                cout << "Goodbye!" << '\n';
                return 0;
            default:
                cout << "Invalid choice. Try again." << '\n';
                break;
            }
        }
    } catch (const exception& error) {
        cout << "Unexpected error: " << error.what() << '\n';
        return 1;
    }
}
