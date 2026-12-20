
#include "books.h"

// Calculate the number of pages remaining to be read
int calculateRemainingPages(const Book &book)
{
    return book.totalPages - book.pagesRead;
}

// Calculate the percentage of the book that has been read
double calculatePercentage(const Book &book)
{
    if (book.totalPages <= 0)
    {
        return 0.0;
    }

    return (static_cast<double>(book.pagesRead) /
            book.totalPages) * 100.0;
}


// Save the learned words for a specific book to a file
bool saveBookVocabulary(const Book &book)
{
    string fileName = "book_" + to_string(book.id) + ".txt";

    ofstream fout(fileName.c_str());

    if (!fout)
    {
        cout << "Could not save vocabulary file: "
             << fileName << endl;
        return false;
    }

    fout << "# word|meaning" << endl;

    // Write all learned words and their meanings
    for (int i = 0; i < book.learnedCount; i++)
    {
        fout << book.learnedWords[i][0] << "|"
             << book.learnedWords[i][1] << endl;
    }

    fout.close();
    return true;
}


// Load the learned words for a specific book from a file
bool loadBookVocabulary(Book &book)
{
    string fileName = "book_" + to_string(book.id) + ".txt";

    ifstream fin(fileName.c_str());

    book.learnedCount = 0;

    // A book may not have a vocabulary file before its first saved word
    if (!fin)
    {
        return true;
    }

    string line;

    // Read each line from the vocabulary file
    while (getline(fin, line) &&
           book.learnedCount < MAX_WORDS_PER_BOOK)
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        size_t separator = line.find('|');

        // Skip lines without a separator
        if (separator == string::npos)
        {
            continue;
        }

        // Store the word in column 0
        book.learnedWords[book.learnedCount][0] =
            line.substr(0, separator);

        // Store the meaning in column 1
        book.learnedWords[book.learnedCount][1] =
            line.substr(separator + 1);

        book.learnedCount++;
    }

    fin.close();
    return true;
}


// Load the list of books from the books file
bool loadBooks(Book books[], int &bookCount)
{
    ifstream fin(BOOKS_FILE.c_str());

    bookCount = 0;

    // It is normal for this file not to exist on the first run
    if (!fin)
    {
        return true;
    }

    string line;

    while (getline(fin, line) && bookCount < MAX_BOOKS)
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        // Array to hold id, title, totalPages and pagesRead
        string fields[4];

        size_t separator;
        bool validRecord = true;

        // Separate the four fields using |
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

        // Convert the fields into the required data types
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

        // Correct invalid pagesRead values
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

        // Load this book's vocabulary
        loadBookVocabulary(books[bookCount]);

        bookCount++;
    }

    fin.close();
    return true;
}


// Save the list of books to the books file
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

        // Save the vocabulary of each book
        if (!saveBookVocabulary(books[i]))
        {
            fout.close();
            return false;
        }
    }

    fout.close();
    return true;
}


// Add a new book to the list of books
void addBook(Book books[], int &bookCount)
{
    // Check if the maximum number of books has been reached
    if (bookCount >= MAX_BOOKS)
    {
        cout << "You cannot add more than "
             << MAX_BOOKS << " books." << endl;
        return;
    }

    // Create a new book structure and assign a unique ID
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

    // Validate the title
    if (newBook.title.empty() ||
        newBook.title.find('|') != string::npos)
    {
        cout << "Invalid title. Title cannot be empty or contain |."
             << endl;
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

    // Initialize reading progress and vocabulary count
    newBook.pagesRead = 0;
    newBook.learnedCount = 0;

    books[bookCount] = newBook;
    bookCount++;

    saveBooks(books, bookCount);

    cout << "Book added successfully. Book ID: "
         << newBook.id << endl;
}


// Display the list of books along with their details
void displayBooks(const Book books[], int bookCount)
{
    if (bookCount == 0)
    {
        cout << "No books have been added yet." << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++)
    {
        cout << "\nBook ID: " << books[i].id << endl;
        cout << "Title: " << books[i].title << endl;
        cout << "Total pages: " << books[i].totalPages << endl;
        cout << "Pages read: " << books[i].pagesRead << endl;

        cout << "Pages remaining: "
             << calculateRemainingPages(books[i]) << endl;

        cout << "Completed: "
             << calculatePercentage(books[i]) << "%" << endl;

        cout << "Learned words: "
             << books[i].learnedCount << endl;
    }
}


// Search for a book by title and return its array index
int searchBook(
    const Book books[],
    int bookCount,
    const string &title
)
{
    string target = toLowerCase(title);

    for (int i = 0; i < bookCount; i++)
    {
        if (toLowerCase(books[i].title) == target)
        {
            return i;
        }
    }

    return -1;
}


// Update the reading progress for a specific book
void updateProgress(Book books[], int index, int bookCount)
{
    if (index < 0 || index >= bookCount)
    {
        cout << "Invalid book selection." << endl;
        return;
    }

    int newPagesRead;

    cout << "Book: " << books[index].title << endl;

    cout << "Current pages read: "
         << books[index].pagesRead << endl;

    cout << "Enter updated pages read: ";

    if (!(cin >> newPagesRead))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input." << endl;
        return;
    }

    cin.ignore(10000, '\n');

    if (newPagesRead < 0 ||
        newPagesRead > books[index].totalPages)
    {
        cout << "Pages read must be between 0 and "
             << books[index].totalPages << "." << endl;
        return;
    }

    books[index].pagesRead = newPagesRead;

    saveBooks(books, bookCount);

    cout << "Reading progress updated." << endl;
}


// Add a learned word and its meaning to a specific book
bool addWordToBook(
    Book books[],
    int bookIndex,
    const string &word,
    const string &meaning
)
{
    // Validate the selected book index
    if (bookIndex < 0 || bookIndex >= MAX_BOOKS)
    {
        cout << "Invalid book index." << endl;
        return false;
    }

    // Access the selected book
    Book &selectedBook = books[bookIndex];

    // Check whether the word is already saved
    for (int i = 0; i < selectedBook.learnedCount; i++)
    {
        if (toLowerCase(selectedBook.learnedWords[i][0]) ==
            toLowerCase(word))
        {
            cout << "This word is already saved for this book."
                 << endl;
            return false;
        }
    }

    // Check the maximum vocabulary limit
    if (selectedBook.learnedCount >= MAX_WORDS_PER_BOOK)
    {
        cout << "This book has reached its 50-word vocabulary limit."
             << endl;
        return false;
    }

    // Find the next empty position in the 2D array
    int index = selectedBook.learnedCount;

    // Store the word in column 0
    selectedBook.learnedWords[index][0] = word;

    // Store the meaning in column 1
    selectedBook.learnedWords[index][1] = meaning;

    // Increase the learned word count
    selectedBook.learnedCount++;

    // Save the updated vocabulary in the file
    if (!saveBookVocabulary(selectedBook))
    {
        // Restore the previous count if saving fails
        selectedBook.learnedCount--;

        cout << "Word could not be saved!" << endl;
        return false;
    }

    cout << "Word saved successfully!" << endl;

    return true;
}

// Recursive function to display learned vocabulary
void displayVocabularyRecursive(const Book &book, int index)
{
    // Base case: Stop when all words are displayed
    if (index >= book.learnedCount)
    {
        return;
    }

    cout << index + 1 << ". "
         << book.learnedWords[index][0] << " - "
         << book.learnedWords[index][1] << endl;

    // Recursive call to display the next word
    displayVocabularyRecursive(book, index + 1);
}


// Display vocabulary using pointer and recursion
void displayBookVocabulary(const Book &book)
{
    // Pointer stores the address of the selected book
    const Book *bookPtr = &book;

    cout << "\nVocabulary for: " << bookPtr->title << endl;

    if (bookPtr->learnedCount == 0)
    {
        cout << "No vocabulary has been saved for this book."
             << endl;
        return;
    }

    displayVocabularyRecursive(*bookPtr, 0);
}
