#include <iostream>
#include <fstream>
using namespace std;

int main()
{

    ifstream fin("diem.txt");
    if (!fin.is_open())
    {
        cout << "khong thay file" << endl;
        return 0;
    }
    int soNguyen, tong = 0;

    while (fin >> soNguyen)
    { // Doc lien tuc den khi het file
        cout << soNguyen << endl;
        tong += soNguyen;
    }
    fin.close();
    cout << "Tong: " << tong;
}