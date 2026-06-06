#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Book {
public:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

    void addBook() {
        cout << "Enter Book ID: ";
        cin >> bookID;
        cin.ignore();

        cout << "Enter Title: ";
        cin.getline(title, 50);

        cout << "Enter Author: ";
        cin.getline(author, 50);

        issued = false;
    }

    void displayBook() {
        cout << "\n---------------------------";
        cout << "\nBook ID : " << bookID;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;

        if(issued)
            cout << "\nStatus  : Issued";
        else
            cout << "\nStatus  : Available";

        cout << "\n---------------------------";
    }
};

void addBook() {

    Book b;

    ofstream file("library.dat", ios::binary | ios::app);

    b.addBook();

    file.write((char*)&b, sizeof(b));

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks() {

    Book b;

    ifstream file("library.dat", ios::binary);

    cout << "\n===== BOOK LIST =====\n";

    while(file.read((char*)&b, sizeof(b))) {
        b.displayBook();
    }

    file.close();
}

void searchByTitle() {

    char searchTitle[50];
    bool found = false;

    cout << "Enter Title: ";
    cin.ignore();
    cin.getline(searchTitle, 50);

    Book b;

    ifstream file("library.dat", ios::binary);

    while(file.read((char*)&b, sizeof(b))) {

        if(strcmp(b.title, searchTitle) == 0) {
            b.displayBook();
            found = true;
        }
    }

    file.close();

    if(!found)
        cout << "\nBook Not Found!\n";
}

void searchByAuthor() {

    char searchAuthor[50];
    bool found = false;

    cout << "Enter Author Name: ";
    cin.ignore();
    cin.getline(searchAuthor, 50);

    Book b;

    ifstream file("library.dat", ios::binary);

    while(file.read((char*)&b, sizeof(b))) {

        if(strcmp(b.author, searchAuthor) == 0) {
            b.displayBook();
            found = true;
        }
    }

    file.close();

    if(!found)
        cout << "\nNo Books Found!\n";
}

void issueBook() {

    int id;
    bool found = false;

    cout << "Enter Book ID: ";
    cin >> id;

    Book b;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&b, sizeof(b))) {

        if(b.bookID == id) {

            if(b.issued) {
                cout << "\nBook Already Issued!\n";
            }
            else {

                b.issued = true;

                int pos = file.tellg();
                file.seekp(pos - sizeof(b));

                file.write((char*)&b, sizeof(b));

                cout << "\nBook Issued Successfully!\n";
            }

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nBook Not Found!\n";
}

void returnBook() {

    int id;
    bool found = false;

    cout << "Enter Book ID: ";
    cin >> id;

    Book b;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&b, sizeof(b))) {

        if(b.bookID == id) {

            if(!b.issued) {
                cout << "\nBook Already Available!\n";
            }
            else {

                b.issued = false;

                int pos = file.tellg();
                file.seekp(pos - sizeof(b));

                file.write((char*)&b, sizeof(b));

                cout << "\nBook Returned Successfully!\n";
            }

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nBook Not Found!\n";
}

int main() {

    int choice;

    do {

        cout << "\n\n===== LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search by Title";
        cout << "\n4. Search by Author";
        cout << "\n5. Issue Book";
        cout << "\n6. Return Book";
        cout << "\n7. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchByTitle();
            break;

        case 4:
            searchByAuthor();
            break;

        case 5:
            issueBook();
            break;

        case 6:
            returnBook();
            break;

        case 7:
            cout << "\nExiting...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while(choice != 7);

    return 0;
}
