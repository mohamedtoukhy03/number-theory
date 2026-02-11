#include <bits/stdc++.h>
#define ll long long
using namespace std;

class NumberTheory {
private:
    static const ll MOD = 1'000'000'007LL;

public:
    static bool isPrime(ll num) {
        if (num == 0 || num == 1) return false;
        for (ll i = 2; i * i <= num; ++i) {
            if (num % i == 0) return false;
        }
        return true;
    }

    static vector<ll> divisors(ll num) {
        vector<ll> divs;
        for (ll i = 1; i * i <= num; i++) {
            if (num % i == 0) {
                divs.push_back(i);
                if (i != num / i) {
                    divs.push_back(num / i);
                }
            }
        }
        sort(divs.begin(), divs.end());
        return divs;
    }

    static vector<ll> primeFactors(ll num) {
        vector<ll> factors;
        for (ll i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                factors.push_back(i);
                while (num % i == 0) num /= i;
            }
        }
        if (num > 1) factors.push_back(num);
        return factors;
    }

    static vector<pair<int, int>> primeFactorsWithCount(ll num) {
        vector<pair<int, int>> factors;
        for (ll i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                int count = 0;
                while (num % i == 0) {
                    num /= i;
                    count++;
                }
                factors.emplace_back((int)i, count);
            }
        }
        if (num > 1) factors.emplace_back((int)num, 1);
        return factors;
    }

    static int add(ll f, ll s) {
        return (int)(((f % MOD) + (s % MOD)) % MOD);
    }

    static int sub(ll f, ll s) {
        return (int)(((f % MOD) - (s % MOD) + MOD) % MOD);
    }

    static int mul(ll f, ll s) {
        return (int)(((f % MOD) * (s % MOD)) % MOD);
    }

    static int div(ll f, ll s) {
        return mul(f, fastModPower(s, MOD - 2));
    }

    static ll fastPower(ll base, ll power) {
        ll result = 1;
        while (power > 0) {
            if (power & 1) result *= base;
            base *= base;
            power >>= 1;
        }
        return result;
    }

    static int fastModPower(ll base, ll power) {
        ll result = 1;
        base %= MOD;
        while (power > 0) {
            if (power & 1) result = (result * base) % MOD;
            base = (base * base) % MOD;
            power >>= 1;
        }
        return (int)result;
    }

    static vector<int> sieve(int num) {
        vector<bool> isComposite(num + 1, false);
        vector<int> primes;
        for (int i = 2; i <= num; i++) {
            if (!isComposite[i]) {
                primes.push_back(i);
                for (ll j = (ll)i * i; j <= num; j += i) {
                    isComposite[j] = true;
                }
            }
        }
        return primes;
    }

    static ll gcd(ll f, ll s) {
        if (s == 0)
            return f;
        return gcd(s, f % s);
    }

    static ll lcm(ll f, ll s) {
        return f / gcd(f, s) * s;
    }
};
