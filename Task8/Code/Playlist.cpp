#include <iostream>
#include <string>
#include <list>
#include <algorithm>

using namespace std;

class Track
{
private:
    int id_;
    string title_;
    string artist_;

public:
    Track(int id, const string &title, const string &artist)
        : id_(id), title_(title), artist_(artist)
    {
    }

    int getId() const { return id_; }
    string getTitle() const { return title_; }
    string getArtist() const { return artist_; }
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

list<Track>::iterator findTrack(list<Track> &playlist, int id)
{
    return find_if(playlist.begin(), playlist.end(), [id](const Track &track)
    {
        return track.getId() == id;
    });
}

void printTrack(const Track &track)
{
    cout << "id: " << track.getId() << ", " << track.getArtist()
         << " - " << track.getTitle() << "\n";
}

bool readId(int &id)
{
    cout << "Введи id\n";
    if (!readNumber(id) || id <= 0)
    {
        cout << "Ошибка: id должен быть положительным числом\n";
        return false;
    }
    return true;
}

bool readText(const string &message, string &text)
{
    cout << message << "\n";
    getline(cin, text);
    if (text.find_first_not_of(" \t") == string::npos)
    {
        cout << "Ошибка: поле не может быть пустым\n";
        return false;
    }
    return true;
}

void showCurrent(const list<Track> &playlist, list<Track>::iterator current)
{
    if (current == playlist.end())
    {
        cout << "Плейлист пустой\n";
        return;
    }
    cout << "Текущий трек: ";
    printTrack(*current);
}

void addTrack(list<Track> &playlist, list<Track>::iterator &current)
{
    int id;
    string title, artist;
    if (!readId(id))
        return;
    if (findTrack(playlist, id) != playlist.end())
    {
        cout << "Ошибка: такой id уже есть\n";
        return;
    }
    if (!readText("Введи название", title) || !readText("Введи исполнителя", artist))
        return;
    playlist.push_back(Track(id, title, artist));
    if (current == playlist.end())
        current = playlist.begin();
    cout << "Трек добавлен\n";
}

void removeTrack(list<Track> &playlist, list<Track>::iterator &current)
{
    int id;
    if (!readId(id))
        return;
    auto it = findTrack(playlist, id);
    if (it == playlist.end())
    {
        cout << "Трек не найден\n";
        return;
    }
    if (it == current)
    {
        current = playlist.erase(it);
        if (current == playlist.end() && !playlist.empty())
            current = playlist.begin();
    }
    else
        playlist.erase(it);
    cout << "Трек удалён\n";
    showCurrent(playlist, current);
}

void selectTrack(list<Track> &playlist, list<Track>::iterator &current)
{
    int id;
    if (!readId(id))
        return;
    auto it = findTrack(playlist, id);
    if (it == playlist.end())
    {
        cout << "Трек не найден\n";
        return;
    }
    current = it;
    showCurrent(playlist, current);
}

void nextTrack(list<Track> &playlist, list<Track>::iterator &current)
{
    if (!playlist.empty())
    {
        ++current;
        if (current == playlist.end())
            current = playlist.begin();
    }
    showCurrent(playlist, current);
}

void previousTrack(list<Track> &playlist, list<Track>::iterator &current)
{
    if (!playlist.empty())
    {
        if (current == playlist.begin())
            current = playlist.end();
        --current;
    }
    showCurrent(playlist, current);
}

void moveToFront(list<Track> &playlist)
{
    int id;
    if (!readId(id))
        return;
    auto it = findTrack(playlist, id);
    if (it == playlist.end())
    {
        cout << "Трек не найден\n";
        return;
    }
    playlist.splice(playlist.begin(), playlist, it);
    cout << "Трек перемещён в начало\n";
}

void printPlaylist(const list<Track> &playlist, list<Track>::iterator current)
{
    if (playlist.empty())
    {
        cout << "Плейлист пустой\n";
        return;
    }
    for (auto it = playlist.begin(); it != playlist.end(); ++it)
    {
        cout << (it == current ? "> " : "  ");
        printTrack(*it);
    }
}

int main()
{
    list<Track> playlist;
    list<Track>::iterator current = playlist.end();
    string choice;

    while (true)
    {
        cout << "\n1 - добавить\n2 - удалить по id\n3 - выбрать текущий трек\n4 - следующий\n";
        cout << "5 - предыдущий\n6 - переместить в начало\n7 - вывести\n0 - выход\n";

        if (!getline(cin, choice) || choice == "0")
            break;

        if (choice == "1") addTrack(playlist, current);
        else if (choice == "2") removeTrack(playlist, current);
        else if (choice == "3") selectTrack(playlist, current);
        else if (choice == "4") nextTrack(playlist, current);
        else if (choice == "5") previousTrack(playlist, current);
        else if (choice == "6") moveToFront(playlist);
        else if (choice == "7") printPlaylist(playlist, current);
        else cout << "Нет такой команды\n";
    }
    return 0;
}