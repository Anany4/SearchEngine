#pragma once

#include <string>
#include <vector>

struct Document {
    int id;
    std::string name;
    std::string path;
    std::string content;
};

class DocumentReader {
private:
    std::vector<Document> documents;

public:
    bool load_documents(const std::string& folder_path);

    const std::vector<Document>& get_documents() const;

    const Document* get_document(int document_id) const;

    std::size_t total_documents() const;

    void clear();
};
