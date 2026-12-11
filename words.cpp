#include "words.hpp"
#include "text.hpp"

#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> splitAndPrintWords(const std::string& inputText) {
    std::cout << "=======РАЗДЕЛЕНИЕ СТРОКИ НА СЛОВА=======" << '\n';
    std::vector<std::string> words = splittingAStringIntoWords(inputText);

    for (const auto& word : words) {
        std::cout << word << '\n';
    }
    std::cout << '\n';

    return words;
}


std::vector<std::string> printReverseWords(const std::vector<std::string>& words) {
    std::vector<std::string> reversedWords;
    for (std::size_t i = words.size(); i > 0; --i) {
        reversedWords.push_back(words[i - 1]);
    }

    return reversedWords;
}

std::vector<std::string> printSortedWordsBubble(std::vector<std::string> words) {
    int n = words.size();
    bool swapped;

    for (int i = 0; i < n - 1; ++i) {
        swapped = false;

        for (int j = 0; j < n - i - 1; ++j) {
            if (words[j] > words[j + 1]) {
                std::swap(words[j], words[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }

    return words;
}

std::vector<std::string> printWordsWithoutDigits(const std::vector<std::string>& words) {
    std::vector<std::string> wordsWithoutDigits;
    for (const auto& word : words) {
        bool hasDigit = false;
        for (const auto& c : word) {
            if (c >= '0' && c <= '9') {
                hasDigit = true;
                break;
            }
        }
        if (!hasDigit) {
            wordsWithoutDigits.push_back(word);
        }
    }

    return wordsWithoutDigits;
}

std::vector<std::string> printWordsWithIdenticalLetters(const std::vector<std::string>& words) {
    std::vector<std::string> wordsWithIdenticalLetters;
    for (const auto& word : words) {
        bool hasIdenticalLetters = false;
        for (std::size_t i = 0; i < word.size(); ++i) {
            for (std::size_t j = i + 1; j < word.size(); ++j) {
                if (word[i] >= 'a' && word[i] <= 'z' && word[i] == word[j]) {
                    hasIdenticalLetters = true;
                    break;
                }
            }

            if (hasIdenticalLetters) {
                break;
            }
        }
        if (hasIdenticalLetters) {
            wordsWithIdenticalLetters.push_back(word);
        }
    }

    return wordsWithIdenticalLetters;
}

std::vector<std::string> printWordsWithFirstLetter(const std::vector<std::string>& words) {
    std::vector<std::string> wordsWithFirstLetter;

    for (const auto& word : words) {
        std::size_t firstLetterIndex = 0;

        while (firstLetterIndex < word.size() && (word[firstLetterIndex] < 'a' || word[firstLetterIndex] > 'z')) {
            ++firstLetterIndex;
        }

        if (firstLetterIndex == word.size()) {
            continue;
        }

        const char firstLetter = word[firstLetterIndex];
        for (std::size_t i = firstLetterIndex + 1; i < word.size(); ++i) {
            if (word[i] == firstLetter) {
                wordsWithFirstLetter.push_back(word);
                break;
            }
        }
    }

    return wordsWithFirstLetter;
}

std::vector<std::vector<std::string>> printCombinedWords(const std::vector<std::string>& words) {
    std::vector<std::string> WordsWithOnlyLetters;
    std::vector<std::string> WordsWithOnlyDigits;
    std::vector<std::string> WordsWithLettersAndDigits;

    for (const auto& word : words) {
        bool hasLetter = false;
        bool hasDigit = false;
        for (const auto& c : word) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                hasLetter = true;
            } else if (c >= '0' && c <= '9') {
                hasDigit = true;
            }
        }

        if (hasLetter && !hasDigit) {
            WordsWithOnlyLetters.push_back(word);
        } else if (!hasLetter && hasDigit) {
            WordsWithOnlyDigits.push_back(word);
        } else if (hasLetter && hasDigit) {
            WordsWithLettersAndDigits.push_back(word);
        }
    }

    return {WordsWithOnlyLetters, WordsWithOnlyDigits, WordsWithLettersAndDigits};
}

std::vector<std::string> replaceLettersOnCapital(const std::vector<std::string>& words) {
    std::vector<std::string> wordsCopy = words;
    std::vector<std::string> wordsWithCapitalLetters;
    for (auto& word : wordsCopy) {
        for (std::size_t i = 0; i < word.size(); ++i) {
            if (word[i] >= 'A' && word[i] <= 'Z') {
                break;
            }

            if (word[i] >= 'a' && word[i] <= 'z') {
                word[i] = ('A' + (word[i] - 'a'));
                break;
            }
        }
        wordsWithCapitalLetters.push_back(word);
    }

    return wordsWithCapitalLetters;
}

std::vector<int> printLengthEveryWord(const std::vector<std::string>& words) {
    std::vector<int> arrWithWordLength;
    for (const auto& word : words) {
        arrWithWordLength.push_back(word.length());
    }
    return arrWithWordLength;
}

std::vector<std::string> removeCharactersFromWords(
    const std::vector<std::string>& words,
    const std::string& charactersToRemove) {
    std::vector<std::string> editedWords;

    for (const auto& word : words) {
        std::string editedWord;

        for (char c : word) {
            bool shouldRemove = false;

            for (char unwanted : charactersToRemove) {
                if (c == unwanted) {
                    shouldRemove = true;
                    break;
                }
            }

            if (!shouldRemove) {
                editedWord += c;
            }
        }

        editedWords.push_back(editedWord);
    }

    return editedWords;
}

std::vector<std::string> replaceDigitsWithLetters(const std::vector<std::string>& words) {
    std::vector<std::string> editedWords = words;
    const std::string digitLetters = "abcdefghi";

    for (auto& word : editedWords) {
        for (char& c : word) {
            if (c >= '1' && c <= '9') {
                c = digitLetters[c - '1'];
            }
        }
    }

    return editedWords;
}

std::vector<std::string> movingNumsInTheEnd(const std::vector<std::string>& words) {
    std::vector<std::string> editedWords;

    for (const auto& word : words) {
        std::string editedWord = "";
        std::string numsString = "";
        for (std::size_t i = 0; i < word.size(); ++i) {
            if (word[i] >= '0' && word[i] <= '9') {
                numsString += word[i];
            } else {
                editedWord += word[i];
            }
        }
        editedWord += numsString;
        editedWords.push_back(editedWord);
    }

    return editedWords;
}

void printWordsVertically(const std::vector<std::string>& words) {
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i > 0) {
            std::cout << '\n';
        }

        for (char c : words[i]) {
            std::cout << c << '\n';
        }
    }
}

void printWordsInColumns(const std::vector<std::string>& words) {
    const int threeColumnsThreshold = 10;
    const std::size_t columnCount = words.size() > threeColumnsThreshold ? 3 : 2;
    std::vector<std::size_t> columnWidths(columnCount, 0);

    for (std::size_t i = 0; i < words.size(); ++i) {
        const std::size_t column = i % columnCount;
        if (words[i].size() > columnWidths[column]) {
            columnWidths[column] = words[i].size();
        }
    }

    for (std::size_t i = 0; i < words.size(); ++i) {
        const std::size_t column = i % columnCount;

        if (column > 0) {
            std::cout << "  ";
        }

        for (std::size_t width = words[i].size(); width < columnWidths[column]; ++width) {
            std::cout << ' ';
        }
        std::cout << words[i];

        if (column + 1 == columnCount || i + 1 == words.size()) {
            std::cout << '\n';
        }
    }
}

std::vector<std::string> removeDuplicateWords(const std::vector<std::string>& words) {
    std::vector<std::string> uniqueWords;

    for (const auto& word : words) {
        bool alreadyAdded = false;

        for (const auto& savedWord : uniqueWords) {
            if (word.size() != savedWord.size()) {
                continue;
            }

            std::size_t i = 0;
            while (i < word.size() && word[i] == savedWord[i]) {
                ++i;
            }

            if (i == word.size()) {
                alreadyAdded = true;
                break;
            }
        }

        if (!alreadyAdded) {
            uniqueWords.push_back(word);
        }
    }

    return uniqueWords;
}

