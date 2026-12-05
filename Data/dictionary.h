#ifndef DICTIONARY_H
#define DICTIONARY_H

#include "common.h"

// Load dictionary from file
bool loadDictionary(Word dictionary[], int &wordCount);

// Save dictionary into file
bool saveDictionary(const Word dictionary[], int wordCount);

// Search using Linear Search
int searchWord(
    const Word dictionary[],
    int wordCount,
    const string &target
);

// Display one word
void displayWordDetails(const Word dictionary[], int index);

// Display complete dictionary
void displayDictionary(const Word dictionary[], int wordCount);

// Add a new word
bool addDictionaryWord(
    Word dictionary[],
    int &wordCount,
    const string &target
);

#endif