#include <iostream>

using namespace std;
int main()
{
    // nhập vào 2 số a và b in ra số lớn hơn
    int a;
    cout << "moi nhap a" << endl;
    cin >> a;
    // if (a >= 18)
    // {
    //     cout << "Du tuoi";
    // }
    // else
    // {
    //     cout << "Doi lon roi hang xem";
    // }

    // cout << ((a >= 18) ? "Du tuoi" : "Doi lon roi hang xem") << endl;

    // if (a >= 0)
    // {
    //     cout << a;
    // }
    // else
    // {
    //     cout << -a;
    // }

    cout << ((a >= 0) ? a : -a) << endl;

    // string ketqua;
    // if (a % 2 == 0)
    // {
    //     ketqua = "Chan";
    // }
    // else
    // {
    //     ketqua = "Le";
    // }

    // ketqua = (a % 2 == 0) ? "Chan" : "Le";

    // cout << ketqua << endl;

    // bool trangThaiDangNhap = false;

    // if (trangThaiDangNhap)
    // {
    //     cout << "Moi vao";
    // }
    // else
    // {
    //     cout << "Cook";
    // }

    // cout << ((trangThaiDangNhap) ? "Moi vao" : "cook") << endl;
}