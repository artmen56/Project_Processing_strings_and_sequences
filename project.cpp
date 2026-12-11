#include <iostream>
#include <string>
#include <vector>
#include <cstddef>
#include <fstream>
#include <limits>
#include <chrono>

#include "read.hpp"
#include "text.hpp"
#include "words.hpp"
#include "search.hpp"
#include "menuActions.hpp"
#include "show.hpp"
    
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
                if (!readKeyboardText(inputText)) {
                    return 1;
                }
                wordsAreReady = false;
                break;            
            }

            case 2: {
                if (!readFileText(inputText)) {
                    return 1;
                }
                wordsAreReady = false;
                break;
            }

            case 3: {
                words = splitAndPrintWords(inputText);
                wordsAreReady = true;
                break;
            }

            case 4: {
                showEditedText(inputText);
                break;            
            }

            case 5: {
                showWordSelection(words);
                break;
            }

            case 6: {
                showWordTransformation(words);
                break;
            }

            case 7: {
                showRealizationAlgSearch(inputText);
                break;
            }

            case 8: {
                showComparisonOfSearchAlgorithms();
                break;
            }

            case 9: {
                showIndividualExercise();
                break;
            }
        }
    } while (choiceMenu != 0);

    return 0;
}