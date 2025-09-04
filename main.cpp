#include <iostream>
#include <string>
#include <fstream>
#include <vector>

static std::vector<std::string> splitCsvLine(const std::string& line, char sep, bool& ok, std::string& outError) {
    std::vector<std::string> fields;
    std::string cur;
    bool inQuotes = false;

    for(size_t i = 0; i < line.size(); ++i) {
        char c = line[i];

        if (inQuotes) {
           if(c == '"'){
              if(i + 1 < line.size() && line[i+1] == '"') {
                cur.push_back('"');
                ++i;
              } else {
                inQuotes = false;
              }
        } else {
               cur.push_back(c);
        } 
        }else {
            if(c == '"') {
                inQuotes = true;
            } else if (c == sep) {
                fields.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(c);
            }
        }
    
}
    if(inQuotes) {
        ok = false;
        outError = "Malformed CSV: unclosed quote in line";
        return {};
    }
    fields.push_back(cur);
    ok = true;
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
        bool ok = false;
        std::string err;
        auto fields = splitCsvLine(line, ',', ok, err);
        if(!ok) {
            std::cerr << "Error on line " << line << ": " << err << "\n";
            continue;
        }
        
        std::cout << "Row: " << lineNo << " (" << fields.size() << " fields): ";
        for (size_t i = 0; i < fields.size(); ++i) {
            if (i) std::cout << " | ";
            std::cout << "[" << i << "]=" << fields[i];
        }
         std::cout << "\n";
    }
    return 0;
}
