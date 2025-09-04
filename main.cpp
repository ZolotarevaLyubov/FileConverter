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

static std::string escapeJson (const std::string s) {
    std::string out;
    out.reserve(s.size() + 8);
    for(unsigned char ch : s) {
        switch (ch) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
        default:
           if(ch < 0x20) {
            const char* hex = "0123456789abcdef";
                    out += "\\u00";
                    out += hex[(ch >> 4) & 0xF];
                    out += hex[ch & 0xF];
                } else {
                    out.push_back(static_cast<char>(ch));
                }
           }
    }
    return out;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_CSV>\n";
        return 1;
    }
    std::string inputPath = argv[1];
    std::string outputPath;
    if (argc >= 3) {
       outputPath = argv[2];
    } else {
        outputPath = inputPath + ".json";
    } 
    //std::cout << "Input file: " << inputPath << "\n";
    
    std::ifstream in(inputPath);
    if (!in.is_open()) {
        std::cerr << "Error: cannot open file " << inputPath << "\n";
        return 2;
    }

    std::ofstream out(outputPath);
    if(!out.is_open()) {
        std::cerr << "Error: cannot open output file " << outputPath << "\n";
        return 3;
    }
    std::cout << "Reading file: " << inputPath << "\n";

    std::vector<std::string> headers;
    std::string line;
    size_t lineNo = 0;

    out << " [\n";
    bool firstObject = true;

    while (std::getline(in, line)) {
        ++lineNo;
        bool ok = false;
        std::string err;
        auto fields = splitCsvLine(line, ',', ok, err);
        if(!ok) {
            std::cerr << "Error on line " << line << ": " << err << "\n";
            continue;
        }
        
        if (lineNo == 1) {
            headers = fields;
            continue;
        }

        if (!firstObject) out << ",\n";
        firstObject = false;

        out << "  {";
        for(size_t i = 0; i < headers.size(); ++i) {
            if (i) out << ", ";
            std::string key = (i < headers.size() ? headers[i] : ("col" + std::to_string(i+1)));
            std::string val = (i < fields.size() ? fields[i] : "");

            out << "\"" << escapeJson(key) << "\": \"" << escapeJson(val) << "\"";
        }
        out << "}";
    }
    out << "\n]\n";

    std::cout << "Wrote JSON to: " << outputPath << "\n";
    return 0;
}
/*
        std::cout << "Row: " << lineNo << " (" << fields.size() << " fields): ";
        for (size_t i = 0; i < fields.size(); ++i) {
            if (i) std::cout << " | ";
            std::cout << "[" << i << "]=" << fields[i];
        }
         std::cout << "\n";
    }
    return 0;
}
*/