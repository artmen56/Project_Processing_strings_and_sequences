#pragma once
#include <vector>
#include <string>
#include <iostream>

std::vector<int> linearSearchSub(const std::string& S, const std::string& P);

std::vector<int> computeLPSArray(const std::string& pat);

std::vector<int> KMPSearch(const std::string& txt, const std::string& pat);

std::vector<int> buildBadCharTable(const std::string& pattern);

std::vector<int> boyerMooreSearch(const std::string& text, const std::string& pattern);

void checkSearchTest(const std::string& text, const std::string& pattern,
                     const std::vector<int>& expectedPositions);

void runSearchTests();
