#ifndef PPOIS_LAB1_TEXT_UTILS_H
#define PPOIS_LAB1_TEXT_UTILS_H

#include <string>

namespace post::text {

constexpr char kCommentSymbol = '#';

std::string stripComment(const std::string& line);

bool isBlank(const std::string& line);

}

#endif
