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