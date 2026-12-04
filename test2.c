#include <stdio.h>

int main()
{
    int t;
    scanf("%d", &t);
    for (int l = 0; l < t; l++)
    {
        int n, isChinhPhuong = 0;
        scanf("%d", &n);
        for (int i = 0; i < n; i++)
        {
            if (i * i == n)
            {
                isChinhPhuong = 1;
                break;
            }
        }

        if (isChinhPhuong == 1)
        {
            printf("YES\n");
        }
        else
        {
            printf("NO\n");
        }
    }
}