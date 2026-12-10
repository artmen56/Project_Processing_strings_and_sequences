#include <iostream>
#include <string>
#include <vector>
#include <cstddef>
#include <fstream>
#include <limits>
#include <chrono>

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
    const std::size_t columnCount = words.size() > 10 ? 3 : 2;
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

std::vector<int> linearSearchSub(const std::string& S, const std::string& P) {
    std::vector<int> results;
    int n = S.length();
    int m = P.length();

    for (int i = 0; i <= n - m; ++i) {
        int j;
        for (j = 0; j < m; ++j) {
            if (S[i + j] != P[j]) {
                break;
            }
        }

        if (j == m) {
            results.push_back(i);
        }
    }
    return results;
}

std::vector<int> computeLPSArray(const std::string& pat) {
    int m = pat.size();
    std::vector<int> lps(m, 0);
    int len = 0;
    int i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

std::vector<int> KMPSearch(const std::string& txt, const std::string& pat) {
    if (pat.empty()) {
        return {};
    }

    std::vector<int> results;

    int n = txt.size();
    int m = pat.size();

    std::vector<int> lps = computeLPSArray(pat);

    int i = 0;
    int j = 0;

    while (i < n) {
        if (pat[j] == txt[i]) {
            i++;
            j++;
        }

        if (j == m) {
            results.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && pat[j] != txt[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    return results;
}

std::vector<int> buildBadCharTable(const std::string& pattern) {
    std::vector<int> badChar(256, -1);
    for (int i = 0; i < pattern.size(); i++) {
        badChar[(unsigned char)pattern[i]] = i;
    }
    return badChar;
}

std::vector<int> boyerMooreSearch(const std::string& text, const std::string& pattern) {
    std::vector<int> results;

    int n = text.size();
    int m = pattern.size();

    if (m == 0) {
        std::cout << "Шаблон пустой." << '\n';
        return {};
    }

    std::vector<int> badChar = buildBadCharTable(pattern);

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;

        while (j >= 0 && pattern[j] == text[s + j]) {
            j--;
        }

        if (j < 0) {
            results.push_back(s);
            s += (s + m < n) ? m - badChar[(unsigned char)text[s + m]] : 1;
        } else {
            int shift = std::max(1, j - badChar[(unsigned char)text[s + j]]);
            s += shift;
        }
    }

    return results;
}

void checkSearchTest(const std::string& text, const std::string& pattern,
                     const std::vector<int>& expectedPositions) {
    using std::chrono::duration_cast;
    using std::chrono::nanoseconds;
    using std::chrono::steady_clock;

    const int runs = text.size() <= 1000 ? 1000 : 20;

    std::vector<int> linearPositions;
    std::vector<int> kmpPositions;
    std::vector<int> boyerMoorePositions;

    const auto linearStart = steady_clock::now();
    for (int i = 0; i < runs; ++i) {
        linearPositions = linearSearchSub(text, pattern);
    }
    const auto linearFinish = steady_clock::now();
    const auto linearNs =
        duration_cast<nanoseconds>(linearFinish - linearStart).count();

    const auto kmpStart = steady_clock::now();
    for (int i = 0; i < runs; ++i) {
        kmpPositions = KMPSearch(text, pattern);
    }
    const auto kmpFinish = steady_clock::now();
    const auto kmpNs =
        duration_cast<nanoseconds>(kmpFinish - kmpStart).count();

    const auto boyerMooreStart = steady_clock::now();
    for (int i = 0; i < runs; ++i) {
        boyerMoorePositions = boyerMooreSearch(text, pattern);
    }
    const auto boyerMooreFinish = steady_clock::now();
    const auto boyerMooreNs =
        duration_cast<nanoseconds>(boyerMooreFinish - boyerMooreStart).count();

    std::cout << "Длина текста: " << text.size() << '\n';
    std::cout << "Длина шаблона: " << pattern.size() << '\n';
    std::cout << "Прогонов на алгоритм: " << runs << '\n';

    std::cout << "Линейный поиск | среднее время: "
              << static_cast<double>(linearNs) / runs << " нс\n";
    std::cout << "КМП | среднее время: "
              << static_cast<double>(kmpNs) / runs << " нс\n";
    std::cout << "Бойер-Мур | среднее время: "
              << static_cast<double>(boyerMooreNs) / runs << " нс\n";

    if (linearPositions == expectedPositions &&
        kmpPositions == expectedPositions &&
        boyerMoorePositions == expectedPositions) {
        std::cout << "Тест для алгоритмов поиска пройден" << '\n';
    } else {
        std::cout << "Тест для алгоритмов поиска не пройден" << '\n';
    }
    std::cout << '\n';
}

void runSearchTests() {
    const std::string pattern5 = "abcde";
    const std::string text1000 =
        std::string(120, 'x') + pattern5 + std::string(875, 'x');
    checkSearchTest(text1000, pattern5, {120});

    const std::string pattern10 = "abcdefghij";
    const std::string text10000 =
        pattern10 + std::string(9980, 'x') + pattern10;
    checkSearchTest(text10000, pattern10, {0, 9990});

    const std::string pattern20 = "abcdefghijklmnopqrst";
    const std::string text100000 = std::string(99980, 'x') + pattern20;
    checkSearchTest(text100000, pattern20, {99980});

    const std::string textWithoutMatch(100000, 'a');
    const std::string patternWithoutMatch = std::string(19, 'a') + 'b';
    checkSearchTest(textWithoutMatch, patternWithoutMatch, {});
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

void printMenu() {
    std::cout << "======МЕНЮ ПРОГРАММЫ======" << '\n';
    std::cout << "1. Ввод с клавиатуры" << '\n';
    std::cout << "2. Чтение из файла" << '\n';
    std::cout << "3. Разбиение на слова" << '\n';
    std::cout << "4. Редактирование входного текста" << '\n';
    std::cout << "5. Выборка слов" << '\n';
    std::cout << "6. Преобразование слов" << '\n';
    std::cout << "7. Реализация трех алгоритмов поиска" << '\n';
    std::cout << "8. Сравнение алгоритмов поиска" << '\n';
    std::cout << "9. Удаление дубликатов слов" << '\n';
    std::cout << "0. Выход из программы" << '\n';

    std::cout << "Введите номер реализации из меню программы: ";
}

int main() {
    std::string inputText;
    std::vector<std::string> words;
    bool wordsAreReady = false;
    int choiceMenu;

    do {
        printMenu();

        if (!(std::cin >> choiceMenu)) {
            std::cerr << "Ожидалось целое число" << '\n';
            return 0;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choiceMenu >= 3 && choiceMenu <= 9 && inputText.empty()) {
            std::cout << "Сначала введите непустую строку через пункт 1 или 2." << '\n';
            continue;
        }

        if ((choiceMenu == 5 || choiceMenu == 6) && !wordsAreReady) {
            words = splittingAStringIntoWords(inputText);
            wordsAreReady = true;
        }

        switch (choiceMenu) {
            case 1: {
                std::cout << "=======ВВОД С КЛАВИАТУРЫ=======" << '\n';
                std::cout << "Введите строку: ";
                if (!std::getline(std::cin, inputText)) {
                    std::cerr << "Ошибка ввода. Пожалуйста, введите корректную строку." << '\n';
                    return 1;
                }
                wordsAreReady = false;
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
                if (!std::getline(file, inputText)) {
                    std::cerr << "Ошибка чтения из файла." << std::endl;
                    return 1;
                }
                wordsAreReady = false;
                std::cout << "Строка из файла: " << inputText << '\n';
                break;
            }

            case 3: {
                std::cout << "=======РАЗДЕЛЕНИЕ СТРОКИ НА СЛОВА=======" << '\n';
                words = splittingAStringIntoWords(inputText);
                wordsAreReady = true;

                for (const auto& word : words) {
                    std::cout << word << std::endl;
                }

                std::cout << '\n';
                break;
            }

            case 4: {
                std::cout << "=======РЕДАКТИРОВАНИЕ СТРОКИ=======" << '\n';

                std::cout << "=======Удаление повторяющихся знаков препинания=======" << '\n';
                std::string withoutRepeatedPunctuation = deleteRepeatedPunctuation(inputText);
                std::cout << "Строка после удаления повторяющихся знаков препинания: "
                          << withoutRepeatedPunctuation << '\n';

                std::cout << '\n';

                std::cout << "=======Удаление лишних пробелов=======" << '\n';
                std::string withoutExtraSpaces = deleteExtraSpaces(withoutRepeatedPunctuation);
                std::cout << "Строка после удаления лишних пробелов: "
                          << withoutExtraSpaces << '\n';

                std::cout << '\n';

                std::cout << "=======Коррекция регистра=======" << '\n';
                std::string editedText = registerCorrection(withoutExtraSpaces);
                std::cout << "Строка после коррекции регистра: " << editedText << '\n';

                std::cout << '\n';
                break;
            }

            case 5: {
                std::cout << "=======ВЫБОРКА СЛОВ=======" << '\n';
                std::cout << "=======Вывод слов последовательности в обратном порядке=======" << '\n';
                std::vector<std::string> reversedWords = printReverseWords(words);
                for (const auto& word : reversedWords) {
                    std::cout << word << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вывод слов без цифр=======" << '\n';
                std::vector<std::string> wordsWithoutDigits = printWordsWithoutDigits(words);
                if (!wordsWithoutDigits.empty()) {
                    for (const auto& word : wordsWithoutDigits) {
                        std::cout << word << '\n';
                    }
                } else {
                    std::cout << "В строке слов без цифр не обнаружено" << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вывод слов с одинаковыми буквами=======" << '\n';
                std::vector<std::string> wordsWithIdenticalLetters = printWordsWithIdenticalLetters(words);
                if (!wordsWithIdenticalLetters.empty()) {
                    for (const auto& word : wordsWithIdenticalLetters) {
                        std::cout << word << '\n';
                    }
                } else {
                    std::cout << "В строке слов с одинаковыми буквами не обнаружено" << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вывод слов, в которых первая буква встречается более одного раза=======" << '\n';
                std::vector<std::string> wordsWithFirstLetter = printWordsWithFirstLetter(words);
                if (!wordsWithFirstLetter.empty()) {
                    for (const auto& word : wordsWithFirstLetter) {
                        std::cout << word << '\n';
                    }
                } else {
                    std::cout << "В строке не обнаружено слов, в которых первая буква встречается более одного раза" << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вывод слов, состоящих только из букв, только из цифр и из букв и цифр=======" << '\n';
                std::vector<std::vector<std::string>> combinedWords = printCombinedWords(words);
                std::cout << "Слова, состоящие только из букв:" << '\n';
                if (!combinedWords[0].empty()) {
                    for (const auto& word : combinedWords[0]) {
                        std::cout << word << '\n';
                    }
                } else {
                    std::cout << "В строке не обнаружено слов, которые состоят только из букв" << '\n';
                }

                std::cout << '\n';

                std::cout << "Слова, состоящие только из цифр:" << '\n';
                if (!combinedWords[1].empty()) {
                    for (const auto& word : combinedWords[1]) {
                        std::cout << word << '\n';
                    }
                } else {
                    std::cout << "В строке не обнаружено слов, которые состоят только из цифр" << '\n';
                }

                std::cout << '\n';

                std::cout << "Слова, состоящие из букв и цифр:" << '\n';
                if (!combinedWords[2].empty()) {
                    for (const auto& word : combinedWords[2]) {
                        std::cout << word << '\n';
                    }
                } else {
                    std::cout << "В строке не обнаружено слов, которые состоят из букв и цифр" << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вывод слов в алфавитном порядке=======" << '\n';
                std::vector<std::string> sortedWords = printSortedWordsBubble(words);
                for (const auto& word : sortedWords) {
                    std::cout << word << '\n';
                }

                std::cout << '\n';
                break;
            }

            case 6: {
                std::cout << "=======ПРЕОБРАЗОВАНИЕ СЛОВ=======" << '\n';
                std::cout << "=======Замена во всех словах первой буквы на соответсвующую прописную" << '\n';
                std::vector<std::string> replaceLetOnCapitalWords = replaceLettersOnCapital(words);
                for (const auto& word : replaceLetOnCapitalWords) {
                    std::cout << word << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вывод количества символов в каждом слове исходной последовательности=======" << '\n';
                std::vector<int> arrWithWordsLength = printLengthEveryWord(words);

                for (std::size_t i = 0; i < words.size(); ++i) {
                    std::cout << "Длина слова " << words[i]
                              << " составляет " << arrWithWordsLength[i] << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Удаление из всех слов заданный пользователем набор букв и (или) цифр=======" << '\n';
                std::cout << "Введите буквы и цифры, которые нужно удалить: ";
                std::string charactersToRemove;
                if (!std::getline(std::cin, charactersToRemove)) {
                    std::cerr << "Не удалось прочитать символы для удаления." << '\n';
                    return 1;
                }

                std::vector<std::string> editedWords =
                    removeCharactersFromWords(words, charactersToRemove);
                std::cout << "Слова после удаления символов:" << '\n';
                for (const auto& word : editedWords) {
                    std::cout << word << '\n';
                }

                std::cout << "=======Замена во всех словах цифр на буквы латинского алфавита=======" << '\n';
                std::vector<std::string> wordsWithDigitsReplaced = replaceDigitsWithLetters(words);
                for (const auto& word : wordsWithDigitsReplaced) {
                    std::cout << word << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Перемещение цифр в конец слов=======" << '\n';
                std::vector<std::string> wordsWithDigitsAtEnd = movingNumsInTheEnd(words);
                for (const auto& word : wordsWithDigitsAtEnd) {
                    std::cout << word << '\n';
                }

                std::cout << '\n';

                std::cout << "=======Вертикальный вывод исходных слов=======" << '\n';
                std::vector<std::string> originalWords = words;
                printWordsVertically(originalWords);

                std::cout << '\n';

                std::cout << "=======Вывод слов по колонкам=======" << '\n';
                printWordsInColumns(originalWords);

                std::cout << '\n';
                break;
            }

            case 7: {
                std::cout << "=======РЕАЛИЗАЦИЯ ТРЁХ АЛГОРИТМОВ ПОИСКА=======" << '\n';
                std::cout << "Введите подстроку для поиска: ";
                std::string pattern;

                if (!std::getline(std::cin, pattern)) {
                    std::cerr << "Не удалось прочитать образец.\n";
                    return 1;
                }
                if (pattern.empty()) {
                    std::cerr << "Образец не должен быть пустым.\n";
                    return 1;
                }

                std::cout << '\n';

                std::cout << "=======Линейный поиск подстроки=======" << '\n';
                std::vector<int> arrIndexLinSearch = linearSearchSub(inputText, pattern);
                std::cout << "Подстрока найдена на позициях:" << '\n';
                if (!arrIndexLinSearch.empty()) {
                    for (int pos : arrIndexLinSearch) {
                        std::cout << pos << '\n';
                    }
                    std::cout << '\n';
                } else {
                    std::cout << "Подстрока не найдена." << '\n';
                }

                std::cout << "=======Алгоритм КМП=======" << '\n';
                std::cout << "Подстрока найдена на позициях:" << '\n';
                std::vector<int> kmpPositions = KMPSearch(inputText, pattern);
                for (int pos : kmpPositions) {
                    std::cout << pos << '\n';
                }
                std::cout << '\n';

                std::cout << "=======Алгоритм Бойера-Мура=======" << '\n';
                std::vector<int> boyerMoorePositions = boyerMooreSearch(inputText, pattern);
                std::cout << "Подстрока найдена на позициях:" << '\n';
                for (int pos : boyerMoorePositions) {
                    std::cout << pos << '\n';
                }
                std::cout << '\n';
                break;
            }

            case 8: {
                std::cout << "=======СРАВНЕНИЕ АЛГОРИТМОВ ПОИСКА=======" << '\n';
                runSearchTests();
                std::cout << '\n';
                break;
            }

            case 9: {
                std::cout << "=======ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ=======" << '\n';
                while (true) {
                    std::cout << "Введите последовательность (пустая строка = выход): " << '\n';
                    std::string sequence;

                    if (!std::getline(std::cin, sequence) || sequence.empty()) {
                        std::cout << "Выход" << '\n';
                        break;
                    }

                    const std::vector<std::string> sequenceWords =
                        splittingAStringIntoWords(sequence);
                    const std::vector<std::string> uniqueWords =
                        removeDuplicateWords(sequenceWords);

                    std::cout << "Cписок слов, после удаления дубликатов: " << '\n';
                    for (const auto& word : uniqueWords) {
                        std::cout << word << '\n';
                    }

                    std::cout << '\n';
                }
                break;
            }
        }
    } while (choiceMenu != 0);

    return 0;
}