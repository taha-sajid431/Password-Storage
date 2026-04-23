# Security Analysis

## Overview

This project uses simple techniques to introduce core security ideas without making the code too advanced for a beginner. The design shows how a password vault can hide input, protect stored data, and validate unsafe input before writing to files.

## Why XOR Encryption Was Chosen

XOR encryption was chosen because it is easy to understand and implement in C++:

- Every character is combined with a fixed key.
- Running XOR a second time with the same key restores the original text.
- It helps demonstrate the difference between plain text and stored encrypted data.

This makes XOR useful for teaching, but it is not strong enough for real-world password storage because the key is small and the algorithm is easy to reverse.

## How The Master Password Protects The Vault

The master password acts as the first barrier before the vault can be used.

- The password is entered using hidden input, so it is not shown in plain text on the screen.
- The program does not store the original master password directly.
- Instead, it stores a derived value based on `length + first letter + last letter`.
- A random salt is added before building that derived value.

Example idea:

- User enters: `secret123`
- Salt generated: `Ka1_9!`
- Derived source becomes: `secret123Ka1_9!`
- Stored master record becomes: `salt|derived_value`

The salt makes repeated passwords less predictable and helps prevent simple lookup-style attacks.

## Why Salt Was Added

A salt is a random string added to the password before hashing or encryption.

Benefits:

- Two identical passwords do not produce the same stored pattern as often.
- Stored data becomes harder to compare directly.
- The design better reflects standard security concepts taught in business and compliance discussions.

In this project:

- A random salt is created for the master-password record.
- Each vault entry also gets its own random salt.
- The password and salt are joined before XOR encryption.

## File-Safety Improvements

The project includes several validation and safety checks:

- Rejects `|` and line breaks so the save file format does not break.
- Rejects passwords shorter than 8 characters.
- Creates `data.txt` automatically if it does not exist.
- Skips corrupted or invalid lines while loading saved entries.
- Uses `try-catch` in the main program flow to avoid crashing on unexpected errors.

## Why The Encrypted Password Is Stored As Hex

Raw XOR output can contain symbols that break text files or separators. To avoid that problem, the encrypted bytes are converted to hexadecimal text before saving.

Benefits:

- Safer to store in a plain `.txt` file
- Easier to debug during development
- Prevents accidental line breaks or delimiter collisions in the saved file

## Security Limitations

This project is good for learning, but it still has important limits:

- XOR is not secure enough for real password protection.
- The master-password derived value is not a true cryptographic hash.
- Files are stored locally in plain text format with only simple obfuscation.
- There is no secure memory clearing, secure backup, or access logging.

## Recommended Future Improvements

- Replace XOR with a real encryption library such as AES.
- Replace the custom master-password rule with a strong password hashing algorithm such as bcrypt, scrypt, or Argon2.
- Add password confirmation when creating the master password.
- Use per-user accounts and secure file permissions.
- Add automatic backup and integrity checking.
