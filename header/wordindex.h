#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <cstddef>

struct WordOccurrence {
    std::size_t position;
};

class WordIndex {
private:
    std::unordered_map<
        std::string,
        std::unordered_map<int, std::vector<WordOccurrence>>
    > index;

    std::unordered_map<int, std::size_t> document_lengths;

public:
    void add_document(int id, const std::string& text);

    std::vector<int> get_documents(const std::string& word) const;

    std::vector<WordOccurrence> get_occurrences(
        const std::string& word, int id) const;

    std::size_t word_frequency(
        const std::string& word, int id) const;

    std::size_t document_frequency(const std::string& word) const;

    std::size_t document_length(int id) const;

    std::size_t total_documents() const;

    void clear();
};
