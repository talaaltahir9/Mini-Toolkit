#include <cmath>
#include <string>
#include <sstream>
#include <map>
#include <set>
#include <iterator>
#include <algorithm>
#include <iostream>
#include <vector>
#include <filesystem>
#include <numeric>
#include <fstream>
// Vector Operations
float dot_product(std::vector<int> a, std::vector<int> b) {
    float sum = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += a[i] * b[i];
    }
    return sum;
}

float sum(std::vector<int> v) {
    float total = 0;
    for (const auto& val : v) {
        total += val;
    }
    return total;
}

float get_multiplier(std::string word) {
    return static_cast<float>(word.length() * word.length());
}

float cosine_score(std::vector<int> bvector, std::vector<int> tvector) {
    return dot_product(bvector, tvector) / (std::sqrt(dot_product(bvector, bvector)) * std::sqrt(dot_product(tvector, tvector)));
}

// Text Processing Functions
void cleanString(std::string& str) {
    str.erase(std::remove_if(str.begin(), str.end(), ::ispunct), str.end());
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
}

std::string getfile(std::string filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filepath << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::map<std::string, int> get_frequency(std::vector<std::string> tokens) {
    std::map<std::string, int> frequency;
    for (const auto& token : tokens) {
        ++frequency[token];
    }
    return frequency;
}

std::vector<std::string> string_to_token(std::string str) {
    cleanString(str);
    std::istringstream stream(str);
    return { std::istream_iterator<std::string>{stream}, std::istream_iterator<std::string>{} };
}

// N-gram Similarity Score
float ngram_score(std::vector<std::string> base, std::vector<std::string> target, int n) {
    std::set<std::string> base_ngrams, target_ngrams;
    for (size_t i = 0; i <= base.size() - n; ++i) {
        base_ngrams.insert(std::accumulate(base.begin() + i, base.begin() + i + n, std::string(),
            [](const std::string& a, const std::string& b) { return a + " " + b; }));
    }

    for (size_t i = 0; i <= target.size() - n; ++i) {
        target_ngrams.insert(std::accumulate(target.begin() + i, target.begin() + i + n, std::string(),
            [](const std::string& a, const std::string& b) { return a + " " + b; }));
    }

    std::vector<std::string> intersection, union_set;
    std::set_intersection(base_ngrams.begin(), base_ngrams.end(), target_ngrams.begin(), target_ngrams.end(),
        std::back_inserter(intersection));
    std::set_union(base_ngrams.begin(), base_ngrams.end(), target_ngrams.begin(), target_ngrams.end(),
        std::back_inserter(union_set));

    if (union_set.empty()) return 0.0f;
    return static_cast<float>(intersection.size()) / union_set.size() * 10;
}

// Token-based Similarity Score
float tokenize_test(std::vector<std::string> b_tokens, std::vector<std::string> t_tokens) {
    std::set<std::string> b_set(b_tokens.begin(), b_tokens.end());
    std::set<std::string> t_set(t_tokens.begin(), t_tokens.end());

    std::vector<std::string> intersection, union_set;
    std::set_intersection(b_set.begin(), b_set.end(), t_set.begin(), t_set.end(),
        std::back_inserter(intersection));
    std::set_union(b_set.begin(), b_set.end(), t_set.begin(), t_set.end(),
        std::back_inserter(union_set));

    if (union_set.empty()) return 0.0f;
    return static_cast<float>(intersection.size()) / union_set.size() * 10;
}

// Final Verdict Based on Scores
void get_verdict(std::vector<float> t, std::vector<std::string> m) {
    for (int i = 0; i < t.size(); ++i) {
        if (t[i] >= 7.5) {
            std::cout << "Plagiarism detected in Test " << i + 1 << ". Match found with file: " << m[i] << std::endl;
        }
        else {
            std::cout << "No significant plagiarism detected in Test " << i + 1 << "." << std::endl;
        }
    }
}
