#include <iostream>
using namespace std;

// phân loại học lực của 3 bạn trong lớp với quang 9 điểm tổng kết, cường 7 điểm tổng kết, kiên 4 điểm
// với quy tắc là nếu  dtk >= 8 -> giỏi, 8> dtk >= 6 -> khá,
// dưới 6 trung bình viết chương trình xếp loại học lực cho 3 bạn
string xepLoai(double dtk)
{
    if (dtk >= 8)
    {
        return "gioi";
    }
    else if (dtk >= 6)
    {
        return "kha";
    }
    else
    {
        return "trung binh";
    }
}

int main()
{

    cout << "Quang dat ket qua " << xepLoai(9) << endl;
    cout << "Cuong dat ket qua " << xepLoai(7) << endl;
    cout << "Kien dat ket qua " << xepLoai(4) << endl;
}