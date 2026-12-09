#include <iostream>
#include <string>
#include <vector>
#include <cstddef>

int main() {
    // Блок 1
    std::string s;
    std::getline(std::cin, s);
    std::cout << s << std::endl;

    // char saved = s[0];
    // s[0] = 'x';
    // std::cout << saved << std::endl;
    // std::cout << s << std::endl;

    // int spaces = 0;
    // for (std::size_t i = 0; i < s.length(); ++i) {
    //     if (s[i] == ' ') {
    //         ++spaces;
    //     }
    // }
    // std::cout << spaces << std::endl;

    // // Блок 2
    // // char c;
    // // std::cin >> c;

    // for (std::size_t i = 0; i < s.length(); ++i) {
    //     if (s[i] >= 'a' && s[i] <= 'z') {
    //         s[i] = static_cast<char>('A' + (s[i] - 'a'));
    //     }
    // }
    // std::cout << s << std::endl;

    // Блок 3
    std::vector<std::string> words;
    for (std::size_t i = 0; i < s.size(); ++i) {
        std::string word;
        while (s[i] != ' ' && i < s.size()) {
            word += s[i];
        }
        if (!word.empty()) {
            words.push_back(word);
        }
    }

    for (const auto& word : words) {
        std::cout << word << std::endl;
    }

    return 0;
}