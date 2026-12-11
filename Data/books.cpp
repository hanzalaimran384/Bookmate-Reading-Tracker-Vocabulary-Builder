#include "books.h"

int calculateRemainingPages(const Book &book)
{
    return book.totalPages - book.pagesRead;
}

double calculatePercentage(const Book &book)
{
    if (book.totalPages <= 0)
    {
        return 0.0;
    }

    return (static_cast<double>(book.pagesRead) /
            book.totalPages) * 100.0;
}

bool saveBookVocabulary(const Book &book)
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
        fout << book.learnedWords[i][0] << "|"
             << book.learnedWords[i][1] << endl;
    }

    fout.close();
    return true;
}

bool loadBookVocabulary(Book &book)
{
    string fileName = "data/book_" + to_string(book.id) + ".txt";
    ifstream fin(fileName.c_str());

    book.learnedCount = 0;

    // A book may not have a vocabulary file until its first saved word.
    if (!fin)
    {
        return true;
    }

    string line;

    while (getline(fin, line) &&
           book.learnedCount < MAX_WORDS_PER_BOOK)
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        size_t separator = line.find('|');

        if (separator == string::npos)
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

bool loadBooks(Book books[], int &bookCount)
{
    ifstream fin(BOOKS_FILE.c_str());

    bookCount = 0;

    if (!fin)
    {
        // It is normal for this file not to exist on the first run.
        return true;
    }

    string line;

    while (getline(fin, line) && bookCount < MAX_BOOKS)
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        string fields[4];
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

            fields[i] = line.substr(0, separator);
            line = line.substr(separator + 1);
        }

        if (!validRecord)
        {
            continue;
        }

        fields[3] = line;

        try
        {
            books[bookCount].id = stoi(fields[0]);
            books[bookCount].title = fields[1];
            books[bookCount].totalPages = stoi(fields[2]);
            books[bookCount].pagesRead = stoi(fields[3]);
        }
        catch (...)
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

bool saveBooks(const Book books[], int bookCount)
{
    ofstream fout(BOOKS_FILE.c_str());

    if (!fout)
    {
        cout << "Could not save books file." << endl;
        return false;
    }

    fout << "# id|title|total_pages|pages_read" << endl;

    for (int i = 0; i < bookCount; i++)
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

void addBook(Book books[], int &bookCount)
{
    if (bookCount >= MAX_BOOKS)
    {
        cout << "You cannot add more than "
             << MAX_BOOKS << " books." << endl;
        return;
    }

    Book newBook;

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

    if (newBook.title.empty() || newBook.title.find('|') != string::npos)
    {
        cout << "Invalid title. Title cannot be empty or contain |." << endl;
        return;
    }

    cout << "Enter total pages: ";
    if (!(cin >> newBook.totalPages))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid page count." << endl;
        return;
    }
    cin.ignore(10000, '\n');

    if (newBook.totalPages <= 0)
    {
        cout << "Total pages must be greater than zero." << endl;
        return;
    }

    newBook.pagesRead = 0;
    newBook.learnedCount = 0;

    books[bookCount] = newBook;
    bookCount++;

    saveBooks(books, bookCount);
    cout << "Book added successfully. Book ID: "
         << newBook.id << endl;
}