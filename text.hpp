#pragma once
#include <string>
#include <vector>

std::vector<std::string> splittingAStringIntoWords(const std::string& s);

std::string deleteExtraSpaces(const std::string& s);

std::string deleteRepeatedPunctuation(const std::string& s);

std::string registerCorrection(const std::string& s);
