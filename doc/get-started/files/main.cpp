#include <erbsland/all_re.hpp>

#include <algorithm>
#include <format>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace el::re;
using CountMap = std::unordered_map<std::string, std::size_t>;
using Rows = std::vector<std::pair<std::string, std::size_t>>;

auto readFileToString(const std::string &path) -> std::string {
    std::ifstream in{path, std::ios::in};
    if (!in) {
        throw std::runtime_error(std::format("Failed to open file: {}", path));
    }
    return {std::istreambuf_iterator<char>{in}, std::istreambuf_iterator<char>{}};
}

auto sortedRowsFromCounts(const CountMap &tagCounts) -> Rows {
    Rows rows;
    rows.reserve(tagCounts.size());
    for (const auto &[tag, count] : tagCounts) {
        rows.emplace_back(tag, count);
    }
    std::ranges::sort(rows, [](const auto &a, const auto &b) {
        return a.second != b.second ? (a.second > b.second) : (a.first < b.first);
    });
    return rows;
}

void printStats(const Rows &rows, const std::string_view &title) {
    std::cout << std::format("{}\n", title);
    for (const auto &[tag, count] : rows) {
        std::cout << std::format("{:<10} {:>}\n", count, tag);
    }
}

int main(int argc, char **argv) {
    try {
        if (argc < 2) {
            throw std::runtime_error(std::format("Usage: {} <html-file>\n", argv[0]));
        }
        const auto reTag = RegEx::compile(R"((?is)<([a-z]+)([^>]*)>)");
        const auto reAttribute = RegEx::compile(R"((?is)\s+([a-z]+)=("[^"]*"|\S+)?)");
        auto html = readFileToString(argv[1]);
        auto tagCounts = CountMap{};
        auto attributeCounts = CountMap{};
        std::cout << "Scanning file\n";
        for (const auto &match : reTag->findAllView(html)) {
            tagCounts[std::string(match->contentView(1))] += 1;
            for (const auto &attributeMatch : reAttribute->findAllView(match->contentView(2))) {
                attributeCounts[std::string(attributeMatch->contentView(1))] += 1;
            }
        }
        const auto tagRows = sortedRowsFromCounts(tagCounts);
        const auto attributeRows = sortedRowsFromCounts(attributeCounts);
        printStats(tagRows, "Tag Statistics:");
        printStats(attributeRows, "Attribute Statistics:");
        return 0;
    } catch (const std::runtime_error &error) {
        std::cout << error.what() << '\n';
        return 1;
    }
}