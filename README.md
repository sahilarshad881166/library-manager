# Library Manager

Library Manager is a C++17 console program for adding, displaying, searching, issuing, and returning books. Each record has a unique positive integer ID, a title, an author, and an availability status. The catalog lives in memory for the current session.

## Build and run

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o library
./library
```

On Windows, use `-o library.exe` and run `.\library.exe`.

## Use the catalog

| Menu option | What it does |
| --- | --- |
| 1. Add book | Enter a new ID, title, and author. The book starts as available. |
| 2. Display all books | List every record and its current status. |
| 3. Search by ID | Show the record for an exact ID. |
| 4. Issue book | Mark an available book as issued. |
| 5. Return book | Mark an issued book as available again. |
| 0. Exit | Close the program and end the session. |

For the Windows x64 release, extract the ZIP and run `.\library.exe` from PowerShell in the extracted folder. See [CHANGELOG.md](CHANGELOG.md) for release history.
