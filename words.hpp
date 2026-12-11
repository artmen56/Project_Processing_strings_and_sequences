#pragma once
#include <string>
#include <vector>

std::vector<std::string> splitAndPrintWords(const std::string& inputText);

std::vector<std::string> printReverseWords(const std::vector<std::string>& words);

std::vector<std::string> printSortedWordsBubble(std::vector<std::string> words);

std::vector<std::string> printWordsWithoutDigits(const std::vector<std::string>& words);

std::vector<std::string> printWordsWithFirstLetter(const std::vector<std::string>& words);

std::vector<std::string> printWordsWithIdenticalLetters(const std::vector<std::string>& words);

std::vector<std::vector<std::string>> printCombinedWords(const std::vector<std::string>& words);

std::vector<std::string> replaceLettersOnCapital(const std::vector<std::string>& words);

std::vector<int> printLengthEveryWord(const std::vector<std::string>& words);

std::vector<std::string> removeCharactersFromWords(
const std::vector<std::string>& words,
const std::string& charactersToRemove);

std::vector<std::string> replaceDigitsWithLetters(const std::vector<std::string>& words);

std::vector<std::string> movingNumsInTheEnd(const std::vector<std::string>& words);

void printWordsVertically(const std::vector<std::string>& words);

void printWordsInColumns(const std::vector<std::string>& words);

std::vector<std::string> removeDuplicateWords(const std::vector<std::string>& words);
