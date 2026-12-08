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

