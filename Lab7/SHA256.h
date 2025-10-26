#include <array>
#include <string>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <vector>

using namespace std;

// SHA-256 константы
const std::array<uint32_t, 64> K = { {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ce5, 0xbef9a3f7, 0xc67178f2
} };

// Вспомогательные функции
uint32_t ROTR(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32 - n));
}

uint32_t Sigma0(uint32_t x) {
    return ROTR(x, 2) ^ ROTR(x, 13) ^ ROTR(x, 22);
}

uint32_t Sigma1(uint32_t x) {
    return ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25);
}

uint32_t sigma0(uint32_t x) {
    return ROTR(x, 7) ^ ROTR(x, 18) ^ (x >> 3);
}

uint32_t sigma1(uint32_t x) {
    return ROTR(x, 17) ^ ROTR(x, 19) ^ (x >> 10);
}

// Паддинг для выравнивания входных данных
std::vector<uint8_t> pad(const std::string& input) {
    uint64_t bit_len = input.size() * 8;
    std::vector<uint8_t> data(input.begin(), input.end());
    data.push_back(0x80);

    while ((data.size() % 64) != 56) {
        data.push_back(0x00);
    }

    // Добавляем длину в битах в виде 64-битного числа
    for (int i = 7; i >= 0; i--) {
        data.push_back((bit_len >> (i * 8)) & 0xFF);
    }

    return data;
}

// Основная функция хеширования
std::array<uint32_t, 8> sha256(const std::vector<uint8_t>& data) {
    std::array<uint32_t, 8> H = { {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    } };

    std::vector<uint32_t> W(64);

    for (size_t i = 0; i < data.size(); i += 64) {
        for (int j = 0; j < 16; j++) {
            W[j] = (data[i + (j * 4)] << 24) |
                (data[i + (j * 4) + 1] << 16) |
                (data[i + (j * 4) + 2] << 8) |
                data[i + (j * 4) + 3];
        }

        for (int j = 16; j < 64; j++) {
            W[j] = sigma1(W[j - 2]) + W[j - 7] + sigma0(W[j - 15]) + W[j - 16];
        }

        uint32_t a = H[0], b = H[1], c = H[2], d = H[3], e = H[4], f = H[5], g = H[6], h = H[7];

        for (int j = 0; j < 64; j++) {
            uint32_t T1 = h + Sigma1(e) + ((e & f) ^ (~e & g)) + K[j] + W[j];
            uint32_t T2 = Sigma0(a) + ((a & b) ^ (a & c) ^ (b & c));
            h = g;
            g = f;
            f = e;
            e = d + T1;
            d = c;
            c = b;
            b = a;
            a = T2 + T1;
        }

        H[0] += a;
        H[1] += b;
        H[2] += c;
        H[3] += d;
        H[4] += e;
        H[5] += f;
        H[6] += g;
        H[7] += h;
    }

    return H;
}

// Преобразование в шестнадцатеричный формат
std::string to_hex(const std::array<uint32_t, 8>& hash) {
    std::stringstream ss;
    for (auto val : hash) {
        ss << std::setfill('0') << std::setw(8) << std::hex << val;
    }
    return ss.str();
}


std::string create_hash(string input) {
    std::vector<uint8_t> padded_data = pad(input);
    std::array<uint32_t, 8> hash = sha256(padded_data);
    return to_hex(hash);
}

