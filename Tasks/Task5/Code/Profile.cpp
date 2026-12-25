#include <iostream>
#include <string>

using namespace std;

int ageInFiveYears(int age)
{
    return age + 5;
}

void printProfile(const string &name, const string &city, int age)
{
    cout << "\nТвоя анкета:" << endl;
    cout << "Имя: " << name << endl;
    cout << "Город: " << city << endl;
    cout << "Возраст: " << age << endl;
    cout << "Возраст через 5 лет: " << ageInFiveYears(age) << endl;
}

int main()
{
    string name, city;
    int age;

    cout << "Введи своё имя\n";
    getline(cin, name);
    if (name.find_first_not_of(" \t") == string::npos)
    {
        cout << "Имя не может быть пустым\n";
        return 1;
    }

    cout << "Введи свой город\n";
    getline(cin, city);
    if (city.find_first_not_of(" \t") == string::npos)
    {
        cout << "Город не может быть пустым\n";
        return 1;
    }

    cout << "Введи свой возраст от 1 до 120\n";
    if (!(cin >> age))
    {
        cout << "Возраст должен быть числом\n";
        return 1;
    }
    while (cin.peek() == '\t' || cin.peek() == ' ')
        cin.get();
    if (cin.peek() != EOF && cin.peek() != '\n')
    {
        cout << "Возраст должен быть целым числом\n";
        return 1;
    }
    if (age < 1 || age > 120)
    {
        cout << "Возраст должен быть от 1 до 120\n";
        return 1;
    }

    printProfile(name, city, age);
    return 0;
}