#include <stdio.h>

int main()
{
    int t;
    scanf("%d", &t);
    while (t--)
    {
        long long n;
        int dem = 0;
        scanf("%lld", &n);
        if (n % 2 == 0)
        {
            // i chan va i | n  <=>  (i/2) | (n/2)
            // => so uoc chan cua n = so uoc cua n/2
            long long m = n / 2;
            for (long long i = 1; i * i <= m; i++)
            {
                if (m % i == 0)
                {
                    dem++;                // uoc i
                    if (i != m / i) dem++; // uoc doi xung m/i
                }
            }
        }
        printf("%d\n", dem);
    }
    return 0;
}
