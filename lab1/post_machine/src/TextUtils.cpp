#include "TextUtils.h"

#include <algorithm>
#include <cctype>

namespace post::text {

std::string stripComment(const std::string& line) {
    const std::size_t commentStart = line.find(kCommentSymbol);
    return line.substr(0, commentStart);
}

bool isBlank(const std::string& line) {
    return std::all_of(line.begin(), line.end(),
                       [](unsigned char symbol) { return std::isspace(symbol) != 0; });
}

}
