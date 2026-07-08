#ifndef PROFILE_HPP
#define PROFILE_HPP

#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include "JsonUtils.hpp"

// Skill struct representing a user's technical skill and proficiency level
struct SkillItem {
    std::string name;
    std::string proficiency; // "Beginner", "Intermediate", "Advanced"
    
    int getWeight() const {
        if (proficiency == "Advanced") return 3;
        if (proficiency == "Intermediate") return 2;
        return 1;
    }
};

// OOP Pillar: Encapsulation — Keeps user attributes private and controls modification and access through public getters and setters.
class Profile {
public:
    Profile(int id, const std::string& name, const std::string& email, 
            const std::string& passwordHash, int gradYear, const std::string& role)
        : id_(id), name_(name), email_(email), passwordHash_(passwordHash), 
          gradYear_(gradYear), role_(role) {}

    virtual ~Profile() = default;

    // Getters
    int getId() const { return id_; }
    std::string getName() const { return name_; }
    std::string getEmail() const { return email_; }
    std::string getPasswordHash() const { return passwordHash_; }
    int getGradYear() const { return gradYear_; }
    std::string getRole() const { return role_; }

    // Setters
    void setName(const std::string& name) { name_ = name; }
    void setEmail(const std::string& email) { email_ = email; }
    void setPasswordHash(const std::string& hash) { passwordHash_ = hash; }
    void setGradYear(int year) { gradYear_ = year; }

    // OOP Pillar: Polymorphism — Virtual function intended to be overridden by Student and Alumni subclasses for tailored dashboard display.
    virtual void displayDashboard() const {
        std::cout << "[Profile Dashboard] ID: " << id_ << " | Name: " << name_ 
                  << " | Role: " << role_ << " | Grad Year: " << gradYear_ << std::endl;
    }

    // Helper for API serialization
    virtual std::string toJson() const {
        std::stringstream ss;
        ss << "{\"id\":" << id_ << ",\"name\":\"" << escapeJson(name_) << "\",\"email\":\"" << escapeJson(email_) 
           << "\",\"gradYear\":" << gradYear_ << ",\"role\":\"" << escapeJson(role_) << "\"}";
        return ss.str();
    }

private:
    int id_;
    std::string name_;
    std::string email_;
    std::string passwordHash_;
    int gradYear_;
    std::string role_;
};

#endif // PROFILE_HPP
