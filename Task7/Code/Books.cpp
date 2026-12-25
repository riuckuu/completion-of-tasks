#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Book
{
private:
    string title_;
    int year_;

public:
    Book(const string &title, int year) : title_(title), year_(year)
    {
    }

    string getTitle() const
    {
        return title_;
    }

    int getYear() const
    {
        return year_;
    }
};

bool readNumber(int &number)
{
    string line;
    if (!getline(cin, line))
        return false;
    try
    {
        size_t pos = 0;
        number = stoi(line, &pos);
        return line.find_first_not_of(" \t", pos) == string::npos;
    }
    catch (const exception &)
    {
        return false;
    }
}

void printBook(const Book &book, size_t number)
{
    cout << number << ". " << book.getTitle() << ", год: " << book.getYear() << "\n";
}

void addBook(vector<Book> &catalog)
{
    string title;
    cout << "Введи название книги\n";
    getline(cin, title);
    if (title.find_first_not_of(" \t") == string::npos)
    {
        cout << "Ошибка: название не может быть пустым, книга не добавлена\n";
        return;
    }

    int year;
    cout << "Введи год издания\n";
    if (!readNumber(year) || year <= 0)
    {
        cout << "Ошибка: год должен быть числом больше 0, книга не добавлена\n";
        return;
    }

    catalog.push_back(Book(title, year));
    cout << "Книга добавлена\n";
}

void listBooks(const vector<Book> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    for (size_t i = 0; i < catalog.size(); i++)
        printBook(catalog[i], i + 1);
}

void sortBooks(vector<Book> &catalog, bool ascending)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    sort(catalog.begin(), catalog.end(), [ascending](const Book &a, const Book &b)
    {
        if (ascending)
            return a.getYear() < b.getYear();
        return a.getYear() > b.getYear();
    });
    listBooks(catalog);
}

void searchBooks(const vector<Book> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    string part;
    cout << "Введи часть названия\n";
    getline(cin, part);
    if (part.empty())
    {
        cout << "Ошибка: запрос не может быть пустым\n";
        return;
    }
    size_t found = 0;
    for (const Book &book : catalog)
    {
        if (book.getTitle().find(part) != string::npos)
            printBook(book, ++found);
    }
    if (found == 0)
        cout << "Ничего не найдено\n";
}

void countBooksAfter(const vector<Book> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    int year;
    cout << "Введи год\n";
    if (!readNumber(year) || year <= 0)
    {
        cout << "Ошибка: год должен быть числом больше 0\n";
        return;
    }
    auto count = count_if(catalog.begin(), catalog.end(), [year](const Book &book)
    {
        return book.getYear() > year;
    });
    cout << "Книг после " << year << " года: " << count << "\n";
}

int main()
{
    vector<Book> catalog;
    string choice;

    while (true)
    {
        cout << "\n1 - добавить книгу\n";
        cout << "2 - показать все книги\n";
        cout << "3 - сортировать по году (возрастание)\n";
        cout << "4 - сортировать по году (убывание)\n";
        cout << "5 - найти книгу по части названия\n";
        cout << "6 - подсчитать книги после заданного года\n";
        cout << "0 - выход\n";

        if (!getline(cin, choice) || choice == "0")
            break;

        if (choice == "1") addBook(catalog);
        else if (choice == "2") listBooks(catalog);
        else if (choice == "3") sortBooks(catalog, true);
        else if (choice == "4") sortBooks(catalog, false);
        else if (choice == "5") searchBooks(catalog);
        else if (choice == "6") countBooksAfter(catalog);
        else cout << "Нет такой команды\n";
    }
    return 0;
}