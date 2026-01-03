#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <windows.h>
#include <sstream>
#include <limits>
#include <cstdlib>
#include <cctype>
#include <algorithm>
using namespace std;

//The Book structure stores the book title, category, ISBN, Publisher, Author, Edition, Price, Rating, and what number would the next rating be (1st, 12th etc.)
struct Book {
    string title;
    string category;
    string isbn;
    string publisher;
    string author;
    string edition;
    string price;
    string rating;
    string numOfRatings;
};

//The UserDetails structure stores the username, password, and which book store the previous 2 data types are tied to
struct UserDetails {
    string username;
    string password;
    string bookStore;
};

void welcome();
char centreMenu(Book bookList1[], Book bookList2[], Book bookList3[]);
void randomBookMenu(Book randomBookList1[], Book randomBookList2[], Book randomBookList3[]);
void bookStoreList(Book bookStoreList1[], Book bookStoreList2[], Book bookStoreList3[], char);
char chooseBookStore();
char searchTitleAll(Book bookStoreTitleList1[], Book bookStoreTitleList2[], Book bookStoreTitleList3[]);
char searchRatingAll(Book bookStoreRatingList1[], Book bookStoreRatingList2[], Book bookStoreRatingList3[]);
char comparePrices(Book priceList1[], Book priceList2[], Book priceList3[]);
char bookSuggestion(Book inventory1[], Book inventory2[], Book inventory3[]);
void welcomeBookStore(char);
char bookStoreMenu(char);
char searchTitle(Book bookStoreTitleList[]);
char searchRating(Book bookStoreRatingList[]);
char browseAllBooks(Book bookStoreFullList[]);
char giveBookRatings(Book bookStoreRatingList[], char);
char purchaseBooks(Book bookPurchaseList[], char);
char registerUser(char);
char logIn(char);
char randomBookCheckout(string, string);

//main() houses the initialisation for 3 iterations of bookStoreList(), and the selection control for the Centre Menu
int main()
{
    const int MAX = 50;
    Book books1[MAX], books2[MAX], books3[MAX];
	char centreMenuOption = NULL, bookStoreOption = NULL, bookStoreMenuOption = NULL, searchTitleAllOption,
        searchRatingAllOption, comparePricesOption, bookSuggestionOption, loadAllBooks = NULL;
    welcome();
	do {
        bookSuggestionOption = NULL;
        searchTitleAllOption = NULL;
        searchRatingAllOption = NULL;
        comparePricesOption = NULL;
        loadAllBooks = '1';
        bookStoreList(books1, books2, books3, loadAllBooks);
        loadAllBooks = '2';
        bookStoreList(books1, books2, books3, loadAllBooks);
        loadAllBooks = '3';
        bookStoreList(books1, books2, books3, loadAllBooks);
		centreMenuOption = centreMenu(books1, books2, books3);

		switch (centreMenuOption) {
		case '1':
			bookStoreOption = chooseBookStore();
			switch (bookStoreOption) {
			case '1':
                welcomeBookStore(bookStoreOption);
				bookStoreMenuOption = bookStoreMenu(bookStoreOption);
				break;
			case '2':
                welcomeBookStore(bookStoreOption);
                bookStoreMenuOption = bookStoreMenu(bookStoreOption);
				break;
			case '3':
                welcomeBookStore(bookStoreOption);
                bookStoreMenuOption = bookStoreMenu(bookStoreOption);
			}
			break;
		case '2':
            searchTitleAllOption = searchTitleAll(books1, books2, books3);
			break;
		case '3':
            searchRatingAllOption = searchRatingAll(books1, books2, books3);
			break;
        case '4':
            comparePricesOption = comparePrices(books1, books2, books3);
            break;
		case '5':
			bookSuggestionOption = bookSuggestion(books1, books2, books3);
			break;
		case '6':
			system("cls");
            cout << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
                << "**" << setw(56) << "" << "**" << "\n"
                << "**" << setw(9) << "" << "Thank You for Checking Out LLLibraries!" << setw(8) << "" << "**" << "\n"
                << "**" << setw(19) << "" << "Please come again!!" << setw(18) << "" << "**" << "\n"
                << "**" << setw(56) << "" << "**" << "\n"
                << setfill('*') << setw(60) << "" << setfill(' ') << "\n";
			Sleep(3000);
			exit(0);
		}
	} while (bookStoreOption == '4' || bookStoreMenuOption == '6' || searchTitleAllOption == '1' || searchRatingAllOption == '1'
        || comparePricesOption == '1' || bookSuggestionOption == '2');

	return 0;
}

//Welcome message for Centre
void welcome()
{
	system("cls");

    cout << left
        << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
        << "**" << setw(56) << "" << "**" << "\n"
        << "**" << setw(23) << "" << "Welcome to" << setw(23) << "" << "**" << "\n"
        << "**" << setw(22) << "" << "LLLibraries!" << setw(22) << "" << "**" << "\n"
        << "**" << setw(56) << "" << "**" << "\n"
        << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
        << "Enter anything to continue..." << right;

	cin.get();
	cin.clear();
	cin.ignore(999, '\n');
}

//Prints out the Centre Menu and performs input validation, as well as housing randomBookMenu()
char centreMenu(Book bookList1[], Book bookList2[], Book bookList3[])
{
	system("cls");
    randomBookMenu(bookList1, bookList2, bookList3);
	char centreMenuChoice;
    cout << left
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << "**" << setw(33) << "" << "CENTRE MENU" << setw(32) << "" << "**" << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
        << "Enter the option to:\n"
		<< "[1] Choose a bookstore to browse\n"
		<< "[2] Search for books from all book stores by any details except ratings\n" 
        << "    (E.g: Title, Category, Publisher, Author, Edition, Price)\n"
		<< "[3] Search for books from all book stores by ratings\n"
        << "[4] Compare a book title across all book stores\n"
		<< "[5] Make a book suggestion\n"
		<< "[6] Quit the Centre\n\n"
		<< "Enter your selection: ";
	cin >> centreMenuChoice;
	cin.clear();
	cin.ignore(999, '\n');
	while (centreMenuChoice != '1' && centreMenuChoice != '2' && centreMenuChoice != '3' && centreMenuChoice != '4'
        && centreMenuChoice != '5' && centreMenuChoice != '6')
	{
		cout << "Enter only 1, 2, 3, 4, 5, or 6: ";
		cin >> centreMenuChoice;
		cin.clear();
		cin.ignore(999, '\n');
	}

	return centreMenuChoice;
}

//Generate a random book recommendation
void randomBookMenu(Book randomBookList1[], Book randomBookList2[], Book randomBookList3[])
{
    srand(time(NULL));
    int randomBookStore = rand() % 3;
    int randomBook = rand() % 30;
    cout << left
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
        << "**" << setw(28) << "" << "A Quality Book A Day!!" << setw(26) << "" << "**" << "\n"
        << "**" << setw(23) << "" << "For You To Immerse Right Away!!" << setw(22) << "" << "**" << "\n"
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right;

    switch (randomBookStore)
    {
    case 0:
        cout << "Check out " << randomBookList1[randomBook].title
            << "\nby " << randomBookList1[randomBook].author
            << "\n\nAVAILABLE NOW IN LOGO'S BOOKSTORE!\n\n\n";
        break;
    case 1:
        cout << "Check out " << randomBookList2[randomBook].title
            << "\nby " << randomBookList2[randomBook].author
            << "\n\nAVAILABLE NOW IN LAROUSSE'S BOOKSTORE!\n\n\n";
        break;
    case 2:
        cout << "Check out " << randomBookList3[randomBook].title
            << "\nby " << randomBookList3[randomBook].author
            << "\n\nAVAILABLE NOW IN LUMINOUS' BOOKSTORE!\n\n\n";
    }
}

//print menu for individual book store selection, and perform input validation
char chooseBookStore()
{
	system("cls");
	char bookStoreChoice;
    cout << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << "**" << setw(33) << "" << "CENTRE MENU" << setw(32) << "" << "**" << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
        << "Enter the option to:\n"
        << "[1] Enter Logo's Book Store\n"
		<< "[2] Enter Larousse's Book Store\n"
		<< "[3] Enter Luminous' Book Store\n"
		<< "[4] Go back\n\n"
		<< "Enter your selection: ";
	cin >> bookStoreChoice;
	cin.clear();
	cin.ignore(999, '\n');
	while (bookStoreChoice != '1' && bookStoreChoice != '2' && bookStoreChoice != '3' && bookStoreChoice != '4')
	{
		cout << "Enter only 1, 2, 3, or 4: ";
		cin >> bookStoreChoice;
		cin.clear();
		cin.ignore(999, '\n');
	}
	return bookStoreChoice;
}

//prints welcome message for individual book store, based on which book store is chosen
void welcomeBookStore(char whichBookStore)
{
    system("cls");
    switch (whichBookStore) {
    case '1':
        cout << left
            << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
            << "**" << setw(56) << "" << "**" << "\n"
            << "**" << setw(23) << "" << "Welcome to" << setw(23) << "" << "**" << "\n"
            << "**" << setw(19) << "" << "Logo's Book Store" << setw(20) << "" << "**" << "\n"
            << "**" << setw(56) << "" << "**" << "\n"
            << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
            << "Enter anything to continue..." << right;
        break;
    case '2':
        cout << left
            << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
            << "**" << setw(56) << "" << "**" << "\n"
            << "**" << setw(23) << "" << "Welcome to" << setw(23) << "" << "**" << "\n"
            << "**" << setw(18) << "" << "Larousse's Book Store" << setw(17) << "" << "**" << "\n"
            << "**" << setw(56) << "" << "**" << "\n"
            << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
            << "Enter anything to continue..." << right;
        break;
    case '3':
        cout << left
            << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
            << "**" << setw(56) << "" << "**" << "\n"
            << "**" << setw(23) << "" << "Welcome to" << setw(23) << "" << "**" << "\n"
            << "**" << setw(18) << "" << "Luminous' Book Store" << setw(18) << "" << "**" << "\n"
            << "**" << setw(56) << "" << "**" << "\n"
            << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
            << "Enter anything to continue..." << right;
    }
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
}

//prints menu for individual book stores, houses selection control of the menu and performs input validation
char bookStoreMenu(char whichBookStore)
{
    system("cls");
    const int MAX = 50;
    Book books1[MAX], books2[MAX], books3[MAX];
    char bookStoreMenuChoice, searchTitleOption, searchRatingOption, browseAllBooksOption, giveBookRatingsOption, purchaseBooksOption;
    do {
        searchTitleOption = NULL;
        searchRatingOption = NULL;
        browseAllBooksOption = NULL;
        giveBookRatingsOption = NULL;
        purchaseBooksOption = NULL;
        cout << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
            << "**" << setw(76) << "" << "**" << "\n"
            << "**" << setw(31) << "" << "BOOK STORE MENU" << setw(30) << "" << "**" << "\n"
            << "**" << setw(76) << "" << "**" << "\n"
            << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
            << "Enter the option to:\n"
            << "[1] Search for books from all book stores by any details except ratings\n"
            << "    (E.g: Title, Category, Publisher, Author, Edition, Price)\n"
            << "[2] Search for books from all book stores by ratings\n"
            << "[3] Browse through all available books\n"
            << "[4] Give book ratings\n"
            << "[5] Purchase book(s)\n"
            << "[6] Go back\n\n"
            << "Enter your selection: ";
        cin >> bookStoreMenuChoice;
        cin.clear();
        cin.ignore(999, '\n');
        while (bookStoreMenuChoice != '1' && bookStoreMenuChoice != '2' && bookStoreMenuChoice != '3' && bookStoreMenuChoice != '4'
            && bookStoreMenuChoice != '5' && bookStoreMenuChoice != '6')
        {
            cout << "Enter only 1, 2, 3, 4, 5, or 6: ";
            cin >> bookStoreMenuChoice;
            cin.clear();
            cin.ignore(999, '\n');
        }
        switch (bookStoreMenuChoice) {
        case '1':
            bookStoreList(books1, books2, books3, whichBookStore);
            switch (whichBookStore) {
            case '1':
                searchTitleOption = searchTitle(books1);
                break;
            case '2':
                searchTitleOption = searchTitle(books2);
                break;
            case '3':
                searchTitleOption = searchTitle(books3);
            }
            break;
        case '2':
            bookStoreList(books1, books2, books3, whichBookStore);
            switch (whichBookStore) {
            case '1':
                searchRatingOption = searchRating(books1);
                break;
            case '2':
                searchRatingOption = searchRating(books2);
                break;
            case '3':
                searchRatingOption = searchRating(books3);
            }
            break;
        case '3':
            bookStoreList(books1, books2, books3, whichBookStore);
            switch (whichBookStore) {
            case '1':
                browseAllBooksOption = browseAllBooks(books1);
                break;
            case '2':
                browseAllBooksOption = browseAllBooks(books2);
                break;
            case '3':
                browseAllBooksOption = browseAllBooks(books3);
            }
            break;
        case '4':
            bookStoreList(books1, books2, books3, whichBookStore);
            switch (whichBookStore) {
            case '1':
                giveBookRatingsOption = giveBookRatings(books1, whichBookStore);
                break;
            case '2':
                giveBookRatingsOption = giveBookRatings(books2, whichBookStore);
                break;
            case '3':
                giveBookRatingsOption = giveBookRatings(books3, whichBookStore);
            }
            break;
        case '5':
            bookStoreList(books1, books2, books3, whichBookStore);
            switch (whichBookStore) {
            case '1':
                purchaseBooksOption = purchaseBooks(books1, whichBookStore);
                break;
            case '2':
                purchaseBooksOption = purchaseBooks(books2, whichBookStore);
                break;
            case '3':
                purchaseBooksOption = purchaseBooks(books3, whichBookStore);
            }
            break;
        }
    } while (searchTitleOption == '1' || searchRatingOption == '1' || browseAllBooksOption == '0' || giveBookRatingsOption == '1'
        || purchaseBooksOption == '2');

	return bookStoreMenuChoice;
}

//read book list text files into struct
void bookStoreList(Book bookStoreList1[], Book bookStoreList2[], Book bookStoreList3[], char whichBookStore)
{
    string line;
    int i = 0;
    if (whichBookStore == '1')
    {
        ifstream book_details("bookstore1.txt");
        while (getline(book_details, line))
        {
            stringstream ss(line);
            getline(ss, bookStoreList1[i].title, '$');
            getline(ss, bookStoreList1[i].category, '$');
            getline(ss, bookStoreList1[i].isbn, '$');
            getline(ss, bookStoreList1[i].publisher, '$');
            getline(ss, bookStoreList1[i].author, '$');
            getline(ss, bookStoreList1[i].edition, '$');
            getline(ss, bookStoreList1[i].price, '$');
            getline(ss, bookStoreList1[i].rating, '$');
            ss >> bookStoreList1[i].numOfRatings;
            i++;
        }
        book_details.close();
    }
    else if (whichBookStore == '2')
    {
        ifstream book_details("bookstore2.txt");
        while (getline(book_details, line))
        {
            stringstream ss(line);
            getline(ss, bookStoreList2[i].title, '$');
            getline(ss, bookStoreList2[i].category, '$');
            getline(ss, bookStoreList2[i].isbn, '$');
            getline(ss, bookStoreList2[i].publisher, '$');
            getline(ss, bookStoreList2[i].author, '$');
            getline(ss, bookStoreList2[i].edition, '$');
            getline(ss, bookStoreList2[i].price, '$');
            getline(ss, bookStoreList2[i].rating, '$');
            ss >> bookStoreList2[i].numOfRatings;
            i++;
        }
        book_details.close();
    }
    else
    {
        ifstream book_details("bookstore3.txt");
        while (getline(book_details, line))
        {
            stringstream ss(line);
            getline(ss, bookStoreList3[i].title, '$');
            getline(ss, bookStoreList3[i].category, '$');
            getline(ss, bookStoreList3[i].isbn, '$');
            getline(ss, bookStoreList3[i].publisher, '$');
            getline(ss, bookStoreList3[i].author, '$');
            getline(ss, bookStoreList3[i].edition, '$');
            getline(ss, bookStoreList3[i].price, '$');
            getline(ss, bookStoreList3[i].rating, '$');
            ss >> bookStoreList3[i].numOfRatings;
            i++;
        }
        book_details.close();
    } 
}

//search by title/category/publisher/author/edition/price for an individual book store
char searchTitle(Book bookStoreTitleList[])
{
    string keyword;
    bool found = false;
    cout << "\nEnter search keyword for title/category/publisher/author/edition/price: ";
    getline(cin, keyword);
    cin.clear();
    cin.ignore(0, '\n');
    system("cls");

    for (int i = 0; i < 30; i++)
    {
        if (bookStoreTitleList[i].title.find(keyword) != string::npos || bookStoreTitleList[i].category.find(keyword) != string::npos
            || bookStoreTitleList[i].publisher.find(keyword) != string::npos || bookStoreTitleList[i].author.find(keyword) != string::npos
            || bookStoreTitleList[i].edition.find(keyword) != string::npos || bookStoreTitleList[i].price.find(keyword) != string::npos)
        {
            cout << "Title: " << bookStoreTitleList[i].title << endl
                << "Category: " << bookStoreTitleList[i].category << endl
                << "ISBN: " << bookStoreTitleList[i].isbn << endl
                << "Publisher: " << bookStoreTitleList[i].publisher << endl
                << "Author: " << bookStoreTitleList[i].author << endl
                << "Edition: " << bookStoreTitleList[i].edition << endl
                << "Price: RM " << bookStoreTitleList[i].price << endl
                << "Rating: " << bookStoreTitleList[i].rating << endl << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No books found matching the search keyword." << endl;
    }

    cout << "\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
    system("cls");

    return '1';
}

//search by title/category/publisher/author/edition/price across all 3 book stores
char searchTitleAll(Book bookStoreTitleList1[], Book bookStoreTitleList2[], Book bookStoreTitleList3[])
{
    string searchTerm;
    bool found1 = false, found2 = false, found3 = false;

    //request search term
    cout << "Enter search keyword for title/category/publisher/author/edition/price: ";
    getline(cin, searchTerm);

    //search and display results in book store A
    system("cls");
    cout << "Search results for Book Store A:\n" << endl;
    for (int i = 0; i < 30; i++)
    {
        if (bookStoreTitleList1[i].title.find(searchTerm) != string::npos || bookStoreTitleList1[i].category.find(searchTerm) != string::npos
            || bookStoreTitleList1[i].publisher.find(searchTerm) != string::npos || bookStoreTitleList1[i].author.find(searchTerm) != string::npos
            || bookStoreTitleList1[i].edition.find(searchTerm) != string::npos || bookStoreTitleList1[i].price.find(searchTerm) != string::npos)
        {
            cout << "Title: " << bookStoreTitleList1[i].title << endl
                << "Category: " << bookStoreTitleList1[i].category << endl
                << "ISBN: " << bookStoreTitleList1[i].isbn << endl
                << "Publisher: " << bookStoreTitleList1[i].publisher << endl
                << "Author: " << bookStoreTitleList1[i].author << endl
                << "Edition: " << bookStoreTitleList1[i].edition << endl
                << "Price: RM " << bookStoreTitleList1[i].price << endl
                << "Rating: " << bookStoreTitleList1[i].rating << endl << endl;
            found1 = true;
        }
    }

    if (!found1)
    {
        cout << "No books found matching the search keyword in Book Store A." << endl;
    }
    cout << "Enter anything to view search results for Book Store B...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');

    //search and display results in book store B
    system("cls");
    cout << "Search results for Book Store B:\n" << endl;
    for (int i = 0; i < 30; i++)
    {
        if (bookStoreTitleList2[i].title.find(searchTerm) != string::npos || bookStoreTitleList2[i].category.find(searchTerm) != string::npos
            || bookStoreTitleList2[i].publisher.find(searchTerm) != string::npos || bookStoreTitleList2[i].author.find(searchTerm) != string::npos
            || bookStoreTitleList2[i].edition.find(searchTerm) != string::npos || bookStoreTitleList2[i].price.find(searchTerm) != string::npos)
        {
            cout << "Title: " << bookStoreTitleList2[i].title << endl
                << "Category: " << bookStoreTitleList2[i].category << endl
                << "ISBN: " << bookStoreTitleList2[i].isbn << endl
                << "Publisher: " << bookStoreTitleList2[i].publisher << endl
                << "Author: " << bookStoreTitleList2[i].author << endl
                << "Edition: " << bookStoreTitleList2[i].edition << endl
                << "Price: RM " << bookStoreTitleList2[i].price << endl
                << "Rating: " << bookStoreTitleList2[i].rating << endl << endl;
            found2 = true;
        }
    }

    if (!found2)
    {
        cout << "No books found matching the search keyword in Book Store B." << endl;
    }
    cout << "Enter anything to view search results for Book Store C...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');

    //search and display results in Book Store C
    system("cls");
    cout << "Search results for Book Store C:\n" << endl;
    for (int i = 0; i < 30; i++)
    {
        if (bookStoreTitleList3[i].title.find(searchTerm) != string::npos || bookStoreTitleList3[i].category.find(searchTerm) != string::npos
            || bookStoreTitleList3[i].publisher.find(searchTerm) != string::npos || bookStoreTitleList3[i].author.find(searchTerm) != string::npos
            || bookStoreTitleList3[i].edition.find(searchTerm) != string::npos || bookStoreTitleList3[i].price.find(searchTerm) != string::npos)
        {
            cout << "Title: " << bookStoreTitleList3[i].title << endl
                << "Category: " << bookStoreTitleList3[i].category << endl
                << "ISBN: " << bookStoreTitleList3[i].isbn << endl
                << "Publisher: " << bookStoreTitleList3[i].publisher << endl
                << "Author: " << bookStoreTitleList3[i].author << endl
                << "Edition: " << bookStoreTitleList3[i].edition << endl
                << "Price: RM " << bookStoreTitleList3[i].price << endl
                << "Rating: " << bookStoreTitleList3[i].rating << endl << endl;
            found3 = true;
        }
    }

    if (!found3)
    {
        cout << "No books found matching the search keyword in Book Store C." << endl;
    }
    cout << "\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');

    return '1';
}

//search by rating for an individual book store
char searchRating(Book bookStoreRatingList[])
{
    char inputQueryRating = NULL;
    bool found = false;

    do {
        cout << "\nEnter a rating (0 - 5): ";
        cin >> inputQueryRating;
        cin.clear();
        cin.ignore(999, '\n');
        if (inputQueryRating != '0' && inputQueryRating != '1' && inputQueryRating != '2' && inputQueryRating != '3'
            && inputQueryRating != '4' && inputQueryRating != '5')
            cout << "\nEnter only values between 1 and 5!\n";
    } while (inputQueryRating != '0' && inputQueryRating != '1' && inputQueryRating != '2' && inputQueryRating != '3'
        && inputQueryRating != '4' && inputQueryRating != '5');

    string queryRating(1, inputQueryRating);
    queryRating.append(".");
    system("cls");

    for (int i = 0; i < 30; i++)
    {
        if (bookStoreRatingList[i].rating.find(queryRating) != string::npos)
        {
            cout << "Title: " << bookStoreRatingList[i].title << endl
                << "Category: " << bookStoreRatingList[i].category << endl
                << "ISBN: " << bookStoreRatingList[i].isbn << endl
                << "Publisher: " << bookStoreRatingList[i].publisher << endl
                << "Author: " << bookStoreRatingList[i].author << endl
                << "Edition: " << bookStoreRatingList[i].edition << endl
                << "Price: RM " << bookStoreRatingList[i].price << endl
                << "Rating: " << bookStoreRatingList[i].rating << endl << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No books found that have a rating of " << queryRating << endl;
    }

    cout << "\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
    system("cls");

    return '1';
}

//search by rating across all 3 book stores. Entering 1 will net results from 1.0 - 1.9, 2 will net results from 2.0 - 2.9, and so on.
char searchRatingAll(Book bookStoreRatingList1[], Book bookStoreRatingList2[], Book bookStoreRatingList3[])
{
    char inputQueryRating = NULL;
    bool foundRating1 = false, foundRating2 = false, foundRating3 = false;

    //request rating and perform input validation
    do {
        cout << "\nEnter a rating (0 - 5): ";
        cin >> inputQueryRating;
        cin.clear();
        cin.ignore(999, '\n');
        if (inputQueryRating != '0' && inputQueryRating != '1' && inputQueryRating != '2' && inputQueryRating != '3'
            && inputQueryRating != '4' && inputQueryRating != '5')
            cout << "\nEnter only values between 1 and 5!\n";
    } while (inputQueryRating != '0' && inputQueryRating != '1' && inputQueryRating != '2' && inputQueryRating != '3'
        && inputQueryRating != '4' && inputQueryRating != '5');

    string queryRating(1, inputQueryRating);
    queryRating.append(".");

    //search and display results in Book Store A
    system("cls");
    cout << "Search results for Book Store A:\n" << endl;

    for (int i = 0; i < 30; i++)
    {
        if (bookStoreRatingList1[i].rating.find(queryRating) != string::npos)
        {
            cout << "Title: " << bookStoreRatingList1[i].title << endl
                << "Category: " << bookStoreRatingList1[i].category << endl
                << "ISBN: " << bookStoreRatingList1[i].isbn << endl
                << "Publisher: " << bookStoreRatingList1[i].publisher << endl
                << "Author: " << bookStoreRatingList1[i].author << endl
                << "Edition: " << bookStoreRatingList1[i].edition << endl
                << "Price: RM " << bookStoreRatingList1[i].price << endl
                << "Rating: " << bookStoreRatingList1[i].rating << endl << endl;
            foundRating1 = true;
        }
    }

    if (!foundRating1)
    {
        cout << "No books found in Book Store A that have a rating of " << queryRating << endl;
    }

    cout << "\nEnter anything to display search results for Book Store B...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');

    //search and display results in Book Store B
    system("cls");
    cout << "Search results for Book Store B:\n" << endl;

    for (int i = 0; i < 30; i++)
    {
        if (bookStoreRatingList2[i].rating.find(queryRating) != string::npos)
        {
            cout << "Title: " << bookStoreRatingList2[i].title << endl
                << "Category: " << bookStoreRatingList2[i].category << endl
                << "ISBN: " << bookStoreRatingList2[i].isbn << endl
                << "Publisher: " << bookStoreRatingList2[i].publisher << endl
                << "Author: " << bookStoreRatingList2[i].author << endl
                << "Edition: " << bookStoreRatingList2[i].edition << endl
                << "Price: RM " << bookStoreRatingList2[i].price << endl
                << "Rating: " << bookStoreRatingList2[i].rating << endl << endl;
            foundRating2 = true;
        }
    }

    if (!foundRating2)
    {
        cout << "No books found in Book Store B that have a rating of " << queryRating << endl;
    }

    cout << "\nEnter anything to display search results for Book Store C...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');

    //search and display results in Book Store C
    system("cls");
    cout << "Search results for Book Store C:\n" << endl;

    for (int i = 0; i < 30; i++)
    {
        if (bookStoreRatingList3[i].rating.find(queryRating) != string::npos)
        {
            cout << "Title: " << bookStoreRatingList3[i].title << endl
                << "Category: " << bookStoreRatingList3[i].category << endl
                << "ISBN: " << bookStoreRatingList3[i].isbn << endl
                << "Publisher: " << bookStoreRatingList3[i].publisher << endl
                << "Author: " << bookStoreRatingList3[i].author << endl
                << "Edition: " << bookStoreRatingList3[i].edition << endl
                << "Price: RM " << bookStoreRatingList3[i].price << endl
                << "Rating: " << bookStoreRatingList3[i].rating << endl << endl;
            foundRating3 = true;
        }
    }

    if (!foundRating3)
    {
        cout << "No books found in Book Store C that have a rating of " << queryRating << endl;
    }

    cout << "\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
    system("cls");

    return '1';
}

//request book title with input validation, then book title is searched across all 3 book stores, with results printed for comparison purposes
char comparePrices(Book priceList1[], Book priceList2[], Book priceList3[])
{
    system("cls");
    string titleQueried;
    bool result1 = false, result2 = false, result3 = false;
    int bookIndex1, bookIndex2, bookIndex3, resultCounter1 = 0, resultCounter2 = 0, resultCounter3 = 0;

    cout << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << "**" << setw(31) << "" << "BOOK COMPARISON" << setw(30) << "" << "**" << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
        << "Enter the title of the book to be compared: ";
    getline(cin, titleQueried);
    
    //search Book Store A
    for (int i = 0; i < 30; i++)
    {
        if (priceList1[i].title.find(titleQueried) != string::npos || priceList1[i].category.find(titleQueried) != string::npos
            || priceList1[i].publisher.find(titleQueried) != string::npos || priceList1[i].author.find(titleQueried) != string::npos
            || priceList1[i].edition.find(titleQueried) != string::npos || priceList1[i].price.find(titleQueried) != string::npos)
        {
            result1 = true;
            bookIndex1 = i;
            resultCounter1++;
        }
    }

    //search Book Store B
    for (int i = 0; i < 30; i++)
    {
        if (priceList2[i].title.find(titleQueried) != string::npos || priceList2[i].category.find(titleQueried) != string::npos
            || priceList2[i].publisher.find(titleQueried) != string::npos || priceList2[i].author.find(titleQueried) != string::npos
            || priceList2[i].edition.find(titleQueried) != string::npos || priceList2[i].price.find(titleQueried) != string::npos)
        {
            result2 = true;
            bookIndex2 = i;
            resultCounter2++;
        }
    }

    //search Book Store C
    for (int i = 0; i < 30; i++)
    {
        if (priceList3[i].title.find(titleQueried) != string::npos || priceList3[i].category.find(titleQueried) != string::npos
            || priceList3[i].publisher.find(titleQueried) != string::npos || priceList3[i].author.find(titleQueried) != string::npos
            || priceList3[i].edition.find(titleQueried) != string::npos || priceList3[i].price.find(titleQueried) != string::npos)
        {
            result3 = true;
            bookIndex3 = i;
            resultCounter3++;
        }
    }

    //If multiple  results are found within a book store
    if (resultCounter1 > 1 || resultCounter2 > 1 || resultCounter3 > 1)
        cout << "Entry to vague! Please enter the specific title of the book to be compared!\n";

    //Prints results for every combination of results
    else
    {
        system("cls");
        if (result1 == false && result2 == false && result3 == false)
            cout << "No books found in any book store that match search term \"" << titleQueried << "\"\n";
        else if (result1 == true && result2 == false && result3 == false)
        {
            cout << "Book Store A:" << endl
                 << "Title: " << priceList1[bookIndex1].title << endl
                 << "Category: " << priceList1[bookIndex1].category << endl
                 << "ISBN: " << priceList1[bookIndex1].isbn << endl
                 << "Publisher: " << priceList1[bookIndex1].publisher << endl
                 << "Author: " << priceList1[bookIndex1].author << endl
                 << "Edition: " << priceList1[bookIndex1].edition << endl
                 << "Price: RM " << priceList1[bookIndex1].price << endl
                 << "Rating: " << priceList1[bookIndex1].rating << endl << endl
                 << "Book only found in Book Store A! Comparison cannot be made.\n";
        }
        else if (result1 == false && result2 == true && result3 == false)
        {
            cout << "Book Store B:" << endl
                 << "Title: " << priceList2[bookIndex2].title << endl
                 << "Category: " << priceList2[bookIndex2].category << endl
                 << "ISBN: " << priceList2[bookIndex2].isbn << endl
                 << "Publisher: " << priceList2[bookIndex2].publisher << endl
                 << "Author: " << priceList2[bookIndex2].author << endl
                 << "Edition: " << priceList2[bookIndex2].edition << endl
                 << "Price: RM " << priceList2[bookIndex2].price << endl
                 << "Rating: " << priceList2[bookIndex2].rating << endl << endl
                 << "Book only found in Book Store B! Comparison cannot be made.\n";
        }
        else if (result1 == false && result2 == false && result3 == true)
        {
            cout << "Book Store C:" << endl
                 << "Title: " << priceList3[bookIndex3].title << endl
                 << "Category: " << priceList3[bookIndex3].category << endl
                 << "ISBN: " << priceList3[bookIndex3].isbn << endl
                 << "Publisher: " << priceList3[bookIndex3].publisher << endl
                 << "Author: " << priceList3[bookIndex3].author << endl
                 << "Edition: " << priceList3[bookIndex3].edition << endl
                 << "Price: RM " << priceList3[bookIndex3].price << endl
                 << "Rating: " << priceList3[bookIndex3].rating << endl << endl
                 << "Book only found in Book Store C! Comparison cannot be made.\n";
        }
        else if (result1 == true && result2 == true && result3 == false)
        {
            cout << "Book Store A:" << endl
                << "Title: " << priceList1[bookIndex1].title << endl
                << "Category: " << priceList1[bookIndex1].category << endl
                << "ISBN: " << priceList1[bookIndex1].isbn << endl
                << "Publisher: " << priceList1[bookIndex1].publisher << endl
                << "Author: " << priceList1[bookIndex1].author << endl
                << "Edition: " << priceList1[bookIndex1].edition << endl
                << "Price: RM " << priceList1[bookIndex1].price << endl
                << "Rating: " << priceList1[bookIndex1].rating << endl << endl
                << "Book Store B:" << endl
                << "Title: " << priceList2[bookIndex2].title << endl
                << "Category: " << priceList2[bookIndex2].category << endl
                << "ISBN: " << priceList2[bookIndex2].isbn << endl
                << "Publisher: " << priceList2[bookIndex2].publisher << endl
                << "Author: " << priceList2[bookIndex2].author << endl
                << "Edition: " << priceList2[bookIndex2].edition << endl
                << "Price: RM " << priceList2[bookIndex2].price << endl
                << "Rating: " << priceList2[bookIndex2].rating << endl << endl;
        }
        else if (result1 == true && result2 == false && result3 == true)
        {
            cout << "Book Store A:" << endl
                 << "Title: " << priceList1[bookIndex1].title << endl
                 << "Category: " << priceList1[bookIndex1].category << endl
                 << "ISBN: " << priceList1[bookIndex1].isbn << endl
                 << "Publisher: " << priceList1[bookIndex1].publisher << endl
                 << "Author: " << priceList1[bookIndex1].author << endl
                 << "Edition: " << priceList1[bookIndex1].edition << endl
                 << "Price: RM " << priceList1[bookIndex1].price << endl
                 << "Rating: " << priceList1[bookIndex1].rating << endl << endl
                 << "Book Store C:" << endl
                 << "Title: " << priceList3[bookIndex3].title << endl
                 << "Category: " << priceList3[bookIndex3].category << endl
                 << "ISBN: " << priceList3[bookIndex3].isbn << endl
                 << "Publisher: " << priceList3[bookIndex3].publisher << endl
                 << "Author: " << priceList3[bookIndex3].author << endl
                 << "Edition: " << priceList3[bookIndex3].edition << endl
                 << "Price: RM " << priceList3[bookIndex3].price << endl
                 << "Rating: " << priceList3[bookIndex3].rating << endl << endl;
        }
        else if (result1 == false && result2 == true && result3 == true)
        {
            cout << "Book Store B:" << endl
                 << "Title: " << priceList2[bookIndex2].title << endl
                 << "Category: " << priceList2[bookIndex2].category << endl
                 << "ISBN: " << priceList2[bookIndex2].isbn << endl
                 << "Publisher: " << priceList2[bookIndex2].publisher << endl
                 << "Author: " << priceList2[bookIndex2].author << endl
                 << "Edition: " << priceList2[bookIndex2].edition << endl
                 << "Price: RM " << priceList2[bookIndex2].price << endl
                 << "Rating: " << priceList2[bookIndex2].rating << endl << endl
                 << "Book Store C:" << endl
                 << "Title: " << priceList3[bookIndex3].title << endl
                 << "Category: " << priceList3[bookIndex3].category << endl
                 << "ISBN: " << priceList3[bookIndex3].isbn << endl
                 << "Publisher: " << priceList3[bookIndex3].publisher << endl
                 << "Author: " << priceList3[bookIndex3].author << endl
                 << "Edition: " << priceList3[bookIndex3].edition << endl
                 << "Price: RM " << priceList3[bookIndex3].price << endl
                 << "Rating: " << priceList3[bookIndex3].rating << endl << endl;
        }
        else
        {
            cout << "Book Store A:" << endl
                 << "Title: " << priceList1[bookIndex1].title << endl
                 << "Category: " << priceList1[bookIndex1].category << endl
                 << "ISBN: " << priceList1[bookIndex1].isbn << endl
                 << "Publisher: " << priceList1[bookIndex1].publisher << endl
                 << "Author: " << priceList1[bookIndex1].author << endl
                 << "Edition: " << priceList1[bookIndex1].edition << endl
                 << "Price: RM " << priceList1[bookIndex1].price << endl
                 << "Rating: " << priceList1[bookIndex1].rating << endl << endl
                 << "Book Store B:" << endl
                 << "Title: " << priceList2[bookIndex2].title << endl
                 << "Category: " << priceList2[bookIndex2].category << endl
                 << "ISBN: " << priceList2[bookIndex2].isbn << endl
                 << "Publisher: " << priceList2[bookIndex2].publisher << endl
                 << "Author: " << priceList2[bookIndex2].author << endl
                 << "Edition: " << priceList2[bookIndex2].edition << endl
                 << "Price: RM " << priceList2[bookIndex2].price << endl
                 << "Rating: " << priceList2[bookIndex2].rating << endl << endl
                 << "Book Store C:" << endl
                 << "Title: " << priceList3[bookIndex3].title << endl
                 << "Category: " << priceList3[bookIndex3].category << endl
                 << "ISBN: " << priceList3[bookIndex3].isbn << endl
                 << "Publisher: " << priceList3[bookIndex3].publisher << endl
                 << "Author: " << priceList3[bookIndex3].author << endl
                 << "Edition: " << priceList3[bookIndex3].edition << endl
                 << "Price: RM " << priceList3[bookIndex3].price << endl
                 << "Rating: " << priceList3[bookIndex3].rating << endl << endl;
        }
    }

    cout << "\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
    system("cls");

    return '1';
}

//browse through all books in any individual book store by displaying 5 books per page across 6 pages, with input validation for page number entry
char browseAllBooks(Book bookStoreFullList[])
{
    char browseAllBooksChoice = '1';
    int j;
    
    do {
        if (browseAllBooksChoice == '1')
            j = 0;
        else if (browseAllBooksChoice == '2')
            j = 5;
        else if (browseAllBooksChoice == '3')
            j = 10;
        else if (browseAllBooksChoice == '4')
            j = 15;
        else if (browseAllBooksChoice == '5')
            j = 20;
        else
            j = 25;

        system("cls");
        for (int i = j; i < (j + 5); i++)
        {
            if (i < 9)
                cout << " ";
            cout << i + 1 << ") Title: " << bookStoreFullList[i].title << endl
                << "    Category: " << bookStoreFullList[i].category << endl
                << "    ISBN: " << bookStoreFullList[i].isbn << endl
                << "    Publisher: " << bookStoreFullList[i].publisher << endl
                << "    Author: " << bookStoreFullList[i].author << endl
                << "    Edition: " << bookStoreFullList[i].edition << endl
                << "    Price: RM " << bookStoreFullList[i].price << endl
                << "    Rating: " << bookStoreFullList[i].rating << endl << endl;
        }
        cout << "Enter [1], [2], [3], [4], [5], or [6] to navigate between pages, or [0] to return to menu.\n";
        do {
            cout << "Enter your selection: ";
            cin >> browseAllBooksChoice;
            cin.clear();
            cin.ignore(999, '\n');
            if (browseAllBooksChoice != '1' && browseAllBooksChoice != '2' && browseAllBooksChoice != '3' && browseAllBooksChoice != '4'
                && browseAllBooksChoice != '5' && browseAllBooksChoice != '6' && browseAllBooksChoice != '0')
                cout << "Please enter only 1, 2, 3, 4, 5, or 6 for page navigation, and 0 to return to menu!\n";
        } while (browseAllBooksChoice != '1' && browseAllBooksChoice != '2' && browseAllBooksChoice != '3' && browseAllBooksChoice != '4'
            && browseAllBooksChoice != '5' && browseAllBooksChoice != '6' && browseAllBooksChoice != '0');
    } while (browseAllBooksChoice != '0');

    system("cls");
    return browseAllBooksChoice;
}

//book suggestions are read and written into a txt file if the suggested book is not already in any of the book stores
char bookSuggestion(Book inventory1[], Book inventory2[], Book inventory3[])
{
    string suggestedBook;
    char bookSuggestionChoice;
    int i;
	fstream suggestion;
	do {
        string bookInStock;
		system("cls");
        cout << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
            << "**" << setw(76) << "" << "**" << "\n"
            << "**" << setw(31) << "" << "BOOK SUGGESTION" << setw(30) << "" << "**" << "\n"
            << "**" << setw(76) << "" << "**" << "\n"
            << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
		    << "Enter your book suggestion: ";
		getline(cin, suggestedBook);
		cin.clear();
		cin.ignore(0, '\n');

        for (i = 0; i < 30; i++)
        {
            if (inventory1[i].title == suggestedBook)
            {
                bookInStock = "This book is already available in Book Store A!";
            }
        }
        for (i = 0; i < 30; i++)
        {
            if (inventory2[i].title == suggestedBook)
            {
                bookInStock = "This book is already available in Book Store B!";
            }
        }
        for (i = 0; i < 30; i++)
        {
            if (inventory3[i].title == suggestedBook)
            {
                bookInStock = "This book is already available in Book Store C!";
            }
        }

        if (bookInStock.empty())
        {
            suggestion.open("booksuggestions.txt", ios::app);
            suggestion << suggestedBook << endl;
            cout << "\nYour suggestion has been recorded!";
            suggestion.close();
        }
        else
            cout << bookInStock;

		cout << "\nEnter [1] to suggest another book or [2] to return to menu: ";
		cin >> bookSuggestionChoice;
		cin.clear();
		cin.ignore(999, '\n');
		while (bookSuggestionChoice != '1' && bookSuggestionChoice != '2')
		{
			cout << "Enter only 1 or 2: ";
			cin >> bookSuggestionChoice;
			cin.clear();
			cin.ignore(999, '\n');
		}
	} while (bookSuggestionChoice == '1');
	return bookSuggestionChoice;
}

//find books in an individual book store and rate them, with book confirmation and input validation for said confirmation, along with rating input validation. The new rating is updated in the book txt files.
char giveBookRatings(Book bookStoreRatingList[], char whichBookStore)
{
    string bookToRate, newRating;
    char confirmRating = NULL, ratingInput;
    int i, bookIndex, rating, howManyRatings;
    double oldRating;
    bool found = false;
    fstream ratingFile;
    stringstream readOldRating, readOldNumOfRatings;

    system("cls");
    cout << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << "**" << setw(33) << "" << "BOOK RATING" << setw(33) << "" << "**" << "\n"
        << "**" << setw(76) << "" << "**" << "\n"
        << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
        << "Enter the title of the book to be rated: ";
    getline(cin, bookToRate);
    cin.clear();
    cin.ignore(0, '\n');

    for (i = 0; i < 30; i++)
    {
        if (bookStoreRatingList[i].title == bookToRate)
        {
            cout << "\nTitle: " << bookStoreRatingList[i].title << endl
                << "Category: " << bookStoreRatingList[i].category << endl
                << "ISBN: " << bookStoreRatingList[i].isbn << endl
                << "Publisher: " << bookStoreRatingList[i].publisher << endl
                << "Author: " << bookStoreRatingList[i].author << endl
                << "Edition: " << bookStoreRatingList[i].edition << endl
                << "Price: RM " << bookStoreRatingList[i].price << endl
                << "Rating: " << bookStoreRatingList[i].rating << "\n\n";
            bookIndex = i;
            found = true;
        }
    }

    if (found)
    {
        cout << "Is this the book you want to rate?";
        do {
            cout << "\nPress Y to confirm or N to stop rating: ";
            cin >> confirmRating;
            confirmRating = toupper(confirmRating);
            cin.clear();
            cin.ignore(999, '\n');

            switch (confirmRating) {
            case 'Y':
                do {
                    cout << "Enter your rating (1 - 5): ";
                    cin >> ratingInput;
                    cin.clear();
                    cin.ignore(999, '\n');
                    if (ratingInput != '1' && ratingInput != '2' && ratingInput != '3' && ratingInput != '4' && ratingInput != '5')
                        cout << "Please enter only digits 1, 2, 3, 4, or 5!\n";
                } while (ratingInput != '1' && ratingInput != '2' && ratingInput != '3' && ratingInput != '4' && ratingInput != '5');
                rating = ratingInput - '0';
                readOldRating << bookStoreRatingList[bookIndex].rating;
                oldRating = stod(readOldRating.str());
                readOldNumOfRatings << bookStoreRatingList[bookIndex].numOfRatings;
                howManyRatings = stoi(readOldNumOfRatings.str());
                newRating = to_string(round(((oldRating * (howManyRatings - 1) + rating) / howManyRatings) * 10) / 10);
                newRating.resize(3);
                bookStoreRatingList[bookIndex].rating = newRating;
                bookStoreRatingList[bookIndex].numOfRatings = to_string(++howManyRatings);
                switch (whichBookStore) {
                case '1':
                    ratingFile.open("bookstore1.txt", ios::out);
                    break;
                case '2':
                    ratingFile.open("bookstore2.txt", ios::out);
                    break;
                case '3':
                    ratingFile.open("bookstore3.txt", ios::out);
                }
                for (i = 0; i < 30; i++)
                {
                    ratingFile << bookStoreRatingList[i].title << "$"
                               << bookStoreRatingList[i].category << "$"
                               << bookStoreRatingList[i].isbn << "$"
                               << bookStoreRatingList[i].publisher << "$"
                               << bookStoreRatingList[i].author << "$"
                               << bookStoreRatingList[i].edition << "$"
                               << bookStoreRatingList[i].price << "$"
                               << bookStoreRatingList[i].rating << "$"
                               << bookStoreRatingList[i].numOfRatings << endl;
                }
                ratingFile.close();
                break;
            case 'N':
                break;
            default:
                cout << "Please enter only Y or N!";
            }
        } while (confirmRating != 'Y' && confirmRating != 'N');
    }

    else
    {
        cout << "\nNo results found!";
    }

    cout << "\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
    system("cls");

    return '1';
}

//Purchase a book by naming its number in the book list, then confirm book, then offer log in and registration. Input validations present.
char purchaseBooks(Book bookPurchaseList[], char whichBookStore)
{
    system("cls");
    char purchaseBooksChoice;
    do {
        string bookNumberInput;
        char bookPurchaseConfirmation = NULL, bookPurchaseAccount = NULL;
        purchaseBooksChoice = NULL;
        int nonDigitBookNumber = 0, bookNumber = NULL;
        cout << setfill('*') << setw(80) << "" << setfill(' ') << "\n"
            << "**" << setw(76) << "" << "**" << "\n"
            << "**" << setw(32) << "" << "BOOK PURCHASE" << setw(31) << "" << "**" << "\n"
            << "**" << setw(76) << "" << "**" << "\n"
            << setfill('*') << setw(80) << "" << setfill(' ') << "\n" << right
            << "Enter the book number found in the full book list (1 - 30): ";
        cin >> bookNumberInput;
        cin.clear();
        cin.ignore(999, '\n');
        char* bookNumberArray = new char[bookNumberInput.length() + 1];
        bookNumberArray[bookNumberInput.length()] = '\0';
        for (int i = 0; i < bookNumberInput.length(); i++)
        {
            bookNumberArray[i] = bookNumberInput[i];
            if (isdigit(bookNumberArray[i]) == false)
                nonDigitBookNumber++;
        }

        if (nonDigitBookNumber > 0)
        {
            cout << "Please enter only digits!\n\n";
            purchaseBooksChoice = '1';
        }
        else
        {
            bookNumber = stoi(bookNumberInput) - 1;
            if (bookNumber < 0 || bookNumber > 29)
            {
                cout << "Please enter values between 1 to 30 only!\n\n";
                purchaseBooksChoice = '1';
            }
            else
            {
                cout << "\nTitle: " << bookPurchaseList[bookNumber].title << endl
                    << "Category: " << bookPurchaseList[bookNumber].category << endl
                    << "ISBN: " << bookPurchaseList[bookNumber].isbn << endl
                    << "Publisher: " << bookPurchaseList[bookNumber].publisher << endl
                    << "Author: " << bookPurchaseList[bookNumber].author << endl
                    << "Edition: " << bookPurchaseList[bookNumber].edition << endl
                    << "Price: RM " << bookPurchaseList[bookNumber].price << endl
                    << "Rating: " << bookPurchaseList[bookNumber].rating << "\n\n"
                    << "Would you like to purchase this book?" << endl
                    << "Enter Y to confirm or N to stop purchase: ";
                do {
                    cin >> bookPurchaseConfirmation;
                    cin.clear();
                    cin.ignore(999, '\n');
                    bookPurchaseConfirmation = toupper(bookPurchaseConfirmation);
                    switch (bookPurchaseConfirmation) {
                    case 'Y':
                        cout << "Do you have an account with this book store?"
                             << "\nEnter [1] to log in, [2] to register as new user, or [3] to stop purchase: ";
                        do {
                            cin >> bookPurchaseAccount;
                            cin.clear();
                            cin.ignore(999, '\n');
                            switch (bookPurchaseAccount) {
                            case '1':
                                purchaseBooksChoice = logIn(whichBookStore);
                                if (purchaseBooksChoice == '3')
                                {
                                    cout << "Purchase successful!";
                                    purchaseBooksChoice = randomBookCheckout(bookPurchaseList[bookNumber].title,
                                        bookPurchaseList[bookNumber].category);
                                }
                                break;
                            case '2':
                                purchaseBooksChoice = registerUser(whichBookStore);
                                break;
                            case '3':
                                purchaseBooksChoice = '2';
                                break;
                            default:
                                cout << "\nPlease enter only 1, 2 or 3: ";
                            }
                        } while (bookPurchaseAccount != '1' && bookPurchaseAccount != '2' && bookPurchaseAccount != '3');
                        break;
                    case 'N':
                        purchaseBooksChoice = '2';
                        break;
                    default:
                        cout << "\nPlease enter only Y or N: ";
                    }
                } while (bookPurchaseConfirmation != 'Y' && bookPurchaseConfirmation != 'N');
            } 
        }
    } while (purchaseBooksChoice == '1');

    cout << "\n\nEnter anything to return...";
    cin.get();
    cin.clear();
    cin.ignore(999, '\n');
    system("cls");

    return purchaseBooksChoice;
}

//register user by requesting a username and password, then adding it to userDetails structure and a txt file database
char registerUser(char whichBookStore)
{
    const int MAX_USERS = 20;
    UserDetails userDetails[MAX_USERS];
    fstream updateUserDetails;
    string newUsername, newPassword, line;
    int i = 0, newUsernameInvalid, newPasswordInvalid;

    ifstream userDetailsFile("userdetails.txt");
    while (getline(userDetailsFile, line))
    {
        stringstream ss(line);
        getline(ss, userDetails[i].username, '$');
        getline(ss, userDetails[i].password, '$');
        ss >> userDetails[i].bookStore;
        i++;
    }
    userDetailsFile.close();
    updateUserDetails.open("userdetails.txt", ios::app);
    system("cls");
    cout << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
        << "**" << setw(56) << "" << "**" << "\n"
        << "**" << setw(20) << "" << "USER REGISTRATION" << setw(19) << "" << "**" << "\n"
        << "**" << setw(56) << "" << "**" << "\n"
        << setfill('*') << setw(60) << "" << setfill(' ') << "\n" << right;


    //get username, validating that it only contains alphabets and numbers to prevent user from entering delimiter character '$'
    do {
        newUsernameInvalid = 0;
        cout << "Enter new username: ";
        getline(cin, newUsername);
        char* newUsernameArray = new char[newUsername.length() + 1];
        newUsernameArray[newUsername.length()] = '\0';
        for (int j = 0; j < newUsername.length(); j++)
        {
            newUsernameArray[j] = newUsername[j];
            if (isalnum(newUsername[j]) == false)
                newUsernameInvalid++;
        }

        if (newUsernameInvalid > 0)
        {
            cout << "\nPlease enter only alphabets or digits without spaces!\n";
        }
    } while (newUsernameInvalid > 0);

    userDetails[i].username = newUsername;
    newUsername.append("$");
    updateUserDetails << newUsername;

    //get password, validating that it only contains alphabets and numbers to prevent user from entering delimiter character '$'
    do {
        newPasswordInvalid = 0;
        cout << "Enter new password: ";
        getline(cin, newPassword);
        char* newPasswordArray = new char[newPassword.length() + 1];
        newPasswordArray[newPassword.length()] = '\0';
        for (int j = 0; j < newPassword.length(); j++)
        {
            newPasswordArray[j] = newPassword[j];
            if (isalnum(newPassword[j]) == false)
                newPasswordInvalid++;
        }

        if (newPasswordInvalid > 0)
        {
            cout << "\nPlease enter only alphabets or digits without spaces!";
        }
    } while (newPasswordInvalid > 0);
    userDetails[i].password = newPassword;
    newPassword.append("$");
    updateUserDetails << newPassword;

    //entering which book store the account belongs to automatically
    switch (whichBookStore) {
    case '1':
        userDetails[i].bookStore = "A";
        break;
    case '2':
        userDetails[i].bookStore = "B";
        break;
    case '3':
        userDetails[i].bookStore = "C";
    }
    updateUserDetails << userDetails[i].bookStore << endl;
    updateUserDetails.close();

    cout << "You are now registered!";

    return '2';
}

//log in user by checking whether input matches information in database
char logIn(char whichBookStore)
{
    const int MAX_USERS = 20;
    UserDetails userDetails[MAX_USERS];
    string inputUsername, inputPassword, line;
    char logInResult;
    int usernameCheck = 0, passwordCheck = 0, bookStoreCheck = 0, i = 0;

    ifstream userDetailsFile("userdetails.txt");
    while (getline(userDetailsFile, line))
    {
        stringstream ss(line);
        getline(ss, userDetails[i].username, '$');
        getline(ss, userDetails[i].password, '$');
        ss >> userDetails[i].bookStore;
        i++;
    }
    userDetailsFile.close();

    system("cls");
    cout << setfill('*') << setw(60) << "" << setfill(' ') << "\n"
        << "**" << setw(56) << "" << "**" << "\n"
        << "**" << setw(24) << "" << "USER LOGIN" << setw(22) << "" << "**" << "\n"
        << "**" << setw(56) << "" << "**" << "\n"
        << setfill('*') << setw(60) << "" << setfill(' ') << "\n" << right;

    cout << "Enter username: ";
    getline(cin, inputUsername);
    cout << "Enter password: ";
    getline(cin, inputPassword);

    for (int j = 0; j < 20; j++)
    {
        usernameCheck += (userDetails[j].username == inputUsername);
        passwordCheck += (userDetails[j].password == inputPassword);
        switch (whichBookStore) {
        case '1':
            bookStoreCheck += (userDetails[j].bookStore == "A");
            break;
        case '2':
            bookStoreCheck += (userDetails[j].bookStore == "B");
            break;
        case '3':
            bookStoreCheck += (userDetails[j].bookStore == "C");
        }
    }
    if (usernameCheck != 0 && passwordCheck != 0 && bookStoreCheck != 0)
    {
        cout << "Log in successful!"
            << "\nPurchasing book...";
        logInResult = '3';
        Sleep(2500);
    }
    else if (usernameCheck != 0 && passwordCheck == 0 && bookStoreCheck != 0)
    {
        cout << "Password incorrect!";
        logInResult = '2';
    }
    else if ((usernameCheck != 0 && passwordCheck == 0 && bookStoreCheck == 0) ||
        (usernameCheck != 0 && passwordCheck != 0 && bookStoreCheck == 0))
    {
        cout << "You are not registered in this book store!";
        logInResult = '2';
    }
    else
    {
        cout << "You are not registered in any of our book store!";
        logInResult = '2';
    }

    return logInResult;
}

//randomise which bookstore to choose the recommendation from based on the category of the purchased book, then prints recommendation if a book is chosen
char randomBookCheckout(string purchasedTitle, string purchasedCategory)
{
    const int MAX = 50;
    Book books1[MAX], books2[MAX], books3[MAX];
    string recommendedTitle, recommendedAuthor;
    char loadAllBooks;
    loadAllBooks = '1';
    bookStoreList(books1, books2, books3, loadAllBooks);
    loadAllBooks = '2';
    bookStoreList(books1, books2, books3, loadAllBooks);
    loadAllBooks = '3';
    bookStoreList(books1, books2, books3, loadAllBooks);
    int i;

    srand(time(NULL));
    int randomBookStore = rand() % 3;
    switch (randomBookStore)
    {
    case 0:
        for (i = 0; i < 30; i++)
        {
            if (books1[i].category.find(purchasedCategory) != string::npos)
            {
                if (books1[i].title != purchasedTitle)
                {
                    recommendedTitle = books1[i].title;
                    recommendedAuthor = books1[i].author;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < 30; i++)
        {
            if (books2[i].category.find(purchasedCategory) != string::npos)
            {
                if (books2[i].title != purchasedTitle)
                {
                    recommendedTitle = books2[i].title;
                    recommendedAuthor = books2[i].author;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 30; i++)
        {
            if (books3[i].category.find(purchasedCategory) != string::npos)
            {
                if (books3[i].title != purchasedTitle)
                {
                    recommendedTitle = books3[i].title;
                    recommendedAuthor = books3[i].author;
                }
            }
        }
    }
    
    if(!(recommendedTitle.empty()))
        cout << "\n\nYou might also be interested in:\n"
            << recommendedTitle
            << "\nby " << recommendedAuthor;
    
    return '2';
}