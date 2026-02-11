# Number Theory — CP Template

A competitive programming template covering the most common **number theory** operations: primality checks, factorization, modular arithmetic, sieve, GCD/LCM, and fast exponentiation. Implemented as a single static class in both **C++** and **Java** — just copy it into your solution and use what you need.

---

## Why Number Theory in Competitive Programming?

Number theory is the foundation of a large portion of competitive programming problems. Understanding how numbers relate to each other — what divides what, which numbers are prime, how to work with remainders — unlocks a wide range of problem types.

The two most common reasons for failed submissions in CP are **overflow** and **TLE (Time Limit Exceeded)**. Number theory gives you the right tools to avoid both:

- **Overflow** → Modular arithmetic functions (`add`, `sub`, `mul`, `div`) keep values within bounds at every step, so intermediate results never exceed integer limits.
- **TLE on exponentiation** → Binary exponentiation (`fastPower`, `fastModPower`) computes powers in O(log n) instead of O(n) — critical when the exponent can be up to 10^18.
- **TLE on prime generation** → The Sieve of Eratosthenes (`sieve`) finds all primes up to N in nearly O(n) time, instead of checking each number individually.
- **TLE on factorization** → Trial division up to √n (`primeFactors`, `divisors`) reduces the work from O(n) to O(√n) per number.
- **TLE on GCD** → The Euclidean algorithm (`gcd`) runs in O(log n) instead of brute-forcing common divisors.

Without these tools, many problems that look purely logical or combinatorial become unsolvable — because at their core, they depend on properties of numbers.

All modular functions use `MOD = 1e9 + 7`, the most common modulus in CP problems.

---

## Functions

### `isPrime(num)`

Checks if a number is prime by testing all divisors up to √n.

**Why this way?** If `n` has a factor, at least one of them is ≤ √n. So we only need to check up to √n — no need to go further. Simple and fast enough when you need to check a single number (or a few numbers) during a problem.

```
isPrime(7)  → true
isPrime(10) → false
```

---

### `divisors(num)`

Returns all divisors of a number, sorted.

**Why this way?** Divisors come in pairs: if `i` divides `n`, then `n/i` also divides `n`. So we loop up to √n and grab both at once. This gives us all divisors in O(√n) instead of O(n).

```
divisors(12) → [1, 2, 3, 4, 6, 12]
```

---

### `primeFactors(num)`

Returns the distinct prime factors of a number.

**Why this way?** Trial division — try dividing by every number from 2 to √n. Once we find a factor, we divide it out completely before moving on. If anything remains after the loop, it's a prime factor greater than √n.

```
primeFactors(60) → [2, 3, 5]
```

---

### `add(f, s)`, `sub(f, s)`, `mul(f, s)`

Modular addition, subtraction, and multiplication.

**Why this way?** In CP, answers often need to be printed mod 1e9+7. You can't just compute the answer and mod at the end — intermediate values overflow. These helper functions keep every step within bounds.

The `sub` function adds MOD before taking the remainder to handle the case where `f < s`, which would give a negative result. Many contestants get WA from forgetting this.

```
add(1000000006, 5) → 4
sub(3, 5)          → 1000000005
mul(100000, 100000) → 999999937
```

---

### `div(f, s)`

Modular division — computes `f / s` under mod.

**Why this way?** You can't just do `(f / s) % MOD` — integer division and modular arithmetic don't work that way. Instead, we multiply `f` by the **modular inverse** of `s`. Since MOD is prime, Fermat's Little Theorem tells us that the inverse of `s` is `s^(MOD-2) % MOD`. So `div(f, s) = mul(f, fastModPower(s, MOD - 2))`.

```
div(10, 2) → 5
```

---

### `fastPower(base, power)`

Computes base^power without mod, using binary exponentiation.

**Why this way?** Naive exponentiation (multiplying `base` by itself `power` times) is O(n). Binary exponentiation is O(log n) — it squares the base and halves the exponent each step. If the current bit of the exponent is 1, we multiply the result by the current base.

```
fastPower(2, 10) → 1024
```

---

### `fastModPower(base, power)`

Same as above but takes mod at every step to prevent overflow.

**Why this way?** When power is huge (like 10^18), the result doesn't fit in any integer type. By taking mod at each multiplication step, we keep numbers manageable while still getting the correct modular result.

```
fastModPower(2, 30) → 1073741824
```

---

### `sieve(num)`

Generates all primes up to `num` using the Sieve of Eratosthenes.

**Why this way?** When you need ALL primes up to some limit (not just checking one number), sieve is the way to go. It marks multiples of each prime as composite, starting from i² (since smaller multiples were already handled by smaller primes). It runs in roughly O(n log log n) which is nearly linear.

```
sieve(20) → [2, 3, 5, 7, 11, 13, 17, 19]
```

---

### `gcd(f, s)`

Computes the Greatest Common Divisor using the Euclidean algorithm.

**Why this way?** The Euclidean algorithm repeatedly replaces the larger number with the remainder of dividing the two. It's O(log(min(f, s))) and is the standard approach everywhere. The recursive version is clean and easy to remember.

```
gcd(12, 8) → 4
```

---

### `lcm(f, s)`

Computes the Least Common Multiple.

**Why this way?** `lcm(a, b) = a / gcd(a, b) * b`. We divide first, then multiply, to avoid overflow. This is a classic trick in CP — always reduce before you multiply when you can.

```
lcm(4, 6) → 12
```

---

## Project Structure

```
NumberTheory/
├── README.md
├── C++/
│   └── NumberTheory.cpp
└── Java/
    └── NumberTheory.java
```

---

