// TF-IDF text search engine (self-made demo).
//
// Builds an inverted index over a folder of .txt documents and ranks
// results for a query with TF-IDF scoring.
//
// Usage:
//   search_engine <docs_folder> "your query" [--top N]
#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;

namespace {

const std::set<std::string> kStopwords = {
    "a", "an", "the", "and", "or", "of", "to", "in", "is", "are", "was",
    "were", "it", "its", "for", "on", "with", "as", "by", "at", "from",
    "that", "this", "be", "has", "have", "had", "not", "but", "they",
    "you", "we", "he", "she", "his", "her", "their", "our", "your",
};

std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string current;
    auto flush = [&]() {
        if (current.size() >= 2 && !kStopwords.count(current)) {
            tokens.push_back(current);
        }
        current.clear();
    };
    for (unsigned char c : text) {
        if (std::isalnum(c)) {
            current += static_cast<char>(std::tolower(c));
        } else {
            flush();
        }
    }
    flush();
    return tokens;
}

struct Index {
    std::vector<std::string> docNames;
    std::vector<size_t> docLengths;
    // term -> list of (docId, termCount)
    std::unordered_map<std::string, std::vector<std::pair<int, int>>> postings;
};

Index buildIndex(const fs::path& folder) {
    Index index;
    std::vector<fs::path> files;
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            files.push_back(entry.path());
        }
    }
    std::sort(files.begin(), files.end());
    for (const auto& file : files) {
        std::ifstream in(file);
        std::stringstream buffer;
        buffer << in.rdbuf();
        auto tokens = tokenize(buffer.str());
        int docId = static_cast<int>(index.docNames.size());
        index.docNames.push_back(file.filename().string());
        index.docLengths.push_back(tokens.size());
        std::unordered_map<std::string, int> counts;
        for (const auto& token : tokens) counts[token]++;
        for (const auto& [term, count] : counts) {
            index.postings[term].push_back({docId, count});
        }
    }
    return index;
}

// score(doc) = sum over query terms of tf * idf
//   tf  = count / docLength
//   idf = log((N + 1) / (df + 1)) + 1   (smoothed)
std::vector<std::pair<double, int>> search(const Index& index,
                                           const std::string& query) {
    auto terms = tokenize(query);
    std::map<int, double> scores;
    double n = static_cast<double>(index.docNames.size());
    for (const auto& term : terms) {
        auto it = index.postings.find(term);
        if (it == index.postings.end()) continue;
        double df = static_cast<double>(it->second.size());
        double idf = std::log((n + 1.0) / (df + 1.0)) + 1.0;
        for (const auto& [docId, count] : it->second) {
            double tf = static_cast<double>(count) /
                        static_cast<double>(std::max<size_t>(index.docLengths[docId], 1));
            scores[docId] += tf * idf;
        }
    }
    std::vector<std::pair<double, int>> ranked;
    for (const auto& [docId, score] : scores) ranked.push_back({score, docId});
    std::sort(ranked.begin(), ranked.end(),
              [](const auto& a, const auto& b) { return a.first > b.first; });
    return ranked;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: search_engine <docs_folder> \"query\" [--top N]\n";
        return 2;
    }
    fs::path folder = argv[1];
    std::string query = argv[2];
    size_t top = 5;
    for (int i = 3; i + 1 < argc; ++i) {
        if (std::string(argv[i]) == "--top") top = std::stoul(argv[i + 1]);
    }
    if (!fs::is_directory(folder)) {
        std::cerr << "error: " << folder << " is not a folder\n";
        return 1;
    }
    Index index = buildIndex(folder);
    std::cout << "Indexed " << index.docNames.size() << " documents, "
              << index.postings.size() << " unique terms.\n";
    auto results = search(index, query);
    if (results.empty()) {
        std::cout << "No documents matched \"" << query << "\".\n";
        return 0;
    }
    std::cout << "Results for \"" << query << "\":\n";
    size_t shown = 0;
    for (const auto& [score, docId] : results) {
        if (shown++ >= top) break;
        std::cout << "  " << shown << ". " << index.docNames[docId]
                  << "  (score " << score << ")\n";
    }
    return 0;
}
