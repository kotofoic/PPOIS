#include "MachineFileParser.h"

#include <fstream>
#include <istream>
#include <sstream>

#include "PostMachineError.h"
#include "TextUtils.h"

namespace post {

namespace {

struct MachineHeader {
    Tape tape;
    Carriage carriage;
    CommandNumber startCommand = 0;
};

template <typename Value>
void readValue(std::istringstream& stream, Value& value, const std::string& keyword) {
    std::string rest;
    if (!(stream >> value) || (stream >> rest)) {
        throw PostMachineError("Неверное значение после " + keyword);
    }
}

bool parseHeaderLine(const std::string& line, MachineHeader& header) {
    std::istringstream stream(line);
    std::string keyword;
    stream >> keyword;
    if (keyword == MachineFileParser::kProgramKeyword) {
        return true;
    }
    if (keyword == MachineFileParser::kTapeKeyword) {
        readValue(stream, header.tape, keyword);
    } else if (keyword == MachineFileParser::kHeadKeyword) {
        readValue(stream, header.carriage, keyword);
    } else if (keyword == MachineFileParser::kStartKeyword) {
        readValue(stream, header.startCommand, keyword);
    } else {
        throw PostMachineError("Неизвестное ключевое слово: " + keyword);
    }
    return false;
}

MachineHeader parseHeader(std::istream& input) {
    MachineHeader header;
    std::string line;
    while (std::getline(input, line)) {
        const std::string content = text::stripComment(line);
        if (!text::isBlank(content) && parseHeaderLine(content, header)) {
            return header;
        }
    }
    throw PostMachineError(std::string("В файле нет раздела ") +
                           MachineFileParser::kProgramKeyword);
}

}

PostMachine MachineFileParser::parse(std::istream& input) {
    const MachineHeader header = parseHeader(input);
    Program program;
    program.load(input);
    return {program, header.tape, header.carriage, header.startCommand};
}

PostMachine MachineFileParser::parseFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw PostMachineError("Не удалось открыть файл: " + path);
    }
    return parse(file);
}

}
