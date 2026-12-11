#include "books.h"

int calculateRemainingPages(const Book &book) // Calculate the number of pages remaining to be read
{
    return book.totalPages - book.pagesRead;
}

double calculatePercentage(const Book &book) // Calculate the percentage of the book that has been read
{
    if (book.totalPages <= 0)
    {
        return 0.0;
    }

    return (static_cast<double>(book.pagesRead) /
            book.totalPages) * 100.0;
}

bool saveBookVocabulary(const Book &book) // Save the learned words for a specific book to a file
{
    string fileName = "data/book_" + to_string(book.id) + ".txt";
    ofstream fout(fileName.c_str());

    if (!fout)
    {
        cout << "Could not save vocabulary file: "
             << fileName << endl;
        return false;
    }

    fout << "# word|meaning" << endl;

    for (int i = 0; i < book.learnedCount; i++)
    {
        fout << book.learnedWords[i][0] << "|" // we used array of learned words, where each word has a meaning associated with it
             << book.learnedWords[i][1] << endl;
    }

    fout.close();
    return true;
}

bool loadBookVocabulary(Book &book) // Load the learned words for a specific book from a file
{
    string fileName = "data/book_" + to_string(book.id) + ".txt";
    ifstream fin(fileName.c_str());

    book.learnedCount = 0;

    // A book may not have a vocabulary file until its first saved word.
    if (!fin)
    {
        return true;
    }

    string line; // Read each line from the vocabulary file and parse the word and its meaning

    while (getline(fin, line) && 
           book.learnedCount < MAX_WORDS_PER_BOOK)
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        size_t separator = line.find('|');

        if (separator == string::npos) // If the line does not contain a separator, skip it
        {
            continue;
        }

        book.learnedWords[book.learnedCount][0] =
            line.substr(0, separator);

        book.learnedWords[book.learnedCount][1] =
            line.substr(separator + 1);

        book.learnedCount++;
    }

    fin.close();
    return true;
}

bool loadBooks(Book books[], int &bookCount) // Load the list of books from the books file
{
    ifstream fin(BOOKS_FILE.c_str()); // Open the books file for reading 

    bookCount = 0;

    if (!fin)
    {
        // It is normal for this file not to exist on the first run.
        return true;
    }

    string line;

    while (getline(fin, line) && bookCount < MAX_BOOKS) // Read each line from the books file and breaks the book information in smaller parts .
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        string fields[4]; // Array to hold the parsed fields: id, title, totalPages, pagesRead
        size_t separator;
        bool validRecord = true;

        for (int i = 0; i < 3; i++)
        {
            separator = line.find('|');

            if (separator == string::npos)
            {
                validRecord = false;
                break;
            }

            fields[i] = line.substr(0, separator); // Extract the field before the separator
            line = line.substr(separator + 1);
        }

        if (!validRecord)
        {
            continue;
        }

        fields[3] = line;

        try // Convert the parsed fields to the appropriate data types and assign them to the book structure
        {
            books[bookCount].id = stoi(fields[0]);
            books[bookCount].title = fields[1];
            books[bookCount].totalPages = stoi(fields[2]);
            books[bookCount].pagesRead = stoi(fields[3]);
        }
        catch (...) // If any conversion fails, it skips the record
        {
            continue;
        }

        if (books[bookCount].totalPages <= 0)
        {
            continue;
        }

        if (books[bookCount].pagesRead < 0)
        {
            books[bookCount].pagesRead = 0;
        }

        if (books[bookCount].pagesRead >
            books[bookCount].totalPages)
        {
            books[bookCount].pagesRead =
                books[bookCount].totalPages;
        }

        books[bookCount].learnedCount = 0;
        loadBookVocabulary(books[bookCount]);
        bookCount++;
    }

    fin.close();
    return true;
}

bool saveBooks(const Book books[], int bookCount) // Save the list of books to the books file
{
    ofstream fout(BOOKS_FILE.c_str());

    if (!fout)
    {
        cout << "Could not save books file." << endl;
        return false;
    }

    fout << "# id|title|total_pages|pages_read" << endl;

    for (int i = 0; i < bookCount; i++) // Write each book's information to the file, separating fields with '|'
    {
        fout << books[i].id << "|"
             << books[i].title << "|"
             << books[i].totalPages << "|"
             << books[i].pagesRead << endl;

        saveBookVocabulary(books[i]);
    }

    fout.close();
    return true;
}

void addBook(Book books[], int &bookCount) // Add a new book to the list of books
{
    if (bookCount >= MAX_BOOKS) // Check if the maximum number of books has been reached
    {
        cout << "You cannot add more than "
             << MAX_BOOKS << " books." << endl;
        return;
    }

    Book newBook; // Create a new book structure and assign it a unique ID based on the existing books

    newBook.id = 1;
    for (int i = 0; i < bookCount; i++)
    {
        if (books[i].id >= newBook.id)
        {
            newBook.id = books[i].id + 1;
        }
    }

    cout << "Enter book title: ";
    getline(cin, newBook.title);

    if (newBook.title.empty() || newBook.title.find('|') != string::npos) // Validate the title to ensure it is not empty and does not contain the '|' character
    {
        cout << "Invalid title. Title cannot be empty or contain |." << endl;
        return;
    }

    cout << "Enter total pages: ";
    if (!(cin >> newBook.totalPages)) // Validate the total pages input to ensure it is a valid integer
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid page count." << endl;
        return;
    }
    cin.ignore(10000, '\n');

    if (newBook.totalPages <= 0) // Validate that the total pages is greater than zero
    {
        cout << "Total pages must be greater than zero." << endl; 
        return;
    }

    newBook.pagesRead = 0;
    newBook.learnedCount = 0; // Initialize the learned count to zero

    books[bookCount] = newBook;
    bookCount++;

    saveBooks(books, bookCount); // Save the updated list of books to the file after adding the new book
    cout << "Book added successfully. Book ID: "
         << newBook.id << endl;
}