
#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_BOOKS = 10;
const int MAX_WORDS_PER_BOOK = 50;
const int MAX_DICTIONARY_WORDS = 500;
const int MAX_EXAMPLES = 2;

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

    // Column 0 = word, Column 1 = meaning
    string learnedWords[MAX_WORDS_PER_BOOK][2];

    int learnedCount;
};

#endif
