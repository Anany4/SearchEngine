#pragma once

#include "DocumentReader.h"
#include "WordIndex.h"
#include "SearchAndRank.h"

class SearchEngine {
private:
    DocumentReader reader;
    WordIndex index;
    SearchAndRank searcher;

public:
    SearchEngine();

    bool load(const std::string& folder_path);

    void search(const std::string& query, bool match_all = true);

    void phrase_search(const std::string& phrase);
};
