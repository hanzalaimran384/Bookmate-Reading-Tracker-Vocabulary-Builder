#ifndef BOOKS_H
#define BOOKS_H

#include "common.h"

bool loadBooks(Book books[], int &bookCount);
bool saveBooks(const Book books[], int bookCount);

void addBook(Book books[], int &bookCount);
void displayBooks(const Book books[], int bookCount);

int searchBook(
    const Book books[],
    int bookCount,
    const string &title
);

void updateProgress(Book books[], int index, int bookCount);

int calculateRemainingPages(const Book &book);
double calculatePercentage(const Book &book);

bool saveBookVocabulary(const Book &book);
bool loadBookVocabulary(Book &book);

bool addWordToBook(
    Book books[],
    int bookIndex,
    const string &word,
    const string &meaning
);

void displayBookVocabulary(const Book &book);

#endif
