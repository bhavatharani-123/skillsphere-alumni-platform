#ifndef ALUMNI_HPP
#define ALUMNI_HPP

#include "Profile.hpp"
#include <string>
#include <vector>
#include <iostream>
#include <sstream>

// OOP Pillar: Inheritance & Polymorphism — Extends Profile with industry mentorship fields (company, location, domain) and customizes dashboard display.
class Alumni : public Profile {
public:
    Alumni(int id, const std::string& name, const std::string& email, 
           const std::string& passwordHash, int gradYear, 
           const std::string& currentCompany, const std::string& location, const std::string& domain)
        : Profile(id, name, email, passwordHash, gradYear, "alumni"), 
          currentCompany_(currentCompany), location_(location), domain_(domain) {}

    std::string getCurrentCompany() const { return currentCompany_; }
    void setCurrentCompany(const std::string& comp) { currentCompany_ = comp; }

    std::string getLocation() const { return location_; }
    void setLocation(const std::string& loc) { location_ = loc; }

    std::string getDomain() const { return domain_; }
    void setDomain(const std::string& dom) { domain_ = dom; }

    const std::vector<SkillItem>& getSkillList() const { return skillList_; }
    void addSkill(const SkillItem& skill) { skillList_.push_back(skill); }
    void setSkillList(const std::vector<SkillItem>& skills) { skillList_ = skills; }

    // OOP Pillar: Polymorphism — Overrides virtual function from Profile to customize dashboard output for alumni mentors.
    void displayDashboard() const override {
        std::cout << "[Alumni Dashboard] Mentor: " << getName() 
                  << " | Company: " << currentCompany_ 
                  << " | Domain: " << domain_ 
                  << " | Location: " << location_ << std::endl;
    }

    std::string toJson() const override {
        std::stringstream ss;
        ss << "{\"id\":" << getId() << ",\"name\":\"" << escapeJson(getName()) << "\",\"email\":\"" << escapeJson(getEmail()) 
           << "\",\"gradYear\":" << getGradYear() << ",\"role\":\"" << escapeJson(getRole()) 
           << "\",\"currentCompany\":\"" << escapeJson(currentCompany_) << "\",\"location\":\"" << escapeJson(location_) 
           << "\",\"domain\":\"" << escapeJson(domain_) << "\",\"skills\":[";
        for (size_t i = 0; i < skillList_.size(); ++i) {
            ss << "{\"name\":\"" << escapeJson(skillList_[i].name) << "\",\"proficiency\":\"" << escapeJson(skillList_[i].proficiency) << "\"}";
            if (i + 1 < skillList_.size()) ss << ",";
        }
        ss << "]}";
        return ss.str();
    }

private:
    std::string currentCompany_;
    std::string location_;
    std::string domain_;
    std::vector<SkillItem> skillList_;
};

#endif // ALUMNI_HPP
