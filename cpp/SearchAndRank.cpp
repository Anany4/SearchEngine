#include "SearchAndRank.h"
#include "wordsplitter.h"
#include <algorithm>
#include <cmath>
#include <set>
#include <unordered_map>

SearchAndRank::SearchAndRank(const WordIndex& index)
    : index(index) {}

static double calculate_score(const WordIndex& index, int id,
                              const std::set<std::string>& words) {
    double score = 0;
    double length = index.document_length(id);

    if (length == 0) return 0;

    for (const auto& word : words) {
        double tf = index.word_frequency(word, id) / length;
        double idf = std::log((index.total_documents() + 1.0) /
                     (index.document_frequency(word) + 1.0)) + 1;
        score += tf * idf;
    }
    return score;
}

static void rank_results(std::vector<SearchResult>& results) {
    std::sort(results.begin(), results.end(),
        [](const SearchResult& a, const SearchResult& b) {
            return a.score == b.score ? a.document_id < b.document_id
                                      : a.score > b.score;
        });
}

std::vector<SearchResult> SearchAndRank::search(
    const std::string& query, bool match_all) const {

    auto tokens = splitwords(query);
    std::set<std::string> words(tokens.begin(), tokens.end());
    std::unordered_map<int, int> matches;
    std::vector<SearchResult> results;

    for (const auto& word : words)
        for (int id : index.get_documents(word))
            matches[id]++;

    for (const auto& entry : matches)
        if (!match_all || entry.second == words.size())
            results.push_back({
                entry.first, calculate_score(index, entry.first, words)
            });

    rank_results(results);
    return results;
}

std::vector<SearchResult> SearchAndRank::phrase_search(
    const std::string& phrase) const {

    auto words = splitwords(phrase);
    if (words.empty()) return {};

    std::vector<SearchResult> results;

    for (const auto& result : search(phrase)) {
        for (const auto& first : index.get_occurrences(words[0], result.document_id)) {
            std::size_t i = 1;

            for (; i < words.size(); i++) {
                auto positions = index.get_occurrences(words[i], result.document_id);

                if (std::none_of(positions.begin(), positions.end(),
                    [&](const WordOccurrence& p) {
                        return p.position == first.position + i;
                    })) break;
            }

            if (i == words.size()) {
                results.push_back(result);
                break;
            }
        }
    }
    return results;
}
