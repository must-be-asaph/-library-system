#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Book {
public:
    string title;
    string author;
    string isbn;
    bool isBorrowed;

    Book(string t, string a, string i) {
        title = t;
        author = a;
        isbn = i;
        isBorrowed = false;
    }
};

class User {
public:
    string name;
    int userId;
    string borrowedBook;

    User(string n, int id) {
        name = n;
        userId = id;
        borrowedBook = "";
    }
};

class Library {
public:
    vector<Book*> books;
    vector<User*> users;

    void addBook(string title, string author, string isbn) {
        books.push_back(new Book(title, author, isbn));
        cout << "Book added: " << title << " by " << author 
             << " (ISBN: " << isbn << ")" << endl;
    }

    void addUser(string name, int id) {
        users.push_back(new User(name, id));
        cout << "User added: " << name << endl;
    }

    void borrowBook(int userId, string isbn) {
        User* foundUser = NULL;
        Book* foundBook = NULL;

        for (size_t i = 0; i < users.size(); i++) {
            if (users[i]->userId == userId) {
                foundUser = users[i];
                break;
            }
        }

        for (size_t i = 0; i < books.size(); i++) {
            if (books[i]->isbn == isbn) {
                foundBook = books[i];
                break;
            }
        }

        if (foundUser != NULL && foundBook != NULL && !foundBook->isBorrowed) {
            foundBook->isBorrowed = true;
            foundUser->borrowedBook = isbn;
            cout << foundUser->name << " borrowed " << foundBook->title << endl;
        } else {
            cout << "Cannot borrow book." << endl;
        }
    }

    void returnBook(int userId, string isbn) {
        User* foundUser = NULL;
        Book* foundBook = NULL;

        for (size_t i = 0; i < users.size(); i++) {
            if (users[i]->userId == userId) {
                foundUser = users[i];
                break;
            }
        }

        for (size_t i = 0; i < books.size(); i++) {
            if (books[i]->isbn == isbn) {
                foundBook = books[i];
                break;
            }
        }

        if (foundUser != NULL && foundBook != NULL &&
            foundUser->borrowedBook == isbn && foundBook->isBorrowed) {
            foundBook->isBorrowed = false;
            foundUser->borrowedBook = "";
            cout << foundUser->name << " returned " << foundBook->title << endl;
        } else {
            cout << "Cannot return book." << endl;
        }
    }
};

int main() {
    Library lib;

    // Add Books
    lib.addBook("Modern Chemistry", "Arthur Atkinson", "0001");
    lib.addBook("Business Policy", "Kenneth Andrews", "0002");
    lib.addBook("Data Structures", "Mark Allen", "0003");
    lib.addBook("Art of war", "luke Mail", "0004");

    // Add Users
    lib.addUser("Carol", 1);
    lib.addUser("Asaph", 2);
    lib.addUser("Ryan", 3);
     lib.addUser("Ayana", 4);
    // Borrow and return books
    lib.borrowBook(1, "0001");
    lib.returnBook(1, "0001");

    lib.borrowBook(2, "0002");
    lib.returnBook(2, "0002");

    lib.borrowBook(3, "0003");
    lib.returnBook(3, "0003");


    lib.borrowBook(4, "0004");
    lib.returnBook(4, "0004");

    return 0;
}

