#include "wordindex.h"
#include "wordsplitter.h"
#include <algorithm>

void WordIndex::add_document(int id, const std::string& text) {
    if (document_lengths.count(id)) return;

    auto words = splitwords(text);
    document_lengths[id] = words.size();

    for (std::size_t i = 0; i < words.size(); i++)
        index[words[i]][id].push_back({i});
}

std::vector<int> WordIndex::get_documents(
    const std::string& word) const {

    std::vector<int> documents;

    if (index.count(word))
        for (const auto& entry : index.at(word))
            documents.push_back(entry.first);

    std::sort(documents.begin(), documents.end());
    return documents;
}

std::vector<WordOccurrence> WordIndex::get_occurrences(
    const std::string& word, int id) const {

    if (index.count(word) && index.at(word).count(id))
        return index.at(word).at(id);

    return {};
}

std::size_t WordIndex::word_frequency(
    const std::string& word, int id) const {

    if (index.count(word) && index.at(word).count(id))
        return index.at(word).at(id).size();

    return 0;
}

std::size_t WordIndex::document_frequency(
    const std::string& word) const {

    return index.count(word) ? index.at(word).size() : 0;
}

std::size_t WordIndex::document_length(int id) const {
    return document_lengths.count(id) ? document_lengths.at(id) : 0;
}

std::size_t WordIndex::total_documents() const {
    return document_lengths.size();
}

void WordIndex::clear() {
    index.clear();
    document_lengths.clear();
}