#ifndef ROADMAP_GENERATOR_HPP
#define ROADMAP_GENERATOR_HPP

#include "Student.hpp"
#include "Database.hpp"
#include <string>
#include <vector>

struct RoleRequirement {
    std::string roleName;
    std::string skillName;
    std::string minProficiency;
    int priorityWeight; // 1: Nice to have, 2: Important, 3: Core/Mandatory
};

struct RoadmapMilestone {
    int month;
    std::string title;
    std::string description;
    std::vector<std::string> focusSkills;
    std::vector<std::string> actionItems;

    std::string toJson() const;
};

// OOP Pillar: Encapsulation — Encapsulates the algorithmic skill-gap analysis and milestone scheduling logic cleanly behind a simple generation interface.
class RoadmapGenerator {
public:
    explicit RoadmapGenerator(Database& db);
    ~RoadmapGenerator();

    // Compares student skills against role_requirements table and generates a month-by-month learning plan
    std::vector<RoadmapMilestone> generateRoadmap(const Student& student);
    
    // Helper to return serialized JSON for API endpoints
    std::string generateRoadmapJson(const Student& student);

private:
    Database& db_;
    
    std::vector<RoleRequirement> fetchRequirementsForRole(const std::string& roleName);
    int proficiencyToScore(const std::string& prof) const;
};

#endif // ROADMAP_GENERATOR_HPP
