# Лабораторная работа №3

# Тема

Задача Иосифа Флавия. Реализация структур данных различными способами.

---

# Цель работы

Изучение структур данных и сравнение производительности различных способов реализации.

---

# Постановка задачи

Вокруг считающего стоит N человек, из которых выделен первый, а остальные занумерованы по часовой стрелке числами от 2 до N.

Считающий ведет счет до M. Человек, на котором остановился счет, выходит из круга. Счет продолжается со следующего человека до тех пор, пока не останется один человек.

Необходимо:

1. Определить номер оставшегося человека.
2. Реализовать структуру данных тремя способами:

* через массив;
* через связанный список;
* с использованием STL.

3. Сравнить производительность реализаций.

---

# Используемые технологии

* Язык программирования: C++
* Компилятор: g++
* STL библиотека

---

# Реализация через массив

## array_version.cpp

```cpp
#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace chrono;

int josephusArray(int N, int M)
{
    vector<int> people;

    for (int i = 1; i <= N; i++)
    {
        people.push_back(i);
    }

    int index = 0;

    while (people.size() > 1)
    {
        index = (index + M - 1) % people.size();
        people.erase(people.begin() + index);
    }

    return people[0];
}

int main()
{
    int N = 10;
    int M = 3;

    auto start = high_resolution_clock::now();

    int result = josephusArray(N, M);

    auto end = high_resolution_clock::now();

    double time = duration<double, milli>(end - start).count();

    cout << "Result: " << result << endl;
    cout << "Time: " << time << " ms" << endl;

    cout << "\nАвтор: Деренков Даниил Дмитриевич" << endl;
    cout << "Группа: ПОВа-025" << endl;

    return 0;
}
```

---

# Реализация через связанный список

## linked_list.cpp

```cpp
#include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

struct Node
{
    int data;
    Node* next;
};

int josephusList(int N, int M)
{
    Node* head = new Node{1, nullptr};
    Node* prev = head;

    for (int i = 2; i <= N; i++)
    {
        prev->next = new Node{i, nullptr};
        prev = prev->next;
    }

    prev->next = head;

    Node* ptr = head;
    Node* before = prev;

    while (ptr != ptr->next)
    {
        for (int i = 1; i < M; i++)
        {
            before = ptr;
            ptr = ptr->next;
        }

        before->next = ptr->next;
        delete ptr;
        ptr = before->next;
    }

    int result = ptr->data;
    delete ptr;

    return result;
}

int main()
{
    int N = 10;
    int M = 3;

    auto start = high_resolution_clock::now();

    int result = josephusList(N, M);

    auto end = high_resolution_clock::now();

    double time = duration<double, milli>(end - start).count();

    cout << "Result: " << result << endl;
    cout << "Time: " << time << " ms" << endl;

    cout << "\nАвтор: Деренков Даниил Дмитриевич" << endl;
    cout << "Группа: ПОВа-025" << endl;

    return 0;
}
```

---

# Реализация через STL

## stl_version.cpp

```cpp
#include <iostream>
#include <list>
#include <chrono>

using namespace std;
using namespace chrono;

int josephusSTL(int N, int M)
{
    list<int> people;

    for (int i = 1; i <= N; i++)
    {
        people.push_back(i);
    }

    auto it = people.begin();

    while (people.size() > 1)
    {
        for (int i = 1; i < M; i++)
        {
            ++it;

            if (it == people.end())
                it = people.begin();
        }

        it = people.erase(it);

        if (it == people.end())
            it = people.begin();
    }

    return people.front();
}

int main()
{
    int N = 10;
    int M = 3;

    auto start = high_resolution_clock::now();

    int result = josephusSTL(N, M);

    auto end = high_resolution_clock::now();

    double time = duration<double, milli>(end - start).count();

    cout << "Result: " << result << endl;
    cout << "Time: " << time << " ms" << endl;

    cout << "\nАвтор: Деренков Даниил Дмитриевич" << endl;
    cout << "Группа: ПОВа-025" << endl;

    return 0;
}
```

---


# Результата выполнения

![alt text](image.png)

![alt text](image-1.png)

![alt text](image-2.png)
---


# Вывод

В ходе лабораторной работы была решена задача Иосифа Флавия с использованием трех различных способов реализации структур данных. Реализация через массив оказалась самой простой, но менее эффективной при удалении элементов. Связанный список обеспечивает более эффективное удаление элементов. STL реализация является наиболее удобной и безопасной благодаря использованию стандартной библиотеки языка C++.
