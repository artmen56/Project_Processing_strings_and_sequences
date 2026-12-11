#include "text.hpp"
#include <string>
#include <vector>

std::vector<std::string> splittingAStringIntoWords(const std::string& s) {
    std::vector<std::string> words;
    std::string word = "";
    for (std::size_t i = 0; i < s.size(); ++i) {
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
