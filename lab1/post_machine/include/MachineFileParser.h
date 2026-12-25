#ifndef PPOIS_LAB1_MACHINE_FILE_PARSER_H
#define PPOIS_LAB1_MACHINE_FILE_PARSER_H

#include <iosfwd>
#include <string>

#include "PostMachine.h"

namespace post {

class MachineFileParser {
public:
    static constexpr const char* kTapeKeyword = "TAPE";
    static constexpr const char* kHeadKeyword = "HEAD";
    static constexpr const char* kStartKeyword = "START";
    static constexpr const char* kProgramKeyword = "PROGRAM";
    static PostMachine parse(std::istream& input);
    static PostMachine parseFile(const std::string& path);
};

}

#endif
