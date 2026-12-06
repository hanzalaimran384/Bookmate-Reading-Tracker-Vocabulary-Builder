#include "dictionary.h"
#include <sstream>

// =====================================
// 1. LOAD DICTIONARY
// =====================================

//loading the dictonary
bool loadDictionary(Word dictionary[], int &wordCount)
{
    ifstream file(DICTIONARY_FILE);

    if (!file)
    {
        return false;
    }

    wordCount = 0;
    string line;
//using getline to take data from dictonary
    while (getline(file, line) &&
           wordCount < MAX_DICTIONARY_WORDS)
    {
        if (line.empty())
        {
            continue;
        }

        stringstream ss(line);

        Word w;
//breaking the whole line and giving each word to status 
        getline(ss, w.word, '|');
        getline(ss, w.meaning, '|');
        getline(ss, w.partOfSpeech, '|');
        getline(ss, w.examples[0], '|');
        getline(ss, w.examples[1], '|');

        string status;

        if (getline(ss, status, '|'))
        {
            w.predefined = (status == "1");
        }
        else
        {
            w.predefined = true;
        }

        if (w.partOfSpeech.empty())
            w.partOfSpeech = "Not provided";

        if (w.examples[0].empty())
            w.examples[0] = "Not provided";

        if (w.examples[1].empty())
            w.examples[1] = "Not provided";

        dictionary[wordCount] = w;

        wordCount++;
    }
//closing our file 
    file.close();

    return true;
}

// =====================================
// 2. SAVE DICTIONARY
// =====================================

bool saveDictionary(const Word dictionary[], int wordCount)
{
    ofstream file(DICTIONARY_FILE);

    if (!file)
    {
        return false;
    }
          // adding data from dictionary to files 
    for (int i = 0; i < wordCount; i++)
    {
        file << dictionary[i].word << "|"
             << dictionary[i].meaning << "|"
             << dictionary[i].partOfSpeech << "|"
             << dictionary[i].examples[0] << "|"
             << dictionary[i].examples[1] << "|"
             << dictionary[i].predefined << endl;
    }

    file.close();

    return true;
}
