#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>

namespace Helper {

    inline std::string Trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, last - first + 1);
    }

    inline std::string GetNonEmptyString(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string input;
            if (!std::getline(std::cin, input)) {
                throw std::runtime_error("Input stream closed.");
            }
            input = Trim(input);
            if (!input.empty() && input.find('|') == std::string::npos) {
                return input;
            }
            std::cout << "Invalid input. Cannot be empty or contain '|'. Try again.\n";
        }
    }

    inline int GetValidatedInt(const std::string& prompt, int minVal, int maxVal) {
        while (true) {
            std::cout << prompt;
            std::string input;
            if (!std::getline(std::cin, input)) {
                throw std::runtime_error("Input stream closed.");
            }
            input = Trim(input);

            try {
                if (input.empty()) {
                    throw std::invalid_argument("Empty input");
                }
                size_t pos = 0;
                int value = std::stoi(input, &pos);

                // Day 5 check: ensure ALL characters were processed
                if (pos != input.length()) {
                    throw std::invalid_argument("Trailing characters detected");
                }
                if (value < minVal || value > maxVal) {
                    std::cout << "Out of range (" << minVal << " - " << maxVal << "). Try again.\n";
                    continue;
                }
                return value;
            }
            catch (const std::exception&) {
                std::cout << "Invalid whole number. Please enter a value between "
                    << minVal << " and " << maxVal << ".\n";
            }
        }
    }

    inline double GetValidatedDouble(const std::string& prompt, double minVal, double maxVal) {
        while (true) {
            std::cout << prompt;
            std::string input;
            if (!std::getline(std::cin, input)) {
                throw std::runtime_error("Input stream closed.");
            }
            input = Trim(input);

            try {
                if (input.empty()) {
                    throw std::invalid_argument("Empty input");
                }
                size_t pos = 0;
                double value = std::stod(input, &pos);

                if (pos != input.length()) {
                    throw std::invalid_argument("Trailing characters detected");
                }
                if (value < minVal || value > maxVal) {
                    std::cout << "Out of range (" << minVal << " - " << maxVal << "). Try again.\n";
                    continue;
                }
                return value;
            }
            catch (const std::exception&) {
                std::cout << "Invalid number. Please enter a value between "
                    << minVal << " and " << maxVal << ".\n";
            }
        }
    }
}

