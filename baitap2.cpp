#include <iostream>

using namespace std;

int main()
{
    int so;
    // 1 2 3 4
    cin >> so;
    // if (so == 1)
    // {
    //     cout << "so1";
    // }
    // else if (so == 2)
    // {
    //     cout << "so 2";
    // }
    // else if (so == 3)
    // {
    //     cout << "so 3";
    // }
    // else if (so == 4)
    // {
    //     cout << "so 4";
    // }
    // else
    // {
    //     cout << "so lon hon 4";
    // }

    switch (so)
    {
    case 1:
        cout << "rut tien";
    case 2:
        cout << "huy kich hoat";
        break;
    case 3:
        cout << "so 3";
        break;
    case 4:
        cout << "so 4";
        break;
    default:
        cout << "so lon hon 4";
    }
}