#ifndef SKILL_MATCH_HPP
#define SKILL_MATCH_HPP

#include "IMatchingAlgorithm.hpp"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <cctype>

// OOP Pillar: Inheritance & Polymorphism — Implements the abstract matching interface using weighted technical skill overlap scoring.
class SkillMatch : public IMatchingAlgorithm {
public:
    MatchResult computeScore(const Student& student, const Alumni& alumni) override {
        MatchResult result;
        const auto& studentSkills = student.getSkillList();
        const auto& alumniSkills = alumni.getSkillList();

        if (studentSkills.empty()) {
            result.score = 50.0;
            result.explanation = "No student skills listed; default baseline score applied.";
            return result;
        }

        double totalPossibleWeight = 0.0;
        double achievedWeight = 0.0;
        std::vector<std::string> matchedSkills;

        for (const auto& sSkill : studentSkills) {
            double sWeight = static_cast<double>(sSkill.getWeight());
            totalPossibleWeight += sWeight;

            // Check if alumni possesses this skill (case-insensitive match)
            for (const auto& aSkill : alumniSkills) {
                if (toLowerCase(sSkill.name) == toLowerCase(aSkill.name)) {
                    double aWeight = static_cast<double>(aSkill.getWeight());
                    // If mentor proficiency is greater or equal, award full weight; otherwise 80%
                    if (aWeight >= sWeight) {
                        achievedWeight += sWeight;
                    } else {
                        achievedWeight += sWeight * 0.8;
                    }
                    matchedSkills.push_back(sSkill.name);
                    break;
                }
            }
        }

        double percentage = (totalPossibleWeight > 0.0) ? (achievedWeight / totalPossibleWeight) * 100.0 : 0.0;
        
        // Ensure score is within realistic bounds (e.g. minimum 35% for baseline mentorship compatibility)
        if (percentage < 35.0 && !matchedSkills.empty()) percentage = 35.0;
        if (percentage > 99.0) percentage = 99.0;
        
        result.score = percentage;
        result.matchedItems = matchedSkills;

        std::stringstream ss;
        if (!matchedSkills.empty()) {
            ss << "Overlapping skills (" << matchedSkills.size() << "): ";
            for (size_t i = 0; i < matchedSkills.size(); ++i) {
                ss << matchedSkills[i];
                if (i + 1 < matchedSkills.size()) ss << ", ";
            }
        } else {
            ss << "No direct skill overlap; recommendation based on general CS background.";
        }
        result.explanation = ss.str();

        return result;
    }

private:
    static std::string toLowerCase(const std::string& str) {
        std::string lower = str;
        std::transform(lower.begin(), lower.end(), lower.begin(),
                       [](unsigned char c){ return std::tolower(c); });
        return lower;
    }
};

#endif // SKILL_MATCH_HPP
