// #include<iostream>
// #include "books.h"
// #include "dictionary.h"
// #include "common.h"
// using namespace std;
// int main(){
//     Word dictionary[MAX_DICTIONARY_WORDS];
//     Book books[MAX_BOOKS];
//     int wordCount = 0;
//     int bookCount = 0;

//   // Load dictionary data from dictionary.txt into the array

// if (!loadDictionary(dictionary, wordCount))
// {
//     cout << "Dictionary file could not be opened!\n";
// }
//   // Load book data from books.txt into the array
// if (!loadBooks(books, bookCount))
// {
//     cout << "Books file could not be opened!\n";
// }

// int choice;

// do
// {
//     cout << "\n========== BOOKMATE ==========\n";

//     cout << "1. Add New Book\n";
//     cout << "2. Display All Books\n";
//     cout << "3. Search / Select Book\n";
//     cout << "4. Update Reading Progress\n";
//     cout << "5. Search Dictionary Word\n";
//     cout << "6. Add New Dictionary Word\n";
//     cout << "7. View Book Vocabulary\n";
//     cout << "8. Exit\n";

//     cout << "\nEnter your choice: ";
//     cin >> choice;

//     switch (choice)
//     {
//         case 1:
//             cout << "Add New Book\n";
//             break;

//         case 2:
//             cout << "Display All Books\n";
//             break;

//         case 3:
//             cout << "Search / Select Book\n";
//             break;

//         case 4:
//             cout << "Update Reading Progress\n";
//             break;

       
//          case 5:
//    {
//          cout << "Search Dictionary Word\n";

//          string target;

//          cout << "Enter word to search: ";
//          cin >> target;

//          int index = searchWord(dictionary, wordCount, target);

//          if (index != -1)
//           {
//             displayWordDetails(dictionary, index);
//           }
//          else
//          {
//           addDictionaryWord(dictionary, wordCount, target);
//          }

//            break;
//     }


//         case 6:
//             cout << "Add New Dictionary Word\n";
//              displayDictionary(dictionary, wordCount);
//             break;

//         case 7:
//             cout << "View Book Vocabulary\n";
//             break;

//         case 8:
//             cout << "Exiting BookMate...\n";
//             break;

//         default:
//             cout << "Invalid choice!\n";
//     }

// } while (choice != 8);

// return 0;
// }


#include <iostream>
#include "common.h"
#include "books.h"
#include "dictionary.h"

using namespace std;

int main()
{
    // Create arrays to store books and dictionary words
    Word dictionary[MAX_DICTIONARY_WORDS];
    Book books[MAX_BOOKS];

    // Keep track of the number of loaded words and books
    int wordCount = 0;
    int bookCount = 0;

    // Store the index of the currently selected book
    // -1 means that no book is selected
    int selectedBookIndex = -1;


    // Load dictionary data from the file
    if (!loadDictionary(dictionary, wordCount))
    {
        cout << "Dictionary file could not be opened!\n";
    }

    // Load book data from the file
    if (!loadBooks(books, bookCount))
    {
        cout << "Books file could not be opened!\n";
    }


    int choice;

    // Repeat the menu until the user chooses Exit
    do
    {
        cout << "\n========== BOOKMATE ==========\n";

        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search / Select Book\n";
        cout << "4. Update Reading Progress\n";
        cout << "5. Search Dictionary Word\n";
        cout << "6. Display Complete Dictionary\n";
        cout << "7. View Book Vocabulary\n";
        cout << "8. Exit\n";

        cout << "\nEnter your choice: ";

        // Validate menu input
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Enter a number.\n";
            continue;
        }


        // Perform operation according to user's choice
        switch (choice)
        {

            // CASE 1: ADD NEW BOOK
            case 1:
            {
                cout << "\n--- Add New Book ---\n";

                // Remove leftover newline before getline
                cin.ignore(10000, '\n');

                addBook(books, bookCount);

                break;
            }


            // CASE 2: DISPLAY ALL BOOKS
            case 2:
            {
                cout << "\n--- All Books ---\n";

                displayBooks(books, bookCount);

                break;
            }


            // CASE 3: SEARCH AND SELECT BOOK
            case 3:
            {
                if (bookCount == 0)
                {
                    cout << "\nNo books available. Add a book first.\n";
                    break;
                }

                string title;

                // Ask the user for the book title
                cout << "\nEnter book title: ";

                cin.ignore(10000, '\n');
                getline(cin, title);

                // Search for the book and store its array index
                selectedBookIndex = searchBook(books, bookCount, title);

                if (selectedBookIndex != -1)
                {
                    cout << "\nBook selected successfully!\n";

                    cout << "Selected Book: "
                         << books[selectedBookIndex].title << endl;
                }
                else
                {
                    cout << "\nBook not found!\n";
                }

                break;
            }


            // CASE 4: UPDATE READING PROGRESS
            case 4:
            {
                if (selectedBookIndex == -1)
                {
                    cout << "\nPlease select a book first!\n";
                }
                else
                {
                    updateProgress(
                        books,
                        selectedBookIndex,
                        bookCount
                    );
                }

                break;
            }


            // CASE 5: SEARCH DICTIONARY WORD
            case 5:
            {
                string target;

                cout << "\nEnter word to search: ";
                cin >> target;

                // Search for the word in the dictionary
                int index = searchWord(
                    dictionary,
                    wordCount,
                    target
                );

                // If word does not exist, ask user to add it
                if (index == -1)
                {
                    addDictionaryWord(
                        dictionary,
                        wordCount,
                        target
                    );

                    // Search again because the word may have been added
                    index = searchWord(
                        dictionary,
                        wordCount,
                        target
                    );
                }

                // If word exists, display its details
                if (index != -1)
                {
                    displayWordDetails(dictionary, index);

                    // Check whether a book has been selected
                    if (selectedBookIndex == -1)
                    {
                        cout << "\nSelect a book first to save this word.\n";
                    }
                    else
                    {
                        char saveChoice;

                        cout << "\nDo you want to save this word "
                             << "in the selected book? (Y/N): ";

                        cin >> saveChoice;

                        if (saveChoice == 'Y' || saveChoice == 'y')
                        {
                            // Save word and meaning in the selected book
                            if (addWordToBook(
                                books,
                                selectedBookIndex,
                                dictionary[index].word,
                                dictionary[index].meaning
                            ))
                            {
                                cout << "\nWord saved in your book!\n";
                            }
                        }
                        else
                        {
                            cout << "\nWord not saved in the book.\n";
                        }
                    }
                }

                break;
            }


            // CASE 6: DISPLAY COMPLETE DICTIONARY
            case 6:
            {
                cout << "\n--- Complete Dictionary ---\n";

                displayDictionary(dictionary, wordCount);

                break;
            }


            // CASE 7: VIEW SELECTED BOOK VOCABULARY
            case 7:
            {
                if (selectedBookIndex == -1)
                {
                    cout << "\nPlease select a book first!\n";
                }
                else
                {
                    cout << "\nVocabulary of: "
                         << books[selectedBookIndex].title << endl;

                    // Display all words saved in the selected book
                    displayBookVocabulary(
                        books[selectedBookIndex]
                    );
                }

                break;
            }


            // CASE 8: EXIT PROGRAM
            case 8:
            {
                cout << "\nExiting BookMate...\n";
                break;
            }


            // HANDLE INVALID MENU CHOICE
            default:
            {
                cout << "\nInvalid choice! Please select 1 to 8.\n";
            }

        }

    } while (choice != 8);


    return 0;
}
