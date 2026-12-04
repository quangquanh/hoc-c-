#include <stdio.h>
#include <stdlib.h>
// Trò Chơi Đoán Số Bí Mật — Ứng Dụng Vòng Lặp do...while

// Chương trình chọn ngẫu nhiên 1 số bí mật từ 1–100.
// Dùng do...while liên tục cho người chơi nhập số đoán,
// thông báo "Lớn hơn"/"Nhỏ hơn" cho đến khi đoán đúng thì dừng
// và in ra số lần đã đoán.
int main()
{
    // int n;
    // scanf("%d", &n);
    int a[5] = {1, 6, 1, 4, 3};
    int tong = 0, max = a[0];

    for (int i = 0; i < 5; i++)
    {
        tong = tong + a[i];
        if (a[i] > max)
        {
            max = a[i];
        }
    }
    printf("max la %d, tong la %d", max, tong);
}