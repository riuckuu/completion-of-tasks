#include <iostream>

using namespace std;

struct Student
{
    char name[30];
    int age;
    double grades;
};

int main()
{
    int number;
    cout << "Введи свой номер из журнала\n";
    cin >> number;
    if (number <= 0)
    {
        cout << "Номер в журнале начинается с 1\n";
        return 1;
    }
    int n = 3 + (number % 3);
    Student *students = (Student*)malloc(n * sizeof(Student));
    if (students == NULL)
    {
        cout << "Ошибка выделения памяти\n" << endl;
        return 1;
    }
    Student arr[6] = 
    {
        {"Kolyan", 18, 3.9}, {"Ilya", 19, 4.5}, {"Anya", 20, 4.8},
        {"Olya", 17, 3.7}, {"Nina", 21, 5.0}, {"Svyatozar", 22, 5.0}
    };
    for (int i = 0;i < n;i++)
        students[i] = arr[i];
    Student *ptr = students;
    Student *best = ptr;
    double sum = 0;
    cout << "Список студентов:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << (ptr + i)->name << ", возраст - " 
             << (ptr + i)->age  << ", оценка - " 
             << (ptr + i)->grades << endl;
        sum += (ptr + i)->grades;
        if ((ptr + i)->grades > best->grades)
            best = (ptr + i);
    }
    double avg = sum / n;
    cout << "Средняя оценка: " << avg << endl;
    cout << "Лучший студент: " << best->name << " - " << best->grades << endl;
    free(students);
    students = NULL;
    return 0;
}