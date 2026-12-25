#include <iostream>
#include <string>
#include <list>
#include <algorithm>

using namespace std;

class Task
{
private:
    int id_;
    string title_;
    int priority_;

public:
    Task(int id, const string &title, int priority)
        : id_(id), title_(title), priority_(priority)
    {
    }

    int getId() const { return id_; }
    string getTitle() const { return title_; }
    int getPriority() const { return priority_; }
    void setPriority(int priority) { priority_ = priority; }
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

list<Task>::iterator findTask(list<Task> &tasks, int id)
{
    return find_if(tasks.begin(), tasks.end(), [id](const Task &task)
    {
        return task.getId() == id;
    });
}

void printTask(const Task &task)
{
    cout << "id: " << task.getId() << ", название: " << task.getTitle()
         << ", приоритет: " << task.getPriority() << "\n";
}

void printList(const string &header, const list<Task> &tasks)
{
    cout << header << ":\n";
    if (tasks.empty())
        cout << "Список пустой\n";
    for (const Task &task : tasks)
        printTask(task);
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

bool readPriority(int &priority)
{
    cout << "Введи приоритет от 1 до 3 (1 - самый высокий)\n";
    if (!readNumber(priority) || priority < 1 || priority > 3)
    {
        cout << "Ошибка: приоритет должен быть от 1 до 3\n";
        return false;
    }
    return true;
}

void addTask(list<Task> &active, list<Task> &done)
{
    int id, priority;
    string title;
    if (!readId(id))
        return;
    if (findTask(active, id) != active.end() || findTask(done, id) != done.end())
    {
        cout << "Ошибка: такой id уже есть\n";
        return;
    }
    cout << "Введи название\n";
    getline(cin, title);
    if (title.find_first_not_of(" \t") == string::npos)
    {
        cout << "Ошибка: название не может быть пустым\n";
        return;
    }
    if (!readPriority(priority))
        return;
    active.push_back(Task(id, title, priority));
    cout << "Задача добавлена\n";
}

void showTask(list<Task> &active, list<Task> &done)
{
    int id;
    if (!readId(id))
        return;
    auto it = findTask(active, id);
    if (it != active.end())
    {
        cout << "Активная задача:\n";
        printTask(*it);
        return;
    }
    it = findTask(done, id);
    if (it != done.end())
    {
        cout << "Выполненная задача:\n";
        printTask(*it);
        return;
    }
    cout << "Задача не найдена\n";
}

void removeTask(list<Task> &active)
{
    int id;
    if (!readId(id))
        return;
    auto it = findTask(active, id);
    if (it == active.end())
    {
        cout << "Среди активных задач такой нет\n";
        return;
    }
    active.erase(it);
    cout << "Задача удалена\n";
}

void changePriority(list<Task> &active)
{
    int id, priority;
    if (!readId(id))
        return;
    auto it = findTask(active, id);
    if (it == active.end())
    {
        cout << "Среди активных задач такой нет\n";
        return;
    }
    if (!readPriority(priority))
        return;
    it->setPriority(priority);
    cout << "Приоритет изменён\n";
}

void completeTask(list<Task> &active, list<Task> &done)
{
    int id;
    if (!readId(id))
        return;
    auto it = findTask(active, id);
    if (it == active.end())
    {
        cout << "Среди активных задач такой нет\n";
        return;
    }
    done.splice(done.end(), active, it);
    cout << "Задача выполнена\n";
}

int main()
{
    list<Task> active;
    list<Task> done;
    string choice;

    while (true)
    {
        cout << "\n1 - добавить\n2 - найти по id\n3 - удалить\n4 - изменить приоритет\n";
        cout << "5 - завершить\n6 - вывести оба списка\n7 - отсортировать по приоритету\n0 - выход\n";

        if (!getline(cin, choice) || choice == "0")
            break;

        if (choice == "1") addTask(active, done);
        else if (choice == "2") showTask(active, done);
        else if (choice == "3") removeTask(active);
        else if (choice == "4") changePriority(active);
        else if (choice == "5") completeTask(active, done);
        else if (choice == "6")
        {
            printList("Активные задачи", active);
            printList("Выполненные задачи", done);
        }
        else if (choice == "7")
        {
            active.sort([](const Task &a, const Task &b)
            {
                return a.getPriority() < b.getPriority();
            });
            printList("Активные задачи", active);
        }
        else cout << "Нет такой команды\n";
    }
    return 0;
}