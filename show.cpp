#include "show.hpp"
#include "words.hpp"
#include "text.hpp"
#include "search.hpp"
#include <iostream>
#include <string>


void showEditedText(const std::string& inputText) {
    std::cout << "=======РЕДАКТИРОВАНИЕ СТРОКИ=======" << '\n';

    std::cout << "=======Удаление повторяющихся знаков препинания=======" << '\n';
    std::string withoutRepeatedPunctuation = deleteRepeatedPunctuation(inputText);
    std::cout << "Строка после удаления повторяющихся знаков препинания: " << withoutRepeatedPunctuation << '\n';

    std::cout << '\n';

    std::cout << "=======Удаление лишних пробелов=======" << '\n';
    std::string withoutExtraSpaces = deleteExtraSpaces(withoutRepeatedPunctuation);
    std::cout << "Строка после удаления лишних пробелов: " << withoutExtraSpaces << '\n';

    std::cout << '\n';

    std::cout << "=======Коррекция регистра=======" << '\n';
    std::string editedText = registerCorrection(withoutExtraSpaces);
    std::cout << "Строка после коррекции регистра: " << editedText << '\n';

    std::cout << '\n';
}

void showWordSelection(const std::vector<std::string> words) {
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
}

void showWordTransformation(const std::vector<std::string> words) {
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
        return;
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

}

void showRealizationAlgSearch(const std::string& inputText) {
    std::cout << "=======РЕАЛИЗАЦИЯ ТРЁХ АЛГОРИТМОВ ПОИСКА=======" << '\n';
    std::cout << "Введите подстроку для поиска: ";
    std::string pattern;

    if (!std::getline(std::cin, pattern)) {
        std::cerr << "Не удалось прочитать образец." << '\n';
        return;
    }

    if (pattern.empty()) {
        std::cerr << "Образец не должен быть пустым." << '\n';
        return;
    }    std::cout << '\n';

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
}

void showComparisonOfSearchAlgorithms() {
    std::cout << "=======СРАВНЕНИЕ АЛГОРИТМОВ ПОИСКА=======" << '\n';
    runSearchTests();
    std::cout << '\n';
}

void showIndividualExercise() {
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
}
