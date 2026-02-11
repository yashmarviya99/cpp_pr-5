#include <iostream>
#include <string>
using namespace std;

class LibraryItem {
private:
    string title;
    string author;
    string dueDate;

public:
    LibraryItem(string t, string a, string d) {
        title = t;
        author = a;
        dueDate = d;
    }

    virtual ~LibraryItem() {}

    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getDueDate() { return dueDate; }

    void setTitle(string newTitle) { title = newTitle; }
    void setAuthor(string newAuthor) { author = newAuthor; }
    void setDueDate(string newDueDate) { dueDate = newDueDate; }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() const = 0;
};

class Book : public LibraryItem {
private:
    string isbn;
    bool issued;

public:
    Book(string t, string a, string d, string i) : LibraryItem(t, a, d) {
        if (i.length() != 13) throw runtime_error("Invalid ISBN");
        isbn = i;
        issued = false;
    }

    void checkOut() override {
        if (issued) throw runtime_error("Book already issued");
        issued = true;
        cout << "Book checked out successfully\n";
    }

    void returnItem() override {
        if (!issued) throw runtime_error("Book not issued");
        issued = false;
        cout << "Book returned successfully\n";
    }

    void displayDetails() const override {
        cout << "Book | " << getTitle() << " | " << getAuthor() << " | ISBN: " << isbn << " | Due: " << getDueDate() << "\n";
    }
};

class DVD : public LibraryItem {
private:
    int duration;
    bool issued;

public:
    DVD(string t, string a, string d, int dur) : LibraryItem(t, a, d) {
        if (dur <= 0) throw runtime_error("Invalid duration");
        duration = dur;
        issued = false;
    }

    void checkOut() override {
        if (issued) throw runtime_error("DVD already issued");
        issued = true;
        cout << "DVD checked out successfully\n";
    }

    void returnItem() override {
        if (!issued) throw runtime_error("DVD not issued");
        issued = false;
        cout << "DVD returned successfully\n";
    }

    void displayDetails() const override {
        cout << "DVD | " << getTitle() << " | " << getAuthor() << " | Duration: " << duration << " mins | Due: " << getDueDate() << "\n";
    }
};

class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(string t, string a, string d, int issue) : LibraryItem(t, a, d) {
        if (issue <= 0) throw runtime_error("Invalid issue number");
        issueNumber = issue;
    }

    void checkOut() override {
        cout << "Magazine cannot be checked out\n";
    }

    void returnItem() override {
        cout << "Magazine cannot be returned\n";
    }

    void displayDetails() const override {
        cout << "Magazine | " << getTitle() << " | " << getAuthor() << " | Issue: " << issueNumber << " | Due: " << getDueDate() << "\n";
    }
};

int main() {
    const int MAX_ITEMS = 10;
    LibraryItem* libraryItems[MAX_ITEMS];
    int count = 0;
    int choice;

    do {
        cout << "\n1. Add Book\n2. Add DVD\n3. Add Magazine\n4. Display Items\n5. Check Out Item\n6. Return Item\n7. Exit\nEnter choice: ";
        cin >> choice;

        try {
            if (choice == 1 && count < MAX_ITEMS) {
                string t, a, d, i;
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "Due Date: "; cin >> d;
                cout << "ISBN (13 digits): "; cin >> i;
                libraryItems[count++] = new Book(t, a, d, i);
            } 
            else if (choice == 2 && count < MAX_ITEMS) {
                string t, a, d;
                int dur;
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "Due Date: "; cin >> d;
                cout << "Duration: "; cin >> dur;
                libraryItems[count++] = new DVD(t, a, d, dur);
            } 
            else if (choice == 3 && count < MAX_ITEMS) {
                string t, a, d;
                int issue;
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "Due Date: "; cin >> d;
                cout << "Issue Number: "; cin >> issue;
                libraryItems[count++] = new Magazine(t, a, d, issue);
            } 
            else if (choice == 4) {
                for (int i = 0; i < count; i++) libraryItems[i]->displayDetails();
            } 
            else if (choice == 5) {
                int index;
                cout << "Enter item index: ";
                cin >> index;
                libraryItems[index]->checkOut();
            } 
            else if (choice == 6) {
                int index;
                cout << "Enter item index: ";
                cin >> index;
                libraryItems[index]->returnItem();
            }
        }
        catch (exception& e) {
            cout << "Error: " << e.what() << "\n";
        }

    } while (choice != 7);

    for (int i = 0; i < count; i++) delete libraryItems[i];

    return 0;
}