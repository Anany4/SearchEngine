#include "wordsplitter.h"
#include <sstream>
#include <cctype>

std::vector<std::string> splitwords(const std::string& text) {
    std::istringstream wordstream(text);
    std::vector<std::string> words;
    std::string word;

    while (wordstream >> word) {
        for (char& c : word)
            c = std::tolower(static_cast<unsigned char>(c));

        words.push_back(word);
    }

    return words;
}