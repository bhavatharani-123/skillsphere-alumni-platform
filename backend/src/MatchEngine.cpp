#include "MatchEngine.hpp"
#include "JsonUtils.hpp"
#include <sstream>
#include <iomanip>
#include <cctype>

std::string RankedMatch::toJson() const {
    std::stringstream ss;
    ss << "{\"alumni\":" << alumni.toJson() 
       << ",\"score\":" << std::fixed << std::setprecision(1) << score 
       << ",\"explanation\":\"" << escapeJson(explanation) << "\",\"matchedSkills\":[";
    for (size_t i = 0; i < matchedSkills.size(); ++i) {
        ss << "\"" << escapeJson(matchedSkills[i]) << "\"";
        if (i + 1 < matchedSkills.size()) ss << ",";
    }
    ss << "]}";
    return ss.str();
}

MatchEngine::MatchEngine(std::unique_ptr<IMatchingAlgorithm> algorithm)
    : algorithm_(std::move(algorithm)) {}

MatchEngine::~MatchEngine() = default;

void MatchEngine::setAlgorithm(std::unique_ptr<IMatchingAlgorithm> newAlgorithm) {
    algorithm_ = std::move(newAlgorithm);
}

static std::string toLower(const std::string& str) {
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return lower;
}

std::vector<RankedMatch> MatchEngine::runMatching(
    const Student& student, 
    const std::vector<Alumni>& alumniList,
    const std::string& companyFilter,
    const std::string& locationFilter,
    const std::string& domainFilter) 
{
    std::vector<RankedMatch> ranked;

    for (const auto& alumni : alumniList) {
        // Apply Filters (case-insensitive substring match)
        if (!companyFilter.empty() && toLower(alumni.getCurrentCompany()).find(toLower(companyFilter)) == std::string::npos) {
            continue;
        }
        if (!locationFilter.empty() && toLower(alumni.getLocation()).find(toLower(locationFilter)) == std::string::npos) {
            continue;
        }
        if (!domainFilter.empty() && toLower(alumni.getDomain()).find(toLower(domainFilter)) == std::string::npos) {
            continue;
        }

        MatchResult res = algorithm_->computeScore(student, alumni);
        
        ranked.push_back(RankedMatch{alumni, res.score, res.explanation, res.matchedItems});
    }

    // Sort descending by match score
    std::sort(ranked.begin(), ranked.end(), [](const RankedMatch& a, const RankedMatch& b) {
        return a.score > b.score;
    });

    return ranked;
}
