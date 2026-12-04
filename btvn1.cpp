#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    vector<ll> num = {2, 1, 1, 1, 3, 4, 5, 6, 8};
    int left = 0;
    int max_len = 1;
    for (int right = 1; right < num.size(); right++)
    {
        if (num[right] <= num[right - 1])
        {
            left = right;
        }
        max_len = max(max_len, right - left + 1);
    }
    cout << max_len;
}