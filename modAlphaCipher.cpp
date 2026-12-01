/**
 * @file modAlphaCipher.cpp
 * @author Влазнев К.П.
 * @version 1.0
 * @date 02.12.2026
 * @brief Файл реализации класса modAlphaCipher (шифр Гронсфельда)
 */

#include "modAlphaCipher.h"
#include <cstddef>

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
 * @brief Конструктор с установкой ключа
 * @param skey Ключ шифрования (строка русских букв)
 * @throw cipher_error если ключ пустой или содержит недопустимые символы
 * @details Строит ассоциативный массив "символ-номер" и преобразует
 *          ключ в числовую форму
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (std::size_t i = 0; i < numAlpha.size(); ++i)
        alphaNum[numAlpha[i]] = static_cast<int>(i);
    key = convert(getValidKey(skey));
}

/**
 * @brief Валидация ключа
 * @param s Исходный ключ
 * @return Валидный ключ в верхнем регистре
 * @throw cipher_error если ключ пустой или содержит недопустимые символы
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Empty key");
    std::wstring tmp;
    for (wchar_t ch : s) {
        wchar_t c = upperRussian(ch);
        if (numAlpha.find(c) == std::wstring::npos)
            throw cipher_error("Invalid key: unknown symbol");
        tmp.push_back(c);
    }
    return tmp;
}

/**
 * @brief Валидация открытого текста
 * @param s Исходный текст
 * @return Валидный текст (только прописные буквы)
 * @throw cipher_error если после фильтрации текст пуст
 * @details Строчные буквы переводятся в прописные, не-буквы удаляются
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (wchar_t ch : s) {
        wchar_t c = upperRussian(ch);
        if (numAlpha.find(c) != std::wstring::npos) tmp.push_back(c);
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
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Empty cipher text");
    for (wchar_t c : s)
        if (numAlpha.find(c) == std::wstring::npos)
            throw cipher_error("Invalid cipher text: unknown symbol");
    return s;
}

/**
 * @brief Зашифровывание открытого текста
 * @param open_text Открытый текст
 * @return Зашифрованная строка
 * @throw cipher_error если после фильтрации текст пустой
 * @details Каждый символ сдвигается на величину, определяемую
 *          соответствующим символом ключа, по модулю размера алфавита
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    const int mod = static_cast<int>(numAlpha.size());
    for (std::size_t i = 0; i < work.size(); ++i)
        work[i] = (work[i] + key[i % key.size()]) % mod;
    return convert(work);
}

/**
 * @brief Расшифровывание шифротекста
 * @param cipher_text Шифротекст
 * @return Расшифрованная строка
 * @throw cipher_error если текст пустой или содержит недопустимые символы
 * @details Каждый символ сдвигается назад на величину, определяемую
 *          соответствующим символом ключа, по модулю размера алфавита
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    const int mod = static_cast<int>(numAlpha.size());
    for (std::size_t i = 0; i < work.size(); ++i)
        work[i] = (work[i] + mod - key[i % key.size()]) % mod;
    return convert(work);
}

/**
 * @brief Преобразование строки в целочисленный вектор
 * @param s Исходная строка
 * @return Вектор номеров символов в алфавите
 */
inline std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (wchar_t c : s) result.push_back(alphaNum.at(c));
    return result;
}

/**
 * @brief Преобразование целочисленного вектора в строку
 * @param v Вектор номеров символов
 * @return Строка символов алфавита
 */
inline std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (int i : v) result.push_back(numAlpha.at(static_cast<std::size_t>(i)));
    return result;
}
