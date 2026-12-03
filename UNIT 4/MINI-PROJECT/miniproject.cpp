
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Book {
    string isbn, title, author, category;
    bool available;
};

vector<Book> books;

void loadBooks() {
    books.clear();
    ifstream file("books.txt");

    Book b;
    string status;

    while (getline(file, b.isbn, '|')) {
        getline(file, b.title, '|');
        getline(file, b.author, '|');
        getline(file, b.category, '|');
        getline(file, status);

        b.available = (status == "1");
        books.push_back(b);
    }

    file.close();
}

void saveBooks() {
    ofstream file("books.txt");

    for (Book b : books) {
        file << b.isbn << "|" << b.title << "|"
             << b.author << "|" << b.category << "|"
             << b.available << "\n";
    }

    file.close();
}

void addBook() {
    Book b;

    cout << "Enter ISBN: ";
    getline(cin, b.isbn);

    for (Book book : books) {
        if (book.isbn == b.isbn) {
            cout << "Book already exists!\n";
            return;
        }
    }

    cout << "Enter Title: ";
    getline(cin, b.title);

    cout << "Enter Author: ";
    getline(cin, b.author);

    cout << "Enter Category: ";
    getline(cin, b.category);

    b.available = true;
    books.push_back(b);
    saveBooks();

    cout << "Book added successfully!\n";
}

void viewBooks() {
    if (books.empty()) {
        cout << "No books found!\n";
        return;
    }

    for (Book b : books) {
        cout << "\nISBN: " << b.isbn;
        cout << "\nTitle: " << b.title;
        cout << "\nAuthor: " << b.author;
        cout << "\nCategory: " << b.category;
        cout << "\nStatus: " << (b.available ? "Available" : "Issued");
        cout << "\n-----------------------------\n";
    }
}

void searchBook() {
    string isbn;
    cout << "Enter ISBN to search: ";
    getline(cin, isbn);

    for (Book b : books) {
        if (b.isbn == isbn) {
            cout << "\nTitle: " << b.title;
            cout << "\nAuthor: " << b.author;
            cout << "\nCategory: " << b.category;
            cout << "\nStatus: " << (b.available ? "Available" : "Issued") << "\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

void issueBook() {
    string isbn;
    cout << "Enter ISBN to issue: ";
    getline(cin, isbn);

    for (Book &b : books) {
        if (b.isbn == isbn) {
            if (b.available) {
                b.available = false;
                saveBooks();
                cout << "Book issued successfully!\n";
            } else {
                cout << "Book is already issued!\n";
            }
            return;
        }
    }

    cout << "Book not found!\n";
}

void returnBook() {
    string isbn;
    cout << "Enter ISBN to return: ";
    getline(cin, isbn);

    for (Book &b : books) {
        if (b.isbn == isbn) {
            if (!b.available) {
                b.available = true;
                saveBooks();
                cout << "Book returned successfully!\n";
            } else {
                cout << "Book is already available!\n";
            }
            return;
        }
    }

    cout << "Book not found!\n";
}

void updateBook() {
    string isbn;
    cout << "Enter ISBN to update: ";
    getline(cin, isbn);

    for (Book &b : books) {
        if (b.isbn == isbn) {
            cout << "Enter New Title: ";
            getline(cin, b.title);

            cout << "Enter New Author: ";
            getline(cin, b.author);

            cout << "Enter New Category: ";
            getline(cin, b.category);

            saveBooks();
            cout << "Book updated successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

void availabilityReport() {
    int available = 0, issued = 0;

    for (Book b : books) {
        if (b.available)
            available++;
        else
            issued++;
    }

    cout << "\n========== AVAILABILITY REPORT ==========\n";
    cout << "Total Books     : " << books.size() << "\n";
    cout << "Available Books : " << available << "\n";
    cout << "Issued Books    : " << issued << "\n";
    cout << "=========================================\n";
}

int main() {
    loadBooks();

    int choice;

    do {
        cout << "\n====== LIBRARY BOOK MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Update Book\n";
        cout << "7. Availability Report\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: updateBook(); break;
            case 7: availabilityReport(); break;
            case 8: cout << "Exiting Library System...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}
