# Class Diagram

The project uses two main classes: `PasswordEntry` and `Vault`.

```mermaid
classDiagram
    class PasswordEntry {
        -string website
        -string username
        -string password
        -string salt
        +PasswordEntry(websiteValue, usernameValue, passwordValue, saltValue)
        +display() const
        +getSerialized() const string
        +getEncryptedSerialized(key) const string
        +fromSerialized(line, entry, key) bool
    }

    class Vault {
        -vector~PasswordEntry~ entries
        +loadFromFile()
        +addEntry()
        +listAll() const
        +saveToFile() const
    }

    Vault "1" o-- "*" PasswordEntry : manages
```

## OOP Summary

- `PasswordEntry` represents one website account record.
- `Vault` acts as the manager class that stores many `PasswordEntry` objects.
- This design separates data representation from vault operations, which is a key object-oriented idea.
