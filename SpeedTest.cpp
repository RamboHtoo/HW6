#include <cstdlib>
#include <ctime>
#include <iostream>
#include "RedBlackTree.h"

using namespace std;

int main()
{
    const int N = 3700000;

    clock_t start = clock();

    RedBlackTree rbt;

    for(int i = 0; i < N; i++)
    {
        rbt.Insert(i);
    }

    clock_t stop = clock();

    double duration =
        static_cast<double>(stop - start) /
        CLOCKS_PER_SEC;

    cout << "Collected "
         << rbt.Size()
         << " ID numbers in "
         << duration
         << " seconds."
         << endl;


    srand(time(nullptr));


    // Simulate 5 people leaving.
    cout << endl;
    cout << "Removing 5 IDs..." << endl;

    int removed = 0;

    while(removed < 5)
    {
        int id = rand() % N;

        if(rbt.Contains(id))
        {
            clock_t removeStart = clock();

            rbt.Remove(id);

            clock_t removeStop = clock();

            double removeTime =
                static_cast<double>(
                    removeStop - removeStart
                ) / CLOCKS_PER_SEC;

            cout << "Remove(" << id << "): "
                 << removeTime
                 << " seconds"
                 << endl;

            removed++;
        }
    }


    // Simulate 5 people joining.
    cout << endl;
    cout << "Adding 5 IDs..." << endl;

    int added = 0;

    while(added < 5)
    {
        int id = rand() % (N * 2);

        if(!rbt.Contains(id))
        {
            clock_t insertStart = clock();

            rbt.Insert(id);

            clock_t insertStop = clock();

            double insertTime =
                static_cast<double>(
                    insertStop - insertStart
                ) / CLOCKS_PER_SEC;

            cout << "Insert(" << id << "): "
                 << insertTime
                 << " seconds"
                 << endl;

            added++;
        }
    }


    cout << endl;
    cout << "Final size: "
         << rbt.Size()
         << endl;

    return 0;
}