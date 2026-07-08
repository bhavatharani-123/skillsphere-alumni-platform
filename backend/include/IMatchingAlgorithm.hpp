#ifndef IMATCHING_ALGORITHM_HPP
#define IMATCHING_ALGORITHM_HPP

#include "Student.hpp"
#include "Alumni.hpp"
#include <string>
#include <vector>

struct MatchResult {
    double score; // Percentage match (0.0 to 100.0)
    std::string explanation; // Human-readable explanation of overlap
    std::vector<std::string> matchedItems;
};

// OOP Pillar: Abstraction — Establishes a contract via pure virtual interface without dictating the underlying scoring implementation.
class IMatchingAlgorithm {
public:
    virtual ~IMatchingAlgorithm() = default;
    
    // Pure virtual method to compute match percentage and explanation between a student and an alumni mentor
    virtual MatchResult computeScore(const Student& student, const Alumni& alumni) = 0;
};

#endif // IMATCHING_ALGORITHM_HPP
