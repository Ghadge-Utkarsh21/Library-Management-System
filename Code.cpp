
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

// Book class
class Book {
public:
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
};

// Issue record class
class IssueRecord {
public:
    int bookId;
    string studentId;
    string studentName;
};

// Library class
class Library {
private:
    vector<Book> books;
    vector<IssueRecord> issuedBooks;

    // Find book using ID
    int findBook(int id) {
        for (int i = 0; i < books.size(); i++) {
            if (books[i].id == id)
                return i;
        }
        return -1;
    }

    // Load previously saved data
    void loadData() {
        ifstream file("books.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string id, title, author, total, available;

            if (getline(ss, id, '|') &&
                getline(ss, title, '|') &&
                getline(ss, author, '|') &&
                getline(ss, total, '|') &&
                getline(ss, available, '|')) {
                try {
                    Book b;
                    b.id = stoi(id);
                    b.title = title;
                    b.author = author;
                    b.totalCopies = stoi(total);
                    b.availableCopies = stoi(available);

                    if (b.id > 0 && b.totalCopies > 0 &&
                        b.availableCopies >= 0 &&
                        b.availableCopies <= b.totalCopies) {
                        books.push_back(b);
                    }
                } catch (...) {
                    // Skip invalid records
                }
            }
        }
        file.close();

        ifstream issueFile("issued.txt");

        while (getline(issueFile, line)) {
            stringstream ss(line);
            string bookId, studentId, studentName;

            if (getline(ss, bookId, '|') &&
                getline(ss, studentId, '|') &&
                getline(ss, studentName, '|')) {
                try {
                    IssueRecord r;
                    r.bookId = stoi(bookId);
                    r.studentId = studentId;
                    r.studentName = studentName;
                    issuedBooks.push_back(r);
                } catch (...) {
                    // Skip invalid records
                }
            }
        }
        issueFile.close();
    }

public:
    Library() {
        loadData();
    }

    // Save data in files
    void saveData() {
        ofstream file("books.txt");

        for (int i = 0; i < books.size(); i++) {
            file << books[i].id << "|"
                 << books[i].title << "|"
                 << books[i].author << "|"
                 << books[i].totalCopies << "|"
                 << books[i].availableCopies << "\n";
        }
        file.close();

        ofstream issueFile("issued.txt");

        for (int i = 0; i < issuedBooks.size(); i++) {
            issueFile << issuedBooks[i].bookId << "|"
                      << issuedBooks[i].studentId << "|"
                      << issuedBooks[i].studentName << "\n";
        }
        issueFile.close();
    }

    // Add a new book
    void addBook() {
        Book b;

        cout << "Enter Book ID: ";
        cin >> b.id;
        cin.ignore();

        if (b.id <= 0 || findBook(b.id) != -1) {
            cout << "Invalid or duplicate Book ID!\n";
            return;
        }

        cout << "Enter Book Title: ";
        getline(cin, b.title);

        cout << "Enter Author Name: ";
        getline(cin, b.author);

        cout << "Enter Number of Copies: ";
        cin >> b.totalCopies;
        cin.ignore();

        if (b.title.empty() || b.author.empty() ||
            b.totalCopies <= 0 ||
            b.title.find('|') != string::npos ||
            b.author.find('|') != string::npos) {
            cout << "Invalid book details!\n";
            return;
        }

        b.availableCopies = b.totalCopies;
        books.push_back(b);

        saveData();

        cout << "Book added successfully!\n";
    }

    // Display all books
    void displayBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }

        cout << "\n------ BOOK LIST ------\n";

        for (int i = 0; i < books.size(); i++) {
            cout << "\nBook ID: " << books[i].id;
            cout << "\nTitle: " << books[i].title;
            cout << "\nAuthor: " << books[i].author;
            cout << "\nTotal Copies: " << books[i].totalCopies;
            cout << "\nAvailable Copies: "
                 << books[i].availableCopies << "\n";
        }
    }

    // Search book
    void searchBook() {
        int id;
        cout << "Enter Book ID to search: ";
        cin >> id;

        int index = findBook(id);

        if (index == -1) {
            cout << "Book not found!\n";
        } else {
            cout << "\nBook Found!";
            cout << "\nTitle: " << books[index].title;
            cout << "\nAuthor: " << books[index].author;
            cout << "\nAvailable Copies: "
                 << books[index].availableCopies << "\n";
        }
    }

    // Issue book
    void issueBook() {
        int id;
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        int index = findBook(id);

        if (index == -1) {
            cout << "Book not found!\n";
            return;
        }

        if (books[index].availableCopies <= 0) {
            cout << "Book is not available!\n";
            return;
        }

        IssueRecord record;
        record.bookId = id;

        cout << "Enter Student ID: ";
        getline(cin, record.studentId);

        cout << "Enter Student Name: ";
        getline(cin, record.studentName);

        if (record.studentId.empty() ||
            record.studentName.empty() ||
            record.studentId.find('|') != string::npos ||
            record.studentName.find('|') != string::npos) {
            cout << "Invalid student details!\n";
            return;
        }

        for (int i = 0; i < issuedBooks.size(); i++) {
            if (issuedBooks[i].bookId == id &&
                issuedBooks[i].studentId == record.studentId) {
                cout << "This student has already issued this book!\n";
                return;
            }
        }

        issuedBooks.push_back(record);
        books[index].availableCopies--;

        saveData();

        cout << "Book issued successfully!\n";
    }

    // Return book
    void returnBook() {
        int id;
        string studentId;

        cout << "Enter Book ID: ";
        cin >> id;

        cout << "Enter Student ID: ";
        cin >> studentId;

        for (int i = 0; i < issuedBooks.size(); i++) {
            if (issuedBooks[i].bookId == id &&
                issuedBooks[i].studentId == studentId) {

                int index = findBook(id);

                if (index == -1) {
                    cout << "Book record not found!\n";
                    return;
                }

                books[index].availableCopies++;
                issuedBooks.erase(issuedBooks.begin() + i);

                saveData();

                cout << "Book returned successfully!\n";
                return;
            }
        }

        cout << "Issue record not found!\n";
    }

    // Display issued books
    void displayIssuedBooks() {
        if (issuedBooks.empty()) {
            cout << "No books are currently issued.\n";
            return;
        }

        cout << "\n------ ISSUED BOOKS ------\n";

        for (int i = 0; i < issuedBooks.size(); i++) {
            cout << "\nBook ID: " << issuedBooks[i].bookId;
            cout << "\nStudent ID: " << issuedBooks[i].studentId;
            cout << "\nStudent Name: "
                 << issuedBooks[i].studentName << "\n";
        }
    }

    // Delete book
    void deleteBook() {
        int id;
        cout << "Enter Book ID to delete: ";
        cin >> id;

        int index = findBook(id);

        if (index == -1) {
            cout << "Book not found!\n";
            return;
        }

        if (books[index].availableCopies != books[index].totalCopies) {
            cout << "Return all issued copies before deleting!\n";
            return;
        }

        books.erase(books.begin() + index);
        saveData();

        cout << "Book deleted successfully!\n";
    }
};

// Main function
int main() {
    Library library;
    int choice;

    do {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Display Issued Books\n";
        cout << "7. Delete Book\n";
        cout << "8. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                library.addBook();
                break;

            case 2:
                library.displayBooks();
                break;

            case 3:
                library.searchBook();
                break;

            case 4:
                library.issueBook();
                break;

            case 5:
                library.returnBook();
                break;

            case 6:
                library.displayIssuedBooks();
                break;

            case 7:
                library.deleteBook();
                break;

            case 8:
                library.saveData();
                cout << "Thank you for using Library System!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}
