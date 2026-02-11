import java.util.ArrayList;
import java.util.List;

public class NumberTheory {

    private static final long MOD = 1_000_000_007L;

    public static boolean isPrime(long num) {
        if (num == 0 || num == 1) return false;
        for (long i = 2; i * i <= num; ++i) {
            if (num % i == 0) return false;
        }
        return true;
    }

    public static List<Long> divisors(long num) {
        List<Long> divs = new ArrayList<>();
        for (long i = 1; i * i <= num; i++) {
            if (num % i == 0) {
                divs.add(i);
                if (i != num / i) {
                    divs.add(num / i);
                }
            }
        }
        divs.sort(null);
        return divs;
    }

    public static List<Long> primeFactors(long num) {
        List<Long> factors = new ArrayList<>();
        for (long i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                factors.add(i);
                while (num % i == 0) num /= i;
            }
        }
        if (num > 1) factors.add(num);
        return factors;
    }

    public static List<int[]> primeFactorsWithCount(long num) {
        List<int[]> factors = new ArrayList<>();
        for (long i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                int count = 0;
                while (num % i == 0) {
                    num /= i;
                    count++;
                }
                factors.add(new int[]{(int) i, count});
            }
        }
        if (num > 1) factors.add(new int[]{(int) num, 1});
        return factors;
    }

    public static int add(long f, long s) {
        return (int) (((f % MOD) + (s % MOD)) % MOD);
    }

    public static int sub(long f, long s) {
        return (int) (((f % MOD) - (s % MOD) + MOD) % MOD);
    }

    public static int mul(long f, long s) {
        return (int) (((f % MOD) * (s % MOD)) % MOD);
    }

    public static int div(long f, long s) {
        return mul(f, fastModPower(s, MOD - 2));
    }

    public static long fastPower(long base, long power) {
        long result = 1;
        while (power > 0) {
            if ((power & 1) == 1) result *= base;
            base *= base;
            power >>= 1;
        }
        return result;
    }

    public static int fastModPower(long base, long power) {
        long result = 1;
        base %= MOD;
        while (power > 0) {
            if ((power & 1) == 1) result = (result * base) % MOD;
            base = (base * base) % MOD;
            power >>= 1;
        }
        return (int) result;
    }

    public static List<Integer> sieve(int num) {
        boolean[] isComposite = new boolean[num + 1];
        List<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= num; i++) {
            if (!isComposite[i]) {
                primes.add(i);
                for (long j = (long) i * i; j <= num; j += i) {
                    isComposite[(int) j] = true;
                }
            }
        }
        return primes;
    }

    public static long gcd(long f, long s) {
        if (s == 0)
            return f;
        return gcd(s, f % s);
    }

    public static long lcm(long f, long s) {
        return f / gcd(f, s) * s;
    }
}
