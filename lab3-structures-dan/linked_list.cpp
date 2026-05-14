#include <iostream>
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