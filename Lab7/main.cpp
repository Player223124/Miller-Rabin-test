#include "SHA256.h"
#include "Bin.h"
#include "RSA.h"
#include "Fstr.h"
#include <format>

using namespace std;

int main() {
    // Настройка компилятора
    setlocale(LC_ALL, "RU");
    srand(time(0));

    // Настройка алгоритма
    int bits = 15; // Кол-во битов
    while (true) {
        short user; // Выбор пользователя
        cout << "0. Генерация ЭЦП файла.\n1. Сравнение ЭЦП.\nВвод: ";
        cin >> user;
        cout << endl;

        if (!user){ // Режим генерации ЭЦП
            // Чтение файла
            cout << "Чтение файла..." << endl;
            string input = read_file_str("message.txt"); // Содержимое файла

            // Генерация хэша SHA256
            cout << "Генерация хэша..." << endl;
            string hex_hash = create_hash(input); // Хэш
            cout << "Хэш: " << hex_hash << endl;
            // cout << "SHA-256 hash: " << hex_hash << std::endl;

            // Перевод хэша в вектор десятичных чисел
            vector<long long> message = hex_to_dec(hex_hash); // Десятичный хэш

            // Генерация ключей RSA
            cout << "Создание ЭЦП..." << endl;
            long long e, d, n;
            tie(e, d, n) = key_gen(bits);
            // В пределах лабораторной работы: (e, n) - ОК. (d, n) - ЗК.
            cout << format("Открытый ключ: ({}, {})\nЗакрытый ключ: ({}, {})", e, n, d, n) << endl;

            // Шифрование хэша
            vector<long long> sign_vec; // Вектор электронной подписи
            string dec_sign = "";

            for (long long ch : message) {
                long long num = power(ch, d, n);
                sign_vec.push_back(num);
                dec_sign += to_string(num) + " ";
            }

            // Вывод ЭЦП в файл
            string sign = dec_to_hex(sign_vec); // Электронная подпись
            cout << "Десятичный вид ЭЦП: " << dec_sign << endl;
            cout << "ЭЦП файла ./message.txt сохранена в ./EDS.txt\n" << endl;
            write_file(sign, "EDS.txt");  
            write_file(dec_sign, "DEDS.txt");
        }
        else {
            // Чтение файла
            cout << "Чтение файла..." << endl;
            string input = read_file_str("message.txt"); // Содержимое файла

            // Генерация хэша SHA256
            cout << "Генерация хэша..." << endl;
            string hex_hash = create_hash(input); // Хэш
            cout << "Вычисленный хэш: " << hex_hash << endl;
            // cout << "SHA-256 hash: " << hex_hash << std::endl;

            // Чтение файла с подписью
            string sign = read_file_str("DEDS.txt");
            cout << "ЭЦП: " << sign << endl;
            vector<long long> message;
            string temp = "";
            for (char ch : sign) {
                if (ch != ' ') temp += ch;
                else {
                    message.push_back(stoll(temp));
                    temp = "";
                }
            }
            

            long long e, n;
            cout << "Введите открытый ключ: ";
            cin >> e >> n;
            
            // Проверка хэша
            vector<long long> sign_vec; // Вектор электронной подписи

            for (long long ch : message) {
                long long num = power(ch, e, n);
                sign_vec.push_back(num);
            }

            // Перевод десятичного хэша в хекс
            string hash_check = dec_to_hex(sign_vec); // Электронная подпись

            cout << "Результат проверки: " << hash_check << endl;

            if (hex_hash == hash_check) cout << "Вычисленный хэш и результат проверки совпадают.\n" << endl;
            else cout << "Вычисленный хэш и результат проверки не совпадают.\n" << endl;
        }
    }
    
    return 0;
}