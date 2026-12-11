#include<iostream>
#include "books.h"
#include "dictionary.h"
#include "common.h"
using namespace std;
int main(){
    Word dictionary[MAX_DICTIONARY_WORDS];
    Book books[MAX_BOOKS];
    int wordCount = 0;
    int bookCount = 0;
    // Load dictionary
if (!loadDictionary(dictionary, wordCount))
{
    cout << "Dictionary file could not be opened!\n";
}
// Load books
// if (!loadBooks(books, bookCount))
// {
//     cout << "Books file could not be opened!\n";
// }

int choice;

do
{
    cout << "\n========== BOOKMATE ==========\n";

    cout << "1. Add New Book\n";
    cout << "2. Display All Books\n";
    cout << "3. Search / Select Book\n";
    cout << "4. Update Reading Progress\n";
    cout << "5. Search Dictionary Word\n";
    cout << "6. Add New Dictionary Word\n";
    cout << "7. View Book Vocabulary\n";
    cout << "8. Exit\n";

    cout << "\nEnter your choice: ";
    cin >> choice;

    switch (choice)
    {
        case 1:
            cout << "Add New Book\n";
            break;

        case 2:
            cout << "Display All Books\n";
            break;

        case 3:
            cout << "Search / Select Book\n";
            break;

        case 4:
            cout << "Update Reading Progress\n";
            break;

       
         case 5:
   {
         cout << "Search Dictionary Word\n";

         string target;

         cout << "Enter word to search: ";
         cin >> target;

         int index = searchWord(dictionary, wordCount, target);

         if (index != -1)
          {
            displayWordDetails(dictionary, index);
          }
         else
         {
          addDictionaryWord(dictionary, wordCount, target);
         }

           break;
    }


        case 6:
            cout << "Add New Dictionary Word\n";
             displayDictionary(dictionary, wordCount);
            break;

        case 7:
            cout << "View Book Vocabulary\n";
            break;

        case 8:
            cout << "Exiting BookMate...\n";
            break;

        default:
            cout << "Invalid choice!\n";
    }

} while (choice != 8);

return 0;
}