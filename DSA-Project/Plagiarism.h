#ifndef PLAGIARISMDETECTOR_H
#define PLAGIARISMDETECTOR_H

#include <iostream>
#include <vector>
#include <map>
#include <string>

// Declare functions
float dot_product(std::vector<int> a, std::vector<int> b);
float sum(std::vector<int> v);
float get_multiplier(std::string word);
float cosine_score(std::vector<int> bvector, std::vector<int> tvector);
bool endswith(std::string const& fullString, std::string const& ending);
void cleanString(std::string& str);
std::string getfile(std::string filepath);
std::map<std::string, int> get_frequency(std::vector<std::string> tokens);
std::vector<std::string> string_to_token(std::string str);
std::vector<std::string> list_txt_files(const std::string& folder);
float ngram_score(std::vector<std::string> base, std::vector<std::string> target, int n);
float tokenize_test(std::vector<std::string> b_tokens, std::vector<std::string> t_tokens);
void get_verdict(std::vector<float> t, std::vector<std::string> m);
void runPlagiarismDetection();

#endif // PLAGIARISMDETECTOR_H