#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

const int MAX_BOOKS = 10;
const int MAX_WORDS_PER_BOOK = 50;
const int MAX_DICTIONARY_WORDS = 500;
const int MAX_EXAMPLES = 2;

const string DICTIONARY_FILE = "data/dictionary.txt";
const string BOOKS_FILE = "data/books.txt";

struct Word
{
    string word;
    string meaning;
    string partOfSpeech;
    string examples[MAX_EXAMPLES];
    bool predefined;
};

struct Book
{
    int id;
    string title;
    int totalPages;
    int pagesRead;

    string learnedWords[MAX_WORDS_PER_BOOK][2];

    int learnedCount;
};

inline string toLowerCase(string value)
{
    for (int i = 0; i < static_cast<int>(value.length()); i++)
    {
        value[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(value[i]))
        );
    }

    return value;
}

#endif