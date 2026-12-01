/**
 * @file cipher_error.h
 * @author Влазнев К.П.
 * @version 1.0
 * @date 02.12.2026
 * @brief Заголовочный файл класса исключения для модулей шифрования
 * @details Определяет класс cipher_error, производный от std::invalid_argument.
 *          Используется для сигнализации об ошибках в модулях шифрования.
 */

#pragma once
#include <stdexcept>
#include <string>

/**
 * @brief Класс исключения для ошибок шифрования
 * @details Наследуется от std::invalid_argument.
 *          Возбуждается при некорректных входных данных в модулях шифрования:
 *          пустой ключ, недопустимые символы, пустой текст и т.д.
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор с сообщением об ошибке (std::string)
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg)
        : std::invalid_argument(what_arg) {}

    /**
     * @brief Конструктор с сообщением об ошибке (C-строка)
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg)
        : std::invalid_argument(what_arg) {}
};
