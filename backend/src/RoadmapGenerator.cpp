#include "RoadmapGenerator.hpp"
#include <sstream>
#include <algorithm>
#include <cctype>

std::string RoadmapMilestone::toJson() const {
    std::stringstream ss;
    ss << "{\"month\":" << month << ",\"title\":\"" << title << "\",\"description\":\"" << description << "\",\"focusSkills\":[";
    for (size_t i = 0; i < focusSkills.size(); ++i) {
        ss << "\"" << focusSkills[i] << "\"";
        if (i + 1 < focusSkills.size()) ss << ",";
    }
    ss << "],\"actionItems\":[";
    for (size_t i = 0; i < actionItems.size(); ++i) {
        ss << "\"" << actionItems[i] << "\"";
        if (i + 1 < actionItems.size()) ss << ",";
    }
    ss << "]}";
    return ss.str();
}

RoadmapGenerator::RoadmapGenerator(Database& db) : db_(db) {}
RoadmapGenerator::~RoadmapGenerator() = default;

static std::string toLower(const std::string& str) {
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return lower;
}

int RoadmapGenerator::proficiencyToScore(const std::string& prof) const {
    if (prof == "Advanced") return 3;
    if (prof == "Intermediate") return 2;
    return 1;
}

std::vector<RoleRequirement> RoadmapGenerator::fetchRequirementsForRole(const std::string& roleName) {
    std::vector<RoleRequirement> reqs;
    std::string sql = "SELECT role_name, required_skill, min_proficiency, priority_weight FROM role_requirements WHERE lower(role_name) = lower(?);";
    std::vector<std::string> params = { roleName };
    auto rows = db_.queryPrepared(sql, params);

    for (const auto& r : rows) {
        RoleRequirement req;
        req.roleName = r.at("role_name");
        req.skillName = r.at("required_skill");
        req.minProficiency = r.at("min_proficiency");
        req.priorityWeight = std::stoi(r.at("priority_weight"));
        reqs.push_back(req);
    }
    return reqs;
}

std::vector<RoadmapMilestone> RoadmapGenerator::generateRoadmap(const Student& student) {
    std::vector<RoleRequirement> reqs = fetchRequirementsForRole(student.getTargetRole());
    
    // Fallback if target role isn't explicitly in role_requirements
    if (reqs.empty()) {
        reqs = fetchRequirementsForRole("Backend Developer");
    }

    const auto& studentSkills = student.getSkillList();
    std::vector<RoleRequirement> missingCore;
    std::vector<RoleRequirement> missingImportant;
    std::vector<RoleRequirement> missingNice;
    std::vector<std::string> masteredSkills;

    for (const auto& req : reqs) {
        bool found = false;
        int currentScore = 0;
        for (const auto& sSkill : studentSkills) {
            if (toLower(sSkill.name) == toLower(req.skillName)) {
                found = true;
                currentScore = proficiencyToScore(sSkill.proficiency);
                break;
            }
        }

        int reqScore = proficiencyToScore(req.minProficiency);
        if (!found || currentScore < reqScore) {
            if (req.priorityWeight >= 3) {
                missingCore.push_back(req);
            } else if (req.priorityWeight == 2) {
                missingImportant.push_back(req);
            } else {
                missingNice.push_back(req);
            }
        } else {
            masteredSkills.push_back(req.skillName);
        }
    }

    std::vector<RoadmapMilestone> roadmap;

    // Month 1: Foundation & Mandatory Core Skills
    RoadmapMilestone m1;
    m1.month = 1;
    m1.title = "Core Foundations & Fundamental Gap Closure";
    m1.description = "Focus on mastering essential skills required for the " + student.getTargetRole() + " role.";
    for (const auto& mc : missingCore) {
        m1.focusSkills.push_back(mc.skillName + " (Target: " + mc.minProficiency + ")");
        m1.actionItems.push_back("Complete intensive tutorial series and practical exercises on " + mc.skillName + ".");
    }
    if (m1.focusSkills.empty()) {
        m1.focusSkills.push_back("Advanced Data Structures & Algorithms");
        m1.actionItems.push_back("Solve 30 LeetCode / competitive programming problems to strengthen problem-solving speed.");
    } else {
        m1.actionItems.push_back("Schedule 1-on-1 mentorship session with an Alumni specializing in " + student.getTargetRole() + ".");
    }
    roadmap.push_back(m1);

    // Month 2: Intermediate Competencies & Systems Architecture
    RoadmapMilestone m2;
    m2.month = 2;
    m2.title = "Specialized Role Competencies & System Design";
    m2.description = "Deepen technical expertise and build modular components aligning with industry expectations.";
    for (const auto& mi : missingImportant) {
        m2.focusSkills.push_back(mi.skillName + " (Target: " + mi.minProficiency + ")");
        m2.actionItems.push_back("Build a functional micro-project utilizing " + mi.skillName + " in a real-world scenario.");
    }
    if (m2.focusSkills.empty()) {
        m2.focusSkills.push_back("System Architecture & Concurrency");
        m2.actionItems.push_back("Design a scalable distributed service blueprint and review with your assigned mentor.");
    } else {
        m2.actionItems.push_back("Collaborate on open-source repositories related to " + student.getTargetRole() + " tools.");
    }
    roadmap.push_back(m2);

    // Month 3: Advanced Applications, Capstone Project & Mock Interviews
    RoadmapMilestone m3;
    m3.month = 3;
    m3.title = "Capstone Project, Portfolio Polish & Placement Simulation";
    m3.description = "Consolidate your acquired skills into a production-grade portfolio project and prepare for interviews.";
    for (const auto& mn : missingNice) {
        m3.focusSkills.push_back(mn.skillName + " (Target: " + mn.minProficiency + ")");
        m3.actionItems.push_back("Integrate " + mn.skillName + " features into your primary capstone repository.");
    }
    if (m3.focusSkills.empty()) {
        m3.focusSkills.push_back("High-Performance Optimization & CI/CD");
        m3.actionItems.push_back("Implement automated testing and performance profiling on your portfolio applications.");
    }
    m3.actionItems.push_back("Complete at least 5 timed SkillSphere placement simulations and conduct 2 mock technical interviews.");
    roadmap.push_back(m3);

    return roadmap;
}

std::string RoadmapGenerator::generateRoadmapJson(const Student& student) {
    auto milestones = generateRoadmap(student);
    std::stringstream ss;
    ss << "{\"role\":\"" << student.getTargetRole() << "\",\"milestones\":[";
    for (size_t i = 0; i < milestones.size(); ++i) {
        ss << milestones[i].toJson();
        if (i + 1 < milestones.size()) ss << ",";
    }
    ss << "]}";
    return ss.str();
}
