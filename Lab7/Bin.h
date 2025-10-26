#include <string>
#include <bitset>
#include <vector>

using namespace std;

// Перевод символа в бинарную строку
string char_to_binary(const char& ch) {
    return bitset<8>(ch).to_string();;
}

// Перевод бинарной строки в символьную строку
string binary_to_string(const string& binary) {
    string text;
    for (size_t i = 0; i < binary.length(); i += 8) {
        bitset<8> bits(binary.substr(i, 8));
        text += char(bits.to_ulong());
    }
    return text;
}

// Перевод бинарной строки в десятичное число
long long binary_to_decimal(const string& binary) {
    long long decimal = 0;
    long long power = 0;
    for (int i = binary.length() - 1; i >= 0; --i) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        ++power;
    }
    return decimal;
}

// Перевод десятичного числа в бинарную строку
string decimal_to_binary(long long decimal) {
    string binary;

    // Обработка случая нуля
    if (decimal == 0) {
        binary = "00000000";
        return binary;
    }

    // Преобразование в бинарную строку
    while (decimal > 0) {
        // Получение остатка от деления на 2
        int remainder = decimal % 2;
        // Преобразование остатка в символ ('0' или '1') и добавление его к строке
        binary = std::to_string(remainder) + binary;
        // Деление на 2
        decimal /= 2;
    }

    return binary;
}

// Перевод символа в десятичное число
long long char_to_int(const char& ch) {
    string bin = char_to_binary(ch);
    return binary_to_decimal(bin);
}

// Перевод десятичного числа в символ
string int_to_char(const long long& dec) {
    return binary_to_string(decimal_to_binary(dec));
}

// Перевод символьной строки в вектор десятичных чисел 
vector<long long> message_to_dec(const string& str) {
    vector<long long> message;
    for (char ch : str) message.push_back(char_to_int(ch));
    return message;
}

// Перевод вектора десятичных чисел в символьную строку
string message_to_str(const vector<long long> mes) {
    string message = "";
    for (long long ch : mes) message += int_to_char(ch);
    return message;
}

// Функция для преобразования строки с шестнадцатиричными символами в массив десятичных чисел
vector<long long> hex_to_dec(const string& hexString) {
    vector<long long> decimalArray;
    // Проходим по каждому символу в строке
    for (char c : hexString) {
        // Преобразуем шестнадцатиричный символ в десятичное значение
        string hexChar(1, c); // создаем строку из одного символа
        long long decimalValue = stoll(hexChar, nullptr, 16); // преобразуем в long long
        decimalArray.push_back(decimalValue); // добавляем в массив
    }
    return decimalArray; // возвращаем массив десятичных значений
}

// Функция для преобразования вектора десятичных чисел в строку с шестнадцатиричными символами
string dec_to_hex(const vector<long long>& decimalArray) {
    stringstream hexStringStream; // создаем stringstream для накопления строки

    // Проходим по каждому десятичному числу в массиве
    for (long long decimalValue : decimalArray) {
        hexStringStream << hex << decimalValue; // добавляем в поток шестнадцатеричное представление
    }

    return hexStringStream.str(); // возвращаем полученную строку
}