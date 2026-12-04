#include <stdio.h>
#include <stdbool.h>

int main()
{
    int t, n;
    scanf("%d", &t);
    for (int i = 0; i < t; i++)
    {
        scanf("%d", &n);
        bool isPrime = true;

        if (n == 1)
        {
            printf("YES\n");
            continue;
        }

        if (n == 2)
        {
            printf("YES\n");
            continue;
        }

        for (int j = 2; j <= n - 1; j++)
        {
            if (n % j == 0)
            {
                isPrime = false;
                break;
            }
        }

        if (isPrime == true)
        {
            printf("YES\n");
        }
        else
        {
            printf("NO\n");
        }
    }
}

// bắt đầu
// nhập số bộ test
// nhập số n
// lặp từ 2 đến n
// mỗi vòng lặp sẽ check n chia cho i
// nếu n chia hết cho i thì kết luận không phải số nguyên tố và dừng lặp
// nếu hết vòng lặp mà n không chia hết cho số nào -> kết luận n là số nguyên tố
// kết thúc
