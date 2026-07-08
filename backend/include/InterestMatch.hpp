#ifndef INTEREST_MATCH_HPP
#define INTEREST_MATCH_HPP

#include "IMatchingAlgorithm.hpp"
#include <cmath>
#include <set>
#include <sstream>
#include <algorithm>
#include <cctype>

// OOP Pillar: Inheritance & Polymorphism — Implements the abstract matching interface using interest-vector similarity scoring.
class InterestMatch : public IMatchingAlgorithm {
public:
    MatchResult computeScore(const Student& student, const Alumni& alumni) override {
        MatchResult result;
        
        std::set<std::string> sTokens = tokenize(student.getInterests() + " " + student.getTargetRole());
        std::set<std::string> aTokens = tokenize(alumni.getDomain() + " " + alumni.getCurrentCompany());

        if (sTokens.empty() || aTokens.empty()) {
            result.score = 50.0;
            result.explanation = "Insufficient interest metadata; applying baseline similarity score.";
            return result;
        }

        std::vector<std::string> intersection;
        for (const auto& token : sTokens) {
            if (aTokens.find(token) != aTokens.end()) {
                intersection.push_back(token);
            }
        }

        // Compute Cosine / Jaccard similarity percentage
        double dotProduct = static_cast<double>(intersection.size());
        double magnitudeS = std::sqrt(static_cast<double>(sTokens.size()));
        double magnitudeA = std::sqrt(static_cast<double>(aTokens.size()));

        double cosineSim = (magnitudeS * magnitudeA > 0.0) ? (dotProduct / (magnitudeS * magnitudeA)) : 0.0;
        double percentage = cosineSim * 100.0;

        // Scale to a realistic mentorship score range
        if (percentage < 40.0 && !intersection.empty()) percentage = 55.0 + (percentage * 0.5);
        if (percentage > 98.0) percentage = 98.0;

        result.score = percentage;
        result.matchedItems = intersection;

        std::stringstream ss;
        if (!intersection.empty()) {
            ss << "Domain interest alignment (" << intersection.size() << "): ";
            for (size_t i = 0; i < intersection.size(); ++i) {
                ss << intersection[i];
                if (i + 1 < intersection.size()) ss << ", ";
            }
        } else {
            ss << "Diverse domain mentorship opportunity across " << alumni.getDomain() << " and " << student.getTargetRole() << ".";
        }
        result.explanation = ss.str();

        return result;
    }

private:
    static std::set<std::string> tokenize(const std::string& text) {
        std::set<std::string> tokens;
        std::string current;
        for (char c : text) {
            if (std::isalnum(static_cast<unsigned char>(c))) {
                current += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            } else {
                if (!current.empty() && current.length() > 2) { // ignore short tokens like 'an', 'in'
                    tokens.insert(current);
                }
                current.clear();
            }
        }
        if (!current.empty() && current.length() > 2) {
            tokens.insert(current);
        }
        return tokens;
    }
};

#endif // INTEREST_MATCH_HPP
