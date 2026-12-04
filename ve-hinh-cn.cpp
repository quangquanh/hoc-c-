#include <iostream>
using namespace std;

int main()
{
    int N;

    cout << "Nhap so dong N: ";
    cin >> N; // scanf(&N);

    for (int i = 1; i <= N; i++)
    {

        for (int j = 1; j <= N; j++)
        {
            cout << "*";
        }

        cout << endl;
    }

    return 0;
}