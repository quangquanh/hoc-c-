#include <iostream>
using namespace std;

int main()
{
    int x, y;
    cin >> x;
    cin >> y;
    for (int i = 0; i <= 9; i++)
    {
        for (int j = 0; j <= 9; j++)
        {
            cout << "thu voi i=" << i << " j=" << j << endl;
            if (i == x && j == y)
            {
                cout << "Da tim thay ma PIN: " << i << j << endl;
                return 0;
            }
        }
    }

    return 0;
}