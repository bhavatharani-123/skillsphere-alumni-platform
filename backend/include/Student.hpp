#ifndef STUDENT_HPP
#define STUDENT_HPP

#include "Profile.hpp"
#include <string>
#include <vector>
#include <iostream>
#include <sstream>

// OOP Pillar: Inheritance & Polymorphism — Inherits common attributes from Profile while overriding displayDashboard() to present student-specific career goals and skill lists.
class Student : public Profile {
public:
    Student(int id, const std::string& name, const std::string& email, 
            const std::string& passwordHash, int gradYear, 
            const std::string& targetRole, const std::string& interests)
        : Profile(id, name, email, passwordHash, gradYear, "student"), 
          targetRole_(targetRole), interests_(interests) {}

    std::string getTargetRole() const { return targetRole_; }
    void setTargetRole(const std::string& role) { targetRole_ = role; }

    std::string getInterests() const { return interests_; }
    void setInterests(const std::string& interests) { interests_ = interests; }

    const std::vector<SkillItem>& getSkillList() const { return skillList_; }
    void addSkill(const SkillItem& skill) { skillList_.push_back(skill); }
    void setSkillList(const std::vector<SkillItem>& skills) { skillList_ = skills; }

    // OOP Pillar: Polymorphism — Overrides virtual function from Profile to customize dashboard output for students.
    void displayDashboard() const override {
        std::cout << "[Student Dashboard] Name: " << getName() 
                  << " | Target Role: " << targetRole_ 
                  << " | Interests: " << interests_ 
                  << " | Skills Count: " << skillList_.size() << std::endl;
    }

    std::string toJson() const override {
        std::stringstream ss;
        ss << "{\"id\":" << getId() << ",\"name\":\"" << escapeJson(getName()) << "\",\"email\":\"" << escapeJson(getEmail()) 
           << "\",\"gradYear\":" << getGradYear() << ",\"role\":\"" << escapeJson(getRole()) 
           << "\",\"targetRole\":\"" << escapeJson(targetRole_) << "\",\"interests\":\"" << escapeJson(interests_) << "\",\"skills\":[";
        for (size_t i = 0; i < skillList_.size(); ++i) {
            ss << "{\"name\":\"" << escapeJson(skillList_[i].name) << "\",\"proficiency\":\"" << escapeJson(skillList_[i].proficiency) << "\"}";
            if (i + 1 < skillList_.size()) ss << ",";
        }
        ss << "]}";
        return ss.str();
    }

private:
    std::string targetRole_;
    std::string interests_;
    std::vector<SkillItem> skillList_;
};

#endif // STUDENT_HPP
