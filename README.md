# Password Vault Project

This project is a beginner-friendly C++ password vault that demonstrates object-oriented programming, file handling, input masking, validation, and simple security ideas.

## Features

- `PasswordEntry` objects store website, username, password, and a per-entry salt.
- `Vault` manages a `vector<PasswordEntry>` and handles loading, listing, and saving.
- Master-password input is hidden with `conio.h` on Windows terminals.
- Passwords are salted before XOR encryption and then stored as hexadecimal text.
- Validation prevents broken file data such as `|`, empty values, and passwords shorter than 8 characters.
- Missing `data.txt` and `master.txt` files are created automatically.

## Files

- `main.cpp`: main program source code
- `vault.exe`: compiled program
- `README.md`: compile and run guide
- `SECURITY_ANALYSIS.md`: security explanation for the report
- `CLASS_DIAGRAM.md`: class diagram and OOP overview
- `dashboard.html`: optional web dashboard mockup

## How To Compile

Open PowerShell in the `PasswordVaultProject` folder and run:

```powershell
g++ main.cpp -std=c++17 -Wall -Wextra -pedantic -o vault.exe
```

## How To Run

After compiling, run:

```powershell
.\vault.exe
```

## Program Flow

1. Enter the master password.
2. If this is the first run, the program creates `master.txt`.
3. Use the menu to add passwords, view saved passwords, or save and exit.
4. Vault records are saved to `data.txt`.

## Input Rules

- Website and username cannot be empty.
- Website, username, and passwords cannot contain `|` or line breaks.
- All passwords must be at least 8 characters long.
- Password input is masked with `*` when running in a normal Windows terminal.

## Notes

- This project is designed for learning and university submission.
- The security model is educational, not production-grade.
- For a real product, replace XOR and the simple derived master-password check with strong cryptographic libraries.
