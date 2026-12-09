#include <iostream>
#include <string>
#include <vector>
#include <cstddef>
#include <fstream>
#include <limits>

std::vector<std::string> splittingAStringIntoWords(const std::string& s) {
    std::vector<std::string> words;
    std::string word = "";
    for (std::size_t i = 0; i < s.size(); ++i){
        if (s[i] != ' ' && s[i] != '.') {
            word += s[i];
        } else {
            if (!word.empty()) {
                words.push_back(word);
                word = "";
            }
        }
    }
    if (!word.empty()) {
        words.push_back(word);
    }
    return words;
}

std::string deleteExtraSpaces(const std::string& s) {
    std::string editedString = "";
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == ' ') {

            if (editedString.size() == 0 || i + 1 == s.size()) {
                continue;
            }

            if (s[i + 1] == ' ' || s[i + 1] == '.') {
                continue;
            }
        }

        editedString += s[i];
    }
    
    return editedString;
}

std::string deleteRepeatedPunctuation(const std::string& s) {
    std::string editedString;
    bool hasEllipsis = false;
    bool hasDot = false;

    for (std::size_t i = 0; i < s.size(); ++i) {
        char c = s[i];

        if (c == '.' || c == ',' || c == '!' ||
            c == '?' || c == ';' || c == ':') {
            if (c == '.') {
                hasDot = true;
                if (i >= 2 && s[i - 1] == '.' && s[i - 2] == '.') {
                    hasEllipsis = true;
                }
            }

            if (i + 1 < s.size()) {
                char next = s[i + 1];
                if (next == '.' || next == ',' || next == '!' ||
                    next == '?' || next == ';' || next == ':') {
                    continue;
                }
            }
        }

        if (hasEllipsis) {
            editedString += "...";
        } else if (hasDot) {
            editedString += '.';
        } else {
            editedString += c;
        }

        hasEllipsis = false;
        hasDot = false;
    }

    return editedString;
}
std::string registerCorrection(const std::string& s) {
    std::string editedString;
    bool atWordStart = true;
    bool changeCase = false;

    for (std::size_t i = 0; i < s.size(); ++i) {
        char c = s[i];

        if (c == ' ' || c == '.' || c == ',' || c == '!' ||
            c == '?' || c == ';' || c == ':') {
            atWordStart = true;
        } else if (atWordStart) {
            changeCase = c >= 'a' && c <= 'z';
            if (changeCase) {
                c = static_cast<char>('A' + (c - 'a'));
            }
            atWordStart = false;
        } else if (changeCase && c >= 'A' && c <= 'Z') {
            c = static_cast<char>('a' + (c - 'A'));
        }

        editedString += c;
    }

    return editedString;
}

int main() {
    std::string inputText;
    int choice;
    std::cout << "~~~~~~Выберите способ ввода строки:~~~~~~" << '\n';
    std::cout << "1. Ввод с клавиатуры" << '\n';
    std::cout << "2. Чтение из файла" << '\n';
    std::cout << "Введите номер способа (1 или 2): ";
    if (!(std::cin >> choice)) {
        std::cerr << "Некорректный выбор. Введите число 1 или 2.\n";
        return 1;
    }
    switch (choice) {
        case 1: {
            std::cout << "=======ВВОД С КЛАВИАТУРЫ=======" << '\n';
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введите строку: ";
            if (!(std::getline(std::cin, inputText))) {
                std::cerr << "Ошибка ввода. Пожалуйста, введите корректную строку." << std::endl;
                return 1;
            }
            std::cout << "Пользователь ввёл строку с клавиатуры: " << inputText << '\n';
            break;
        }
        case 2: {
            std::cout << "=======ЧТЕНИЕ ИЗ ФАЙЛА=======" << '\n';
            std::ifstream file("input.txt");
            if (!file) {
                std::cerr << "Ошибка открытия файла." << std::endl;
                return 1;
            }
            if (!(std::getline(file, inputText))) {
                std::cerr << "Ошибка чтения из файла." << std::endl;
                return 1;
            }
            std::cout << "Строка из файла: " << inputText << '\n';
            break;
        }
        default:
            std::cout << "Некорректный выбор. Пожалуйста, выберите 1 или 2." << '\n';
            return 1;
    }
    std::cout << "=======РАЗДЕЛЕНИЕ СТРОКИ НА СЛОВА=======" << '\n';
    std::vector<std::string> words;
    words = splittingAStringIntoWords(inputText);
    for (const auto& word : words) {
        std::cout << word << std::endl;
    }

    std::cout << "=======РЕДАКТИРОВАНИЕ СТРОКИ=======" << '\n';

    std::cout << "=======Удаление повторяющихся знаков препинания=======" << '\n';
    std::string withoutRepeatedPunctuation = deleteRepeatedPunctuation(inputText);
    std::cout << "Строка после удаления повторяющихся знаков препинания: "
            << withoutRepeatedPunctuation << '\n';

    std::cout << "=======Удаление лишних пробелов=======" << '\n';
    std::string withoutExtraSpaces = deleteExtraSpaces(withoutRepeatedPunctuation);
    std::cout << "Строка после удаления лишних пробелов: "
            << withoutExtraSpaces << '\n';

    std::cout << "=======Коррекция регистра=======" << '\n';
    std::string editedText = registerCorrection(withoutExtraSpaces);
    std::cout << "Строка после коррекции регистра: " << editedText << '\n';
    return 0;
}
