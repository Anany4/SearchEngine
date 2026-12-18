#pragma once

#include <string>
#include <vector>
#include "WordIndex.h"

struct SearchResult {
    int document_id;
    double score;
};

class SearchAndRank {
private:
    const WordIndex& index;

public:
    SearchAndRank(const WordIndex& index);

    std::vector<SearchResult> search(
        const std::string& query, bool match_all = true
    ) const;

    std::vector<SearchResult> phrase_search(
        const std::string& phrase
    ) const;
};
