#ifndef MATCH_ENGINE_HPP
#define MATCH_ENGINE_HPP

#include "IMatchingAlgorithm.hpp"
#include "Student.hpp"
#include "Alumni.hpp"
#include <memory>
#include <vector>
#include <string>
#include <algorithm>

struct RankedMatch {
    Alumni alumni;
    double score;
    std::string explanation;
    std::vector<std::string> matchedSkills;

    std::string toJson() const;
};

// OOP Pillar: Composition — Owns and delegates scoring logic to an IMatchingAlgorithm interface via unique pointer, implementing the Strategy design pattern.
class MatchEngine {
public:
    explicit MatchEngine(std::unique_ptr<IMatchingAlgorithm> algorithm);
    ~MatchEngine();

    void setAlgorithm(std::unique_ptr<IMatchingAlgorithm> newAlgorithm);

    // Filters alumni list and ranks them against the student profile using the underlying strategy
    std::vector<RankedMatch> runMatching(
        const Student& student, 
        const std::vector<Alumni>& alumniList,
        const std::string& companyFilter = "",
        const std::string& locationFilter = "",
        const std::string& domainFilter = ""
    );

private:
    std::unique_ptr<IMatchingAlgorithm> algorithm_;
};

#endif // MATCH_ENGINE_HPP
