#include "Game.h"
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

void info(const Game &game)
{
    cout << "Название: " << game.getName() << "\n";
    cout << "Игроков: " << game.getPlayers() << "\n";
    cout << "Рейтинг: " << game.getRating() << "\n";
}

void listGames(const vector<Game> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    for (size_t i = 0; i < catalog.size(); i++)
    {
        cout << i + 1 << ". ";
        info(catalog[i]); 
    }
}

void sortGames(vector<Game> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    sort(catalog.begin(), catalog.end(), [](const Game &top, const Game &bottom)
    {
        return top.getRating() > bottom.getRating();
    });
    cout << "Каталог отсортирован по убыванию рейтинга\n";
}

void countGamesWithRating(const vector<Game> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    cout << "Введи минимальный рейтинг\n";
    double minRating;
    cin >> minRating;
    cin.ignore(10000, '\n');
    int count = count_if(catalog.begin(), catalog.end(), [minRating](const Game &game)
    {
        return game.getRating() >= minRating; 
    });
    cout << "Игр с рейтингом выше: " << minRating << ": " << count << "\n";
}

void searchGame(const vector<Game> &catalog)
{
    if (catalog.empty())
    {
        cout << "Каталог пустой\n";
        return;
    }
    bool found = false;
    string search;
    cout << "Введи название: ";
    getline(cin, search);
    cout << "Результаты поиска: \n";
    for (const auto &game : catalog)
    {
        if (game.getName().find(search) != string::npos)
        {
            info(game);
            found = true;
        }
    }   
    if (!found)
        cout << "Игры с таким названием не нашлось";
}

void addGame(vector<Game> &catalog)
{
    string name;
    while (true)
    {
        cout << "Введи название игры\n";
        getline(cin, name);
        if (name.empty())
            cout << "Недопустимое название\n";
        else
            break;
    }
    int players;
    while (true)
    {
        cout << "Введи количество игроков\n";
        cin >> players;
        if (players <= 0)
            cout << "Должен быть хотя бы один игрок\n";
        else
            break;
    }
    double rating;
    while (true)
    {
        cout << "Укажи рейтинг игры от 1 до 10\n";
        cin >> rating;
        if (rating > 10.0 || rating < 1.0)
            cout << "Рейтинг должен быть в указаном диапазоне\n";
        else
            break;
    }
    cin.clear();
    cin.ignore(10000, '\n');
    Game newGame(name, players, rating);
    catalog.push_back(newGame);
    cout << "Игра добавлена\n";
}

int main()
{
    vector<Game> catalog;
    string choose;
    do
    {
        cout << "\nКаталог игр\n";
        cout << "1. Добавить игру\n";
        cout << "2. Вывести список игр\n";
        cout << "3. Найти игры по названию\n";
        cout << "4. Отсортировать по рейтингу\n";
        cout << "5. Подсчитать игры с рейтингом выше заданного\n";
        cout << "Введи quit или exit для выхода\n";
        cout << "Выбери действие: ";
        getline(cin, choose);
        if (choose == "1")
            addGame(catalog);
        else if (choose == "2")
            listGames(catalog);
        else if (choose == "3")
            searchGame(catalog);
        else if (choose == "4")
            sortGames(catalog);
        else if (choose == "5")
            countGamesWithRating(catalog);
        else if (choose == "quit" || choose == "exit" || 
                 choose == "Quit" || choose == "Exit" || 
                 choose == "QUIT" || choose == "EXIT")
            cout << "Выход из программы\n";
        else
            cout << "Неверный пункт меню\n";
    } 
    while (choose != "quit" && choose != "exit" && 
           choose != "Quit" && choose != "Exit" && 
           choose != "QUIT" && choose != "EXIT");
    return 0;
}