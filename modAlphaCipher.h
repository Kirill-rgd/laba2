/**
 * @file modAlphaCipher.h
 * @author Влазнев К.П.
 * @version 1.0
 * @date 02.12.2026
 * @brief Заголовочный файл модуля шифрования методом Гронсфельда
 * @details Реализует класс modAlphaCipher для шифрования и расшифрования
 *          русскоязычных сообщений методом Гронсфельда.
 *          Алфавит: АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ (32 буквы, без Ё).
 */

#pragma once
#include <string>
#include <vector>
#include <map>
#include "cipher_error.h"

/**
 * @brief Класс шифрования методом Гронсфельда
 * @details Ключ устанавливается в конструкторе.
 *          Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 *          Поддерживается только русский алфавит (32 буквы без Ё).
 *          Строчные буквы автоматически переводятся в прописные.
 *          Не-буквы в открытом тексте игнорируются.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит по порядку
    std::map<wchar_t, int> alphaNum; ///< Ассоциативный массив "номер по символу"
    std::vector<int> key; ///< Ключ в числовом виде

    /**
     * @brief Преобразование строки в целочисленный вектор
     * @param s Исходная строка
     * @return Вектор номеров символов в алфавите
     */
    std::vector<int> convert(const std::wstring& s);

    /**
     * @brief Преобразование целочисленного вектора в строку
     * @param v Вектор номеров символов
     * @return Строка символов алфавита
     */
    std::wstring convert(const std::vector<int>& v);

    /**
     * @brief Валидация ключа
     * @param s Исходный ключ
     * @return Валидный ключ в верхнем регистре
     * @throw cipher_error если ключ пустой или содержит недопустимые символы
     */
    std::wstring getValidKey(const std::wstring& s);

    /**
     * @brief Валидация открытого текста
     * @param s Исходный текст
     * @return Валидный текст (только прописные буквы)
     * @throw cipher_error если после фильтрации текст пуст
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /**
     * @brief Валидация шифротекста
     * @param s Исходный шифротекст
     * @return Валидный шифротекст
     * @throw cipher_error если текст пустой или содержит недопустимые символы
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    modAlphaCipher() = delete; ///< Конструктор по умолчанию запрещён

    /**
     * @brief Конструктор с установкой ключа
     * @param skey Ключ шифрования (строка русских букв)
     * @throw cipher_error если ключ пустой или содержит недопустимые символы
     */
    explicit modAlphaCipher(const std::wstring& skey);

    /**
     * @brief Зашифровывание открытого текста
     * @param open_text Открытый текст. Строчные символы автоматически
     *        преобразуются к прописным. Все не-буквы удаляются.
     * @return Зашифрованная строка
     * @throw cipher_error если после фильтрации текст пустой
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифровывание шифротекста
     * @param cipher_text Шифротекст. Должен состоять только из прописных русских букв.
     * @return Расшифрованная строка
     * @throw cipher_error если текст пустой или содержит недопустимые символы
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
