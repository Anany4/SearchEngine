#include "DocumentReader.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

bool DocumentReader::load_documents(
    const std::string& folder_path
) {
    clear();

    if (!std::filesystem::exists(folder_path) ||
        !std::filesystem::is_directory(folder_path)) {
        return false;
    }

    std::vector<std::filesystem::path> file_paths;

    for (const auto& entry :
         std::filesystem::directory_iterator(folder_path)) {

        if (entry.is_regular_file() &&
            entry.path().extension() == ".txt") {
            file_paths.push_back(entry.path());
        }
    }

    std::sort(file_paths.begin(), file_paths.end());

    for (const auto& path : file_paths) {
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open()) {
            std::cerr << "Unable to open: "
                      << path.string() << '\n';
            continue;
        }

        std::ostringstream filecontent;
        filecontent << file.rdbuf();

        if (file.bad() || filecontent.bad()) {
            std::cerr << "Unable to read: "
                      << path.string() << '\n';
            continue;
        }

        Document doc;

        doc.id = static_cast<int>(documents.size());
        doc.name = path.stem().string();
        doc.path = path.string();
        doc.content = filecontent.str();

        documents.push_back(doc);
    }

    return !documents.empty();
}

const std::vector<Document>&
DocumentReader::get_documents() const {
    return documents;
}

const Document* DocumentReader::get_document(
    int document_id
) const {
    if (document_id < 0 ||
        static_cast<std::size_t>(document_id) >= documents.size()) {
        return nullptr;
    }

    return &documents[document_id];
}

std::size_t DocumentReader::total_documents() const {
    return documents.size();
}

void DocumentReader::clear() {
    documents.clear();
}
