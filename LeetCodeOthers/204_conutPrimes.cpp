/*
204. 计数质数

给定整数 n ，返回 所有小于非负整数 n 的质数的数量 。

0 <= n <= 5 * 10^6
*/
#include <bits/stdc++.h>
using namespace std;

int countPrimes(int n) {
    if(n <= 1) return 0;
    int ans = 0;
    vector<bool> is_prime(n + 1, true);
    vector<int> primes;
    is_prime[0] = is_prime[1] = false;
    for(int i = 2; i < n; i++) {
        if(is_prime[i]) {
            ans++;
            primes.push_back(i);
        }
        for(int p : primes) {
            if(i * p > n) break;
            is_prime[i * p] = false;
            if(i % p == 0) break;
        }
    }
    return ans;
}

int main() {
    cout << countPrimes(0) << " " << countPrimes(1) << " " << countPrimes(10) << " " << countPrimes(100) << "\n";
    return 0;
}