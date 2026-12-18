#include "SearchEngine.h"
#include <iostream>

SearchEngine::SearchEngine() : searcher(index) {}

bool SearchEngine::load(const std::string& folder_path) {
    index.clear();

    if (!reader.load_documents(folder_path))
        return false;

    for (const auto& doc : reader.get_documents())
        index.add_document(doc.id, doc.content);

    return true;
}

static void display_results(
    const std::vector<SearchResult>& results,
    const DocumentReader& reader) {

    if (results.empty())
        std::cout << "No results found.\n";

    for (const auto& result : results)
        std::cout << reader.get_document(result.document_id)->name << '\n';

    std::cout << "Total results: " << results.size() << '\n';
}

void SearchEngine::search(const std::string& query, bool match_all) {
    display_results(searcher.search(query, match_all), reader);
}

void SearchEngine::phrase_search(const std::string& phrase) {
    display_results(searcher.phrase_search(phrase), reader);
}
