#include <vector>

using namespace std;

// Функция для быстрого возведения числа в степень по модулю
long long power(long long x, unsigned long long y, long long p) {
    long long res = 1;
    x = x % p;
    while (y > 0) {
        if (y % 2 == 1) {
            res = (res * x) % p;
        }
        y = y / 2;
        x = (x * x) % p;
    }
    return res;
}

// Функция для проверки простоты числа с помощью теста Миллера-Рабина
bool test_MR(long long d, long long n) {
    long long a = 2 + rand() % (n - 4); // a от 1 до N - 1
    long long x = power(a, d, n);

    if (x == 1 || x == n - 1) {
        return true;
    }

    while (d != n - 1) {
        x = (x * x) % n;
        d *= 2;

        if (x == 1) {
            return false;
        }
        if (x == n - 1) {
            return true;
        }
    }
    return false;
}

// Функция для проверки простоты числа с определенной вероятностью
bool is_prime_with_prob(long long n, int k) {
    if (n <= 1 || n == 4) return false;
    if (n <= 3) return true;

    long long d = n - 1;
    while (d % 2 == 0) {
        d /= 2;
    }

    for (int i = 0; i < k; i++) {
        if (!test_MR(d, n)) {
            return false;
        }
    }
    return true;
}

// Функция генерации простого числа при помощи функции проверки Миллера-Рабина
long long generate_prime(int bits) {
    bool is_prime;
    vector<short> bin;
    long long num;
    do {
        bin = {};
        num = 0;

        // Генерация бинарного bits-битного числа
        bin.push_back(1);
        for (int i = 1; i < bits - 1; i++) bin.push_back(rand() % 2);
        bin.push_back(1);

        // Перевод бинарного числа в десятичный вид
        for (int i = 0; i < bits; i++) num += bin[i] == 1 ? pow(2, i) : 0;

        // Проверка числа на простоту
        is_prime = is_prime_with_prob(num, 100);
    } while (!is_prime);
    return num;
}
