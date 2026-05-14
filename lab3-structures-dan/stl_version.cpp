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