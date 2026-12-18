#include "SearchEngine.h"
#include <iostream>
#include <string>

int main() {
    SearchEngine engine;

    if (!engine.load("documents/novels")) {
        std::cout << "Failed to load documents.\n";
        return 1;
    }

    std::string query;

    while (true) {
        std::cout << "\nEnter: ";
        if (!std::getline(std::cin, query) || query == "exit")
            break;

        engine.search(query);
    }

    return 0;
}
