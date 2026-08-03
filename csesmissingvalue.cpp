#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    long long total = (long long)n * (n + 1) / 2;
    long long given_sum = 0;
    
    for (int i = 0; i < n - 1; i++) {
        int num;
        cin >> num;
        given_sum += num;
    }
    
    cout << (total - given_sum);
    return 0;
}