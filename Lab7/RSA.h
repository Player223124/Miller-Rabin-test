#include "Prime.h"
#include <tuple>

// Поиск найбольшего общего делителя при помощи алгоритма Евклида
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Поиск взаимно простого
int find_co_prime(int num) {
    int coPrime = 2;
    while (gcd(num, coPrime) != 1) {
        coPrime++; // увеличиваем число, пока не найдем взаимно простое
    }
    return coPrime;
}

// Поиск e, удовлетворяющего условию ed = 1 (mod m)
long long find_e(long long a, long long b) {
    for (long long e = 1; e < b; e++) {
        if ((e * a) % b == 1) return e;
    }
    return -1;
}

// Генерация ключей
tuple <long long, long long, long long> key_gen(int bits) {
    long long p = generate_prime(bits), q = generate_prime(bits);
    long long n = p * q, m = (p - 1) * (q - 1);
    long long d = find_co_prime(m);
    long long e = find_e(d, m);
    return { e, d, n };
}

// Алгоритм RSA. На вход поступает вектор дискретного представления символов, 
vector<long long> RSA(vector<long long> inp, long long e, long long d, long long n, bool encode) {
    vector<long long> closed;

    if (encode) {
        for (long long ch : inp) {
            long long temp = power(ch, d, n);
            closed.push_back(temp);
        }
        return closed;
    }
    else {
        for (long long ch : inp) {
            long long temp = power(ch, e, n);
            closed.push_back(temp % n);
        }
        return closed;
    }

}