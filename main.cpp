#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

struct Book {
    int id;
    std::string title;
    std::string author;
    bool available = true;
};

std::optional<int> readNumber(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return std::nullopt;
    }

    std::istringstream input(line);
    int value;
    if (!(input >> value) || !(input >> std::ws).eof()) {
        return std::nullopt;
    }
    return value;
}

void printBook(const Book& book) {
    std::cout << book.id << " | " << book.title << " | " << book.author << " | "
              << (book.available ? "Available" : "Issued") << '\n';
}

const Book* findBookById(const std::vector<Book>& books, int id) {
    for (const Book& book : books) {
        if (book.id == id) {
            return &book;
        }
    }
    return nullptr;
}

void addBook(std::vector<Book>& books) {
    const auto id = readNumber("Book ID: ");
    if (!id || *id <= 0) {
        std::cout << "Enter a positive whole-number ID.\n";
        return;
    }
    if (findBookById(books, *id)) {
        std::cout << "A book with that ID already exists.\n";
        return;
    }

    Book book{*id, {}, {}};
    std::cout << "Title: ";
    if (!std::getline(std::cin, book.title)) {
        return;
    }
    std::cout << "Author: ";
    if (!std::getline(std::cin, book.author)) {
        return;
    }
    if (book.title.find_first_not_of(" \t\r\v\f") == std::string::npos ||
        book.author.find_first_not_of(" \t\r\v\f") == std::string::npos) {
        std::cout << "Both title and author are required.\n";
        return;
    }

    books.push_back(book);
    std::cout << "Book added.\n";
}

void changeAvailability(std::vector<Book>& books, int id, bool makeAvailable) {
    for (Book& book : books) {
        if (book.id != id) {
            continue;
        }
        if (book.available == makeAvailable) {
            std::cout << (makeAvailable ? "Book is already available.\n"
                                       : "Book is already issued.\n");
            return;
        }
        book.available = makeAvailable;
        std::cout << (makeAvailable ? "Book returned.\n" : "Book issued.\n");
        return;
    }
    std::cout << "Book not found.\n";
}

void promptAvailabilityChange(std::vector<Book>& books, bool makeAvailable) {
    const auto id = readNumber(makeAvailable ? "Book ID to return: "
                                             : "Book ID to issue: ");
    if (!id || *id <= 0) {
        std::cout << "Enter a positive whole-number ID.\n";
        return;
    }
    changeAvailability(books, *id, makeAvailable);
}

void displayBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "The catalog is empty.\n";
        return;
    }

    std::cout << "ID | Title | Author | Status\n";
    for (const Book& book : books) {
        printBook(book);
    }
}

void searchBooks(const std::vector<Book>& books) {
    const auto id = readNumber("Book ID to search: ");
    if (!id || *id <= 0) {
        std::cout << "Enter a positive whole-number ID.\n";
        return;
    }

    if (const Book* book = findBookById(books, *id)) {
        printBook(*book);
    } else {
        std::cout << "Book not found.\n";
    }
}

int main() {
    std::vector<Book> books;

    while (std::cin) {
        std::cout << "\nLibrary Manager\n";
        std::cout << "1. Add book\n2. Display all books\n3. Search by ID\n"
                     "4. Issue book\n5. Return book\n0. Exit\n";
        const auto choice = readNumber("Choice: ");
        if (!choice) {
            if (std::cin) {
                std::cout << "Enter a menu number.\n";
            }
            continue;
        }

        switch (*choice) {
            case 4:
                promptAvailabilityChange(books, false);
                break;
            case 5:
                promptAvailabilityChange(books, true);
                break;
            case 0:
                std::cout << "Goodbye.\n";
                return 0;
            case 1:
                addBook(books);
                break;
            case 2:
                displayBooks(books);
                break;
            case 3:
                searchBooks(books);
                break;
            default:
                std::cout << "Unknown menu option.\n";
        }
    }
}
