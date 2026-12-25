#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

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

void inputNumbers(vector<int> &numbers)
{
    cout << "Вводи числа по одному, для окончания введи stop\n";
    string line;
    while (getline(cin, line) && line != "stop")
    {
        try
        {
            size_t pos = 0;
            int number = stoi(line, &pos);
            if (line.find_first_not_of(" \t", pos) != string::npos)
                cout << "Ошибка: это не целое число\n";
            else
                numbers.push_back(number);
        }
        catch (const exception &)
        {
            cout << "Ошибка: это не целое число\n";
        }
    }
}

void printForward(const vector<int> &numbers)
{
    if (numbers.empty())
    {
        cout << "Контейнер пустой\n";
        return;
    }
    for (auto it = numbers.begin(); it != numbers.end(); ++it)
        cout << *it << " ";
    cout << "\n";
}

void printBackward(const vector<int> &numbers)
{
    if (numbers.empty())
    {
        cout << "Контейнер пустой\n";
        return;
    }
    for (auto it = numbers.rbegin(); it != numbers.rend(); ++it)
        cout << *it << " ";
    cout << "\n";
}

void removeRange(vector<int> &numbers)
{
    int a, b;
    cout << "Введи a\n";
    if (!readNumber(a))
    {
        cout << "Ошибка ввода\n";
        return;
    }
    cout << "Введи b\n";
    if (!readNumber(b))
    {
        cout << "Ошибка ввода\n";
        return;
    }
    if (a > b)
    {
        cout << "Ошибка: a не может быть больше b\n";
        return;
    }
    int count = 0;
    for (auto it = numbers.begin(); it != numbers.end();)
    {
        if (*it >= a && *it <= b)
        {
            it = numbers.erase(it);
            count++;
        }
        else
            ++it;
    }
    cout << "Удалено элементов: " << count << "\n";
    printForward(numbers);
}

void replaceAll(vector<int> &numbers)
{
    int oldValue, newValue;
    cout << "Какое число заменить?\n";
    if (!readNumber(oldValue))
    {
        cout << "Ошибка ввода\n";
        return;
    }
    cout << "На какое?\n";
    if (!readNumber(newValue))
    {
        cout << "Ошибка ввода\n";
        return;
    }
    int count = 0;
    for (int &number : numbers)
    {
        if (number == oldValue)
        {
            number = newValue;
            count++;
        }
    }
    cout << "Заменено элементов: " << count << "\n";
    printForward(numbers);
}

void findValue(const vector<int> &numbers)
{
    int value;
    cout << "Какое число найти?\n";
    if (!readNumber(value))
    {
        cout << "Ошибка ввода\n";
        return;
    }
    auto it = find(numbers.begin(), numbers.end(), value);
    if (it == numbers.end())
        cout << "Значение не найдено\n";
    else
        cout << "Найдено, первое вхождение на позиции " << it - numbers.begin() + 1 << "\n";
}

int main()
{
    vector<int> numbers;
    inputNumbers(numbers);
    string choice;

    while (true)
    {
        cout << "\n1 - прямой вывод\n2 - обратный вывод\n3 - удалить по диапазону [a,b]\n";
        cout << "4 - заменить все совпадения\n5 - найти значение\n0 - выход\n";

        if (!getline(cin, choice) || choice == "0")
            break;

        if (choice == "1") printForward(numbers);
        else if (choice == "2") printBackward(numbers);
        else if (choice == "3") removeRange(numbers);
        else if (choice == "4") replaceAll(numbers);
        else if (choice == "5") findValue(numbers);
        else cout << "Нет такой команды\n";
    }
    return 0;
}