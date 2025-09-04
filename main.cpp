#include <iostream>
#include <string>
#include <fstream>
#include <vector>

static std::vector<std::string> splitCsvLine(const std::string& line, char sep = ',') {
    std::vector<std::string> fields;
    std::string cur;

    for(char c : line) {
        if (c == sep) {
            fields.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    fields.push_back(cur);
    return fields;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_CSV>\n";
        return 1;
    }
    std::string inputPath = argv[1];
    //std::cout << "Input file: " << inputPath << "\n";
    std::ifstream in(inputPath);

    if (!in.is_open()) {
        std::cerr << "Error: cannot open file " << inputPath << "\n";
        return 2;
    }
    std::cout << "Reading file: " << inputPath << "\n";

    std::string line;
    size_t lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        auto fields = splitCsvLine(line);
        
        std::cout << "Row: " << lineNo << " (" << fields.size() << " fields): ";
        for (size_t i = 0; i < fields.size(); ++i) {
            if (i) std::cout << " | ";
            std::cout << "[" << i << "]=" << fields[i];
        }
         std::cout << "\n";
    }
    return 0;
}
