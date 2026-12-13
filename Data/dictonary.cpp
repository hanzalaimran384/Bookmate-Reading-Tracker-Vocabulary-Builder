#include "dictionary.h"
#include <sstream>

// =====================================
// 1. LOAD DICTIONARY
// =====================================

//loading the dictonary from files to arrays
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

// =====================================
// 3. LINEAR SEARCH
// =====================================

int searchWord(
    const Word dictionary[],  //just reading the dictionary not updatin it
    int wordCount,
    const string &target  // target means the word user searched for 
)
{
    for (int i = 0; i < wordCount; i++)
    {
        if (toLowerCase(dictionary[i].word) ==
            toLowerCase(target))
        {
            return i;  // returns the index at which the words exist in our dictionary
        }
    }

    return -1;  // if word does exist in dictionary then it returns -1
}
 

// =====================================
// 4. DISPLAY ONE WORD
// =====================================

void displayWordDetails(const Word dictionary[], int index)
{
    if (index < 0)
    {
        return;
    }

    cout << "\nWord: "
         << dictionary[index].word;

    cout << "\nMeaning: "
         << dictionary[index].meaning;

    cout << "\nPart of Speech: "
         << dictionary[index].partOfSpeech;

    cout << "\nExample 1: "
         << dictionary[index].examples[0];

    cout << "\nExample 2: "
         << dictionary[index].examples[1];

    cout << endl;
}

// =====================================
// 5. DISPLAY COMPLETE DICTIONARY
// =====================================

void displayDictionary(const Word dictionary[], int wordCount)
{
    for (int i = 0; i < wordCount; i++)
    {
        cout << "\n----------------------";

        displayWordDetails(dictionary, i);
    }
}


// =====================================
// 6. ADD NEW WORD
// =====================================

bool addDictionaryWord(
    Word dictionary[],
    int &wordCount,
    const string &target
)
{
    // Check whether word already exists(duplicate word checking)
    if (searchWord(dictionary, wordCount, target) != -1)
    {
        cout << "\nThis word already exists!";
        return false;
    }

    // Check dictionary capacity
    if (wordCount >= MAX_DICTIONARY_WORDS)
    {
        cout << "\nDictionary is full!";
        return false;
    }

    char choice;

    cout << "\nWord not found.";
    cout << "\nDo you want to add it? (Y/N): ";
    cin >> choice;
    cin.ignore(10000, '\n');

    if (choice != 'Y' && choice != 'y') //terminating the loop if user puts any other number other than y/n
    { 
        return false;
    }

    Word newWord;

    newWord.word = toLowerCase(target);

    cout << "Enter meaning: ";
    getline(cin, newWord.meaning);

    newWord.partOfSpeech = "Not provided";

    newWord.examples[0] = "Not provided";
    newWord.examples[1] = "Not provided";

    newWord.predefined = false;  //indicates that word is not form our existing dictionary

    dictionary[wordCount] = newWord;

    wordCount++;  //

    if (!saveDictionary(dictionary, wordCount))
    {
        wordCount--;
        return false;
    }

    cout << "\nWord added successfully!";

    return true;
}
