#include "search.hpp"
#include <vector>
#include <string>
#include <iostream>
#include <chrono>
#include <cstddef>  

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
    const int alphabetSize = 256;
    const int absentPosition = -1;
    std::vector<int> badChar(alphabetSize, absentPosition);
    for (std::size_t i = 0; i < pattern.size(); i++) {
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
    
    const int shortTextLimit = 1000;
    const int shortTextRuns = 1000;
    const int longTextRuns = 20;

    const int runs = text.size() <= shortTextLimit ? shortTextRuns : longTextRuns;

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
