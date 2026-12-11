#include "read.hpp"
#include <iostream>
#include <fstream>

bool readKeyboardText(std::string& inputText) {
    std::cout << "=======ВВОД С КЛАВИАТУРЫ=======" << '\n';
    std::cout << "Введите строку: ";

    if (!std::getline(std::cin, inputText)) {
        std::cerr << "Ошибка ввода. Пожалуйста, введите корректную строку." << '\n';
        return false;
    }

    std::cout << "Пользователь ввёл строку с клавиатуры: " << inputText << '\n';
    return true;
}

bool readFileText(std::string& inputText) {
    constexpr char inputFileName[] = "input.txt";

    std::cout << "=======ЧТЕНИЕ ИЗ ФАЙЛА=======" << '\n';
    std::ifstream file(inputFileName);

    if (!file) {
        std::cerr << "Ошибка открытия файла." << '\n';
        return false;
    }

    if (!std::getline(file, inputText)) {
        std::cerr << "Ошибка чтения из файла." << '\n';
        return false;
    }

    std::cout << "Строка из файла: " << inputText << '\n';
    return true;
}
