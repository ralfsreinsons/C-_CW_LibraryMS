
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <exception>

#include "json.hpp"

using namespace std;

using json = nlohmann::json;

struct Book
{
    int id;
    string title;
    string author;
    int year;
    string genre;
    bool isRead;
    int rating;
};

//Book to JSON
void to_json(json& j, const Book& b)
{
    j = {
        {"id", b.id},
        {"title", b.title},
        {"author", b.author},
        {"year", b.year},
        {"genre", b.genre},
        {"isRead", b.isRead},
        {"rating", b.rating}
    };
}

//Json to book
void from_json(const json& j, Book& b)
{
    j.at("id").get_to(b.id);
    j.at("title").get_to(b.title);
    j.at("author").get_to(b.author);
    j.at("year").get_to(b.year);
    j.at("genre").get_to(b.genre);
    j.at("isRead").get_to(b.isRead);
    j.at("rating").get_to(b.rating);
}

const string FILE_NAME = "books.json";

vector<Book>  library;

int nextId = 1;

// empty or only contains spaces.

bool isEmpty(string text)
{
    return text.find_first_not_of(" \t\n\r") == string::npos;

}


string readText()
{
    string text;

    while (true)
    {
        getline(cin, text);

        if (isEmpty(text))
        {
            cout << "This cannot be empty. Try again: ";
        }
        else
        {
            return text;
        }
    }
}

// Gets usable year.
int readYear()
{

    int year;

    while (true)
    {

        cout << "Enter year: ";

        if (cin >> year){
            cin.ignore(1000, '\n');

            if (year >= 1 && year <= 2026)
            {
                return year;
            }

            cout << "Enter a year between 1 and 2026.\n";
        }
        else
        {

            cout << "Please enter a number.\n";
            cin.clear();

            cin.ignore(1000, '\n');
        }
    }
}

// Makes text lowercase to compare

string toLower(string text)
{
    for (size_t i = 0; i < text.length(); i++)
    {
        text[i] = tolower(text[i]);
    }
    return text;
}


int readChoice()
{
    int choice;

    if (cin >> choice)
    {

        cin.ignore(1000, '\n');
        return choice;
        
    }

    cin.clear();
    cin.ignore(1000, '\n');

    return -1;
}


int readId()
{
    cout << "Enter book ID: ";
    return readChoice();
}


// Find a book using its ID
Book* findBook(int id)
{
    for (Book& book : library)
    {
        if (book.id == id)
        {
            return &book;
        }
    }
    return nullptr;
}


// Save the library so changes are not lost
// Save the library so changes are not lost
void saveLibrary()
{
    try
    {
        json data = library;
        string text = data.dump(4);   // NEW: convert BEFORE opening the file

        ofstream file(FILE_NAME);     // opening empties the file

        if (!file.is_open())
        {
            cout << "Could not save the library.\n";
            return;
        }

        file << text;                 // CHANGED: write the prepared text
        file.close();

        cout << "Library saved.\n";
    }
    catch (const exception& e)
    {
        cout << "Saving error: " << e.what() << "\n";   // CHANGED: show the reason
    }
}

// Load saved books
void loadLibrary()
{
    ifstream file(FILE_NAME);

    if (!file.is_open())
    {
        cout << "No saved library found. Starting a new one.\n";
        return;
    }

    try

    {
        if (file.peek() == ifstream::traits_type::eof())
        {
            cout << "The library file is empty.\n";

            return;
        }
        

        json data;
        file >> data;


        vector<Book> loaded = data.get<vector<Book> >();

        for (const Book& b : loaded)
        {
            if (b.id <= 0 ||
                isEmpty(b.title) ||
                isEmpty(b.author) ||
                b.year < 1 ||
                b.year > 2026 ||
                isEmpty(b.genre))
            {
                cout << "Invalid book information in the file.\n";
                return;
            }
        }


        library = loaded;

        for (const Book& b : library)
        {
            if (b.id >= nextId)

            {
                nextId = b.id + 1;
            }
        }

        cout << library.size() << " books loaded.\n";
    }
    catch (const exception& e)
    {
        cout << "Loading error: " << e.what() << "\n";
    }
}



bool Exists(const string& title, const string& author){

    for (const Book& book : library)

    {
        if (toLower(book.title) == toLower(title) &&

            toLower(book.author) == toLower(author))
        {

            return true;
        }
    }

    return false;
}

void addBook()
{
    Book book;

    cout << "\nEnter book title: ";
    book.title = readText();

    cout << "Enter author: ";
    book.author = readText();

    if (Exists(book.title, book.author))

    {
        cout << "This book is already in your library!\n";

        return;
    }

    book.id = nextId++;

    book.year = readYear();

    cout << "Enter genre: ";
    book.genre = readText();

    book.isRead = false;
    book.rating = 0;

    library.push_back(book);

    saveLibrary();

    cout << "Book added!!y!\n";
}


void printB(const Book& book)
{
    cout << "\nID: " << book.id << endl;
    cout << "Title: " << book.title << endl;
    cout << "Author: " << book.author << endl;
    cout << "Year: " << book.year << endl;
    cout << "Genre: " << book.genre << endl;
    cout << "Status: " << (book.isRead ? "Read" : "Not read") << endl;
    cout << "Rating: " << (book.rating ? to_string(book.rating) : "not rated") << endl;
    cout << "---\n";
}

void displayBooks()
{
    if (library.empty())
    {
        cout << "\nYour library is empty.\n";
        return;
    }

    cout << "\n Books in library ------>\n";

    for (const Book& book : library)
    {
        printB(book);

    }
}

// Read and Not read.
void markRead(){

    if (library.empty())

    {
        cout << "\nYour library is empty.\n";
        return;
    } 

    Book* book = findBook(readId());

    if (book == nullptr)

    {
        cout << "No book with that ID.\n";
        return;
    }

    if (book->isRead)

    {
        book->isRead = false;
        cout << "\"" << book->title << "\" is now marked as not read.\n";
    }
    else
    {
        book->isRead = true;

        cout << "\"" << book->title << "\" is now marked as read.\n";
    }

    saveLibrary();
}

void Rate(){
    Book* book = findBook(readId());
        if (book == nullptr)
    {
        cout << "No book with that ID.\n";
        return;
    }



    cout<<"Enter rating for the book ";
    int rating = readChoice();

    if(rating>=1 && rating<=5){

        cout<<"You rated the book "<<book->title<<" with "<<rating<<" stars.\n";
        book->rating = rating;  

        saveLibrary();
    }
    else{
        cout<<"Invalid rating. Please enter a number between 1 and 5.\n";
    }

}




//Deletes book and saves library to not lose changes

void deleteBook()
{
    if (library.empty())
    {
        cout << "Your library is empty.\n";
        return;
    }

    int id = readId();
    bool found = false;

    for (size_t i = 0; i < library.size(); i++)
    {
        if (library[i].id == id)
        {
            cout << "Delete " << library[i].title << "? (y/n): ";

            string answer;
            getline(cin, answer);

            if (toLower(answer) == "y")
            {
                library.erase(library.begin() + i);
                saveLibrary();
                cout << "Book deleted.\n";
            }
            else
            {
                cout << "Cancelled.\n";
            }

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "No book with that ID.\n";
    }
}

void editBook()
{
    if (library.empty())
    {
        cout << "\nYour library is empty.\n";
        return;
    }

    Book* book = findBook(readId());

    if (book == nullptr)
    {
        cout << "No book with that ID.\n";
        return;
    }

    printB(*book);

    cout << "What do you want to edit?\n";

    cout << "1. Title\n2. Author\n3. Year\n4. Genre\n5. Cancel\n";
    cout << "Choose: ";

    switch (readChoice())
    {
        case 1:
        {
            cout << "New title: ";
            string newTitle = readText();

            if (Exists(newTitle, book->author ))
            {
                cout << "Another book already has this title and author.\n";
                return;
            }

            book->title = newTitle;
            break;
        }

        case 2:
        {

            cout << "New author: ";
            string newAuthor = readText();

            if (Exists(book->title, newAuthor) )
            {

                cout << "Another book already has this title and author.\n";
                return;
            }

            book->author = newAuthor;
            break;
        }

        case 3:
            book->year = readYear();
            break;

        case 4:
            cout << "New genre: ";
            book->genre = readText();
            break;

        case 5:
            cout << "Cancelled.\n";
            return;

        default:
            cout << "Invalid option.\n";
            return;
    }

    saveLibrary();
    cout << "Book updated.\n";
}
void searchBooks()
{
    cout << "\nSearch by title or author): ";

    string query = toLower(readText());
    bool found = false;

    for (const Book& book : library)
    {
        if (toLower(book.title).find(query) != string::npos ||
            toLower(book.author).find(query) != string::npos)
        {
            printB(book);
            found = true;
        }
    }

    if (!found)
    {
        cout << "No books found.\n";
    }
}




int main()
{
    loadLibrary();

    int choice;

    do
    {
        cout << "\n===== PERSONAL LIBRARY =====\n";
        cout << "1. Add a book\n";
        cout << "2. Display books\n";
        cout << "3. Mark book as read / not read\n";
        cout << "4. Edit a book\n";
        cout << "5. Delete a book\n";
        cout << "6. Search books\n";
        cout << "7. Add Rating to a book\n";
        cout << "8. Exit\n";
        cout << "Choose an option: ";

        choice = readChoice();

        switch (choice)
        {
            case 1: addBook();      break;
            case 2: displayBooks(); break;
            case 3: markRead();   break;
            case 4: editBook();     break;
            case 5: deleteBook();   break;
            case 6: searchBooks();  break;
            case 7: Rate(); break;
            case 8: cout << "Goodbye!\n"; break;
            default: cout << "Invalid option. Try again.\n";
        }

    } while (choice != 8);

    return 0;
}

