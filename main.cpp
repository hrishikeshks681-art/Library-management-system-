// Library Management System - OOP + file handling
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;

const string BOOK_FILE = "books.txt";
const string MEMBER_FILE = "members.txt";
const int MAX_BOOKS_PER_MEMBER = 3;

// ---------- Helpers ----------
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

string readLine(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        s.erase(remove(s.begin(), s.end(), '|'), s.end());
        if (!s.empty()) return s;
        cout << "Input cannot be empty.\n";
    }
}

int readInt(const string &prompt) {
    int n;
    while (true) {
        cout << prompt;
        if (cin >> n) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return n;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number.\n";
    }
}

// ---------- Book class ----------
class Book {
public:
    int id;
    string title;
    string author;
    int issuedTo;   // member id, or 0 if the book is available

    Book() : id(0), issuedTo(0) {}
    Book(int i, string t, string a) : id(i), title(t), author(a), issuedTo(0) {}

    bool isAvailable() const { return issuedTo == 0; }

    string toLine() const {
        ostringstream o;
        o << id << '|' << title << '|' << author << '|' << issuedTo;
        return o.str();
    }

    bool fromLine(const string &line) {
        stringstream ss(line);
        string a, t, au, m;
        getline(ss, a, '|');
        getline(ss, t, '|');
        getline(ss, au, '|');
        getline(ss, m, '|');
        try {
            id = stoi(a);
            title = t;
            author = au;
            issuedTo = stoi(m);
        } catch (...) {
            return false;
        }
        return true;
    }

    void print() const {
        cout << left << setw(6) << id << setw(28) << title << setw(22) << author
             << (isAvailable() ? "Available" : "Issued to member " + to_string(issuedTo)) << "\n";
    }
};

// ---------- Member class ----------
class Member {
public:
    int id;
    string name;

    Member() : id(0) {}
    Member(int i, string n) : id(i), name(n) {}

    string toLine() const {
        ostringstream o;
        o << id << '|' << name;
        return o.str();
    }

    bool fromLine(const string &line) {
        stringstream ss(line);
        string a, n;
        getline(ss, a, '|');
        getline(ss, n, '|');
        try {
            id = stoi(a);
            name = n;
        } catch (...) {
            return false;
        }
        return true;
    }
};

// ---------- Library class ----------
class Library {
private:
    vector<Book> books;
    vector<Member> members;

    void saveBooks() {
        ofstream out(BOOK_FILE);
        for (auto &b : books) out << b.toLine() << "\n";
    }

    void saveMembers() {
        ofstream out(MEMBER_FILE);
        for (auto &m : members) out << m.toLine() << "\n";
    }

    Book *findBook(int id) {
        for (auto &b : books) if (b.id == id) return &b;
        return nullptr;
    }

    Member *findMember(int id) {
        for (auto &m : members) if (m.id == id) return &m;
        return nullptr;
    }

    int countIssued(int memberId) {
        int c = 0;
        for (auto &b : books) if (b.issuedTo == memberId) c++;
        return c;
    }

    void printBookHeader() {
        cout << left << setw(6) << "ID" << setw(28) << "Title" << setw(22) << "Author" << "Status\n";
        cout << string(75, '-') << "\n";
    }

public:
    Library() {
        string line;
        ifstream bin(BOOK_FILE);
        while (getline(bin, line)) {
            Book b;
            if (!line.empty() && b.fromLine(line)) books.push_back(b);
        }
        ifstream min(MEMBER_FILE);
        while (getline(min, line)) {
            Member m;
            if (!line.empty() && m.fromLine(line)) members.push_back(m);
        }
    }

    void addBook() {
        int id = readInt("Book ID: ");
        if (findBook(id)) { cout << "A book with this ID already exists.\n"; return; }
        string title = readLine("Title: ");
        string author = readLine("Author: ");
        books.push_back(Book(id, title, author));
        saveBooks();
        cout << "Book added.\n";
    }

    void displayBooks() {
        if (books.empty()) { cout << "No books in the library.\n"; return; }
        printBookHeader();
        for (auto &b : books) b.print();
    }

    void addMember() {
        int id = readInt("Member ID: ");
        if (findMember(id)) { cout << "A member with this ID already exists.\n"; return; }
        string name = readLine("Name: ");
        members.push_back(Member(id, name));
        saveMembers();
        cout << "Member added.\n";
    }

    void displayMembers() {
        if (members.empty()) { cout << "No members registered.\n"; return; }
        cout << left << setw(8) << "ID" << setw(25) << "Name" << "Books Issued\n";
        cout << string(48, '-') << "\n";
        for (auto &m : members)
            cout << left << setw(8) << m.id << setw(25) << m.name << countIssued(m.id) << "\n";
    }

    void issueBook() {
        int bookId = readInt("Book ID to issue: ");
        Book *b = findBook(bookId);
        if (!b) { cout << "Book not found.\n"; return; }
        if (!b->isAvailable()) { cout << "Book is already issued.\n"; return; }

        int memberId = readInt("Member ID: ");
        Member *m = findMember(memberId);
        if (!m) { cout << "Member not found.\n"; return; }
        if (countIssued(memberId) >= MAX_BOOKS_PER_MEMBER) {
            cout << "Limit reached: a member can borrow only " << MAX_BOOKS_PER_MEMBER << " books.\n";
            return;
        }
        b->issuedTo = memberId;
        saveBooks();
        cout << "\"" << b->title << "\" issued to " << m->name << ".\n";
    }

    void returnBook() {
        int bookId = readInt("Book ID to return: ");
        Book *b = findBook(bookId);
        if (!b) { cout << "Book not found.\n"; return; }
        if (b->isAvailable()) { cout << "This book is not currently issued.\n"; return; }
        b->issuedTo = 0;
        saveBooks();
        cout << "\"" << b->title << "\" returned successfully.\n";
    }

    void searchBooks() {
        cout << "Search by: 1. Title  2. Author\n";
        int choice = readInt("Choice: ");
        if (choice != 1 && choice != 2) { cout << "Invalid choice.\n"; return; }
        string keyword = toLower(readLine("Enter keyword: "));

        bool found = false;
        for (auto &b : books) {
            string field = toLower(choice == 1 ? b.title : b.author);
            if (field.find(keyword) != string::npos) {
                if (!found) printBookHeader();
                b.print();
                found = true;
            }
        }
        if (!found) cout << "No matching books found.\n";
    }
};

// ---------- main ----------
int main() {
    Library lib;
    int choice;
    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n2. Display Books\n3. Add Member\n4. Display Members\n";
        cout << "5. Issue Book\n6. Return Book\n7. Search Book\n8. Exit\n";
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.displayBooks(); break;
            case 3: lib.addMember(); break;
            case 4: lib.displayMembers(); break;
            case 5: lib.issueBook(); break;
            case 6: lib.returnBook(); break;
            case 7: lib.searchBooks(); break;
            case 8: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 8);
    return 0;
}
