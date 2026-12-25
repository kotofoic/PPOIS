#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

#include "PostMachineCli.h"

using post::PostMachineCli;

namespace {

const std::string kExamplesDir = LAB1_EXAMPLES_DIR;
const std::string kAddition = kExamplesDir + "/addition.txt";

struct CliResult {
    int exitCode;
    std::string output;
};

CliResult runCli(const std::vector<std::string>& arguments, const std::string& input = "") {
    std::istringstream inputStream(input);
    std::ostringstream outputStream;
    PostMachineCli cli(arguments, inputStream, outputStream);
    const int exitCode = cli.run();
    return {exitCode, outputStream.str()};
}

bool contains(const std::string& text, const std::string& fragment) {
    return text.find(fragment) != std::string::npos;
}

}

TEST(PostMachineCliTest, PrintsUsageForBadArguments) {
    const std::vector<std::vector<std::string>> badArguments{
        {}, {"-log"}, {"-x", kAddition}, {kAddition, "other.txt"}};
    for (const auto& arguments : badArguments) {
        const CliResult result = runCli(arguments);
        EXPECT_EQ(result.exitCode, PostMachineCli::kExitUsageError);
        EXPECT_TRUE(contains(result.output, "Использование"));
    }
}

TEST(PostMachineCliTest, ReportsMissingFile) {
    const CliResult result = runCli({"missing.txt"});
    EXPECT_EQ(result.exitCode, PostMachineCli::kExitUsageError);
    EXPECT_TRUE(contains(result.output, "Ошибка загрузки"));
}

TEST(PostMachineCliTest, RunsProgramWithoutLog) {
    const CliResult result = runCli({kAddition});
    EXPECT_EQ(result.exitCode, PostMachineCli::kExitSuccess);
    EXPECT_TRUE(contains(result.output, "Выполнено шагов: 16"));
    EXPECT_TRUE(contains(result.output, "11111"));
    EXPECT_FALSE(contains(result.output, "шаг 1 |"));
}

TEST(PostMachineCliTest, LogFlagPrintsEveryStep) {
    const CliResult result = runCli({kAddition, "-log"});
    EXPECT_EQ(result.exitCode, PostMachineCli::kExitSuccess);
    EXPECT_TRUE(contains(result.output, "шаг 1 |"));
    EXPECT_TRUE(contains(result.output, "шаг 16 |"));
}

TEST(PostMachineCliTest, RuntimeErrorExitCode) {
    const CliResult result = runCli({kExamplesDir + "/error_mark.txt"});
    EXPECT_EQ(result.exitCode, PostMachineCli::kExitRuntimeError);
    EXPECT_TRUE(contains(result.output, "Ошибка выполнения"));
}

TEST(PostMachineCliTest, InteractiveEditingAndRunning) {
    const std::string script =
        "1\n"
        "2\n"
        "3\n9 !\n"
        "4\n9\n"
        "5\n10\n1\n"
        "6\n0\n"
        "7\n"
        "8\n"
        "9\n1\n"
        "0\n";
    const CliResult result = runCli({"-i", kAddition}, script);
    EXPECT_EQ(result.exitCode, PostMachineCli::kExitSuccess);
    EXPECT_TRUE(contains(result.output, "8 !"));
    EXPECT_TRUE(contains(result.output, "Добавлено: 9 !"));
    EXPECT_TRUE(contains(result.output, "Правило 9 удалено"));
    EXPECT_TRUE(contains(result.output, "шаг 1 |"));
    EXPECT_TRUE(contains(result.output, "Выполнено шагов"));
}

TEST(PostMachineCliTest, InteractiveReportsErrors) {
    const std::string script =
        "abc\n"
        "99\n"
        "3\nnonsense\n"
        "4\nx\n"
        "4\n77\n"
        "9\n1 2\n";
    const CliResult result = runCli({kAddition, "-i", "-log"}, script);
    EXPECT_EQ(result.exitCode, PostMachineCli::kExitSuccess);
    EXPECT_TRUE(contains(result.output, "нет такого пункта меню"));
    EXPECT_TRUE(contains(result.output, "Некорректное правило"));
    EXPECT_TRUE(contains(result.output, "ожидалось целое число"));
    EXPECT_TRUE(contains(result.output, "Нет команды с номером 77"));
}
