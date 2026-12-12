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
void displayBooks(const Book books[], int bookCount) // Display the list of books along with their details
{
    if (bookCount == 0) // Check if there are no books to display
    {
        cout << "No books have been added yet." << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++) // Loop through each book and display its details, including ID, title, total pages, pages read, remaining pages, completion percentage, and learned words count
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

int searchBook( // Search for a book by title and return its index in the array, or -1 if not found
    const Book books[],
    int bookCount,
    const string &title
)
{
    string target = toLowerCase(title); // Convert the search title to lowercase for case-insensitive comparison

    for (int i = 0; i < bookCount; i++) // Loop through each book and compare its title (in lowercase) with the search title
    {
        if (toLowerCase(books[i].title) == target)
        {
            return i;
        }
    }

    return -1;
}

void updateProgress(Book books[], int index, int bookCount) // Update the reading progress for a specific book by allowing the user to input the new number of pages read
{
    if (index < 0)
    {
        cout << "Invalid book selection." << endl;
        return;
    }

    int newPagesRead; // Prompt the user to enter the updated number of pages read for the selected book and validate the input to ensure it is within the valid range (0 to total pages)

    cout << "Book: " << books[index].title << endl;
    cout << "Current pages read: "
         << books[index].pagesRead << endl;
    cout << "Enter updated pages read: ";

    if (!(cin >> newPagesRead)) // Validate the input to ensure it is a valid integer
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input." << endl;
        return;
    }
    cin.ignore(10000, '\n'); // Clear the input buffer to remove any remaining characters after reading the integer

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

bool addWordToBook( // Add a learned word and its meaning to a specific book's vocabulary list, ensuring that the word is not already present and that the maximum limit of learned words has not been exceeded
    Book books[],
    int bookIndex,
    const string &word,
    const string &meaning
)
{
    if (bookIndex < 0 || bookIndex >= MAX_BOOKS) // Validate the book index to ensure it is within the valid range
    {
        cout << "Invalid book index." << endl;
        return false;
    }

    Book &selectedBook = books[bookIndex];

    for (int i = 0; i < selectedBook.learnedCount; i++) // Check if the word is already present in the book's learned words list (case-insensitive comparison)
    {
        if (toLowerCase(selectedBook.learnedWords[i][0]) ==
            toLowerCase(word))
        {
            cout << "This word is already saved for this book." << endl;
            return false;
        }
    }

    if (selectedBook.learnedCount >= MAX_WORDS_PER_BOOK) // Check if the maximum limit of learned words for the book has been reached
    {
        cout << "This book has reached its 50-word vocabulary limit."
             << endl;
        return false;
    }

    int index = selectedBook.learnedCount;
    selectedBook.learnedWords[index][0] = word;
    selectedBook.learnedWords[index][1] = meaning;
    selectedBook.learnedCount++;

    saveBookVocabulary(selectedBook);
    return true;
}

void displayBookVocabulary(const Book &book) // Display the learned words and their meanings for a specific book, or indicate if no vocabulary has been saved for the book
{
    cout << "\nVocabulary for: " << book.title << endl;

    if (book.learnedCount == 0)
    {
        cout << "No vocabulary has been saved for this book." << endl;
        return;
    }

    for (int i = 0; i < book.learnedCount; i++) // Loop through each learned word and display its word and meaning
    {
        cout << i + 1 << ". "
             << book.learnedWords[i][0] << " - "
             << book.learnedWords[i][1] << endl;
    }
}
