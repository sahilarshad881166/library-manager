# Library Manager

Library Manager is a C++17 console program for adding and displaying books. Each record stores a numeric ID, a title, an author, and its availability. The catalog lives in memory for the current session.

## Build and run

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o library
./library
```

On Windows, use `-o library.exe` and run `.\library.exe`.
