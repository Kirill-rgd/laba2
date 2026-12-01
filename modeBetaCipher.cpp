/**
 * @file modeBetaCipher.cpp
 * @author Влазнев К.П.
 * @version 1.0
 * @date 02.12.2026
 * @brief Файл реализации класса modeBetaCipher (шифр маршрутной перестановки)
 */

#include "modeBetaCipher.h"
#include <vector>
#include <cstddef>
#include <cwctype>

namespace {
    /**
     * @brief Преобразует русский символ в верхний регистр
     * @param c Исходный символ
     * @return Символ в верхнем регистре
     */
    wchar_t upperRussian(wchar_t c) {
        if (c >= L'а' && c <= L'я')
            return static_cast<wchar_t>(c - L'а' + L'А');
        if (c == L'ё')
            return L'Ё';
        return c;
    }
}

/**
 * @brief Конструктор с установкой ключа (количества столбцов)
 * @param key Количество столбцов таблицы (2 <= key <= 10000)
 * @throw cipher_error если key < 2 или key > 10000
 */
modeBetaCipher::modeBetaCipher(unsigned key) {
    if (key < 2) throw cipher_error("Invalid key: columns count must be >= 2");
    if (key > MAX_COLUMNS) throw cipher_error("Key is too large");
    cols = key;
}

/**
 * @brief Валидация открытого текста
 * @param s Исходный текст
 * @return Валидный текст (только прописные русские буквы и пробелы)
 * @throw cipher_error если после фильтрации текст пуст
 */
std::wstring modeBetaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (wchar_t ch : s) {
        wchar_t c = upperRussian(ch);
        if ((c >= L'А' && c <= L'Я' && c != L'Ё') || c == L' ') tmp.push_back(c);
    }
    if (tmp.empty()) throw cipher_error("Empty open text");
    return tmp;
}

/**
 * @brief Валидация шифротекста
 * @param s Исходный шифротекст
 * @return Валидный шифротекст
 * @throw cipher_error если текст пустой или содержит недопустимые символы
 */
std::wstring modeBetaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Empty cipher text");
    for (wchar_t c : s)
        if ((c < L'А' || c > L'Я' || c == L'Ё') && c != L' ')
            throw cipher_error("Invalid cipher text: unknown symbol");
    return s;
}

/**
 * @brief Зашифровывание текста методом маршрутной перестановки
 * @param text Открытый текст
 * @return Зашифрованная строка
 * @throw cipher_error если текст пустой, содержит непечатные символы,
 *        или количество столбцов больше длины текста
 * @details Текст записывается в таблицу по строкам слева направо,
 *          шифртекст считывается по столбцам справа налево сверху вниз
 */
std::wstring modeBetaCipher::encrypt(const std::wstring& text) {
    if (text.empty()) throw cipher_error("Empty text");
    if (cols > text.length()) throw cipher_error("Useless transposition");
    for (wchar_t ch : text)
        if (!std::iswprint(static_cast<wint_t>(ch)))
            throw cipher_error("Non-printable character detected");

    const std::wstring open = getValidOpenText(text);
    const std::size_t n = open.size();
    const std::size_t rows = (n + cols - 1) / cols;

    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, L'_'));
    std::size_t k = 0;
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (k < n) table[r][c] = open[k++];

    std::wstring result;
    result.reserve(n);
    for (std::size_t c = cols; c > 0; --c)
        for (std::size_t r = 0; r < rows; ++r)
            if (table[r][c - 1] != L'_') result.push_back(table[r][c - 1]);
    return result;
}

/**
 * @brief Расшифровывание шифротекста методом маршрутной перестановки
 * @param text Шифротекст
 * @return Расшифрованная строка
 * @throw cipher_error если текст пустой, содержит непечатные символы,
 *        или количество столбцов больше длины текста
 * @details Таблица заполняется по столбцам справа налево сверху вниз,
 *          открытый текст читается по строкам слева направо
 */
std::wstring modeBetaCipher::decrypt(const std::wstring& text) {
    if (text.empty()) throw cipher_error("Empty text");
    if (cols > text.length()) throw cipher_error("Useless transposition");
    for (wchar_t ch : text)
        if (!std::iswprint(static_cast<wint_t>(ch)))
            throw cipher_error("Non-printable character detected");

    const std::wstring cipher = getValidCipherText(text);
    const std::size_t n = cipher.size();
    const std::size_t rows = (n + cols - 1) / cols;
    const std::size_t rest = n % cols;
    const std::size_t fullColumns = (rest == 0) ? cols : rest;

    std::vector<std::size_t> height(cols);
    for (std::size_t c = 0; c < cols; ++c)
        height[c] = (c < fullColumns) ? rows : rows - 1;

    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, L'_'));
    std::size_t k = 0;
    for (std::size_t c = cols; c > 0; --c)
        for (std::size_t r = 0; r < height[c - 1]; ++r)
            table[r][c - 1] = cipher[k++];

    std::wstring result;
    result.reserve(n);
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (table[r][c] != L'_') result.push_back(table[r][c]);
    return result;
}
