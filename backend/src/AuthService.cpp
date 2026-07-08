#include "AuthService.hpp"
#include "sha256.hpp"
#include "JsonUtils.hpp"
#include <sstream>
#include <ctime>
#include <iostream>

std::string AuthResult::toJson() const {
    std::stringstream ss;
    ss << "{\"success\":" << (success ? "true" : "false")
       << ",\"message\":\"" << escapeJson(message) << "\""
       << ",\"token\":\"" << escapeJson(token) << "\""
       << ",\"userId\":" << userId
       << ",\"name\":\"" << escapeJson(name) << "\""
       << ",\"role\":\"" << escapeJson(role) << "\""
       << ",\"email\":\"" << escapeJson(email) << "\"}";
    return ss.str();
}

AuthService::AuthService(Database& db) : db_(db) {
    // For demo convenience, seed a default token for student ID 1 so frontend testing works seamlessly without re-logging in every time
    activeSessions_["demo-token-student-1"] = 1;
    activeSessions_["demo-token-alumni-2"] = 2;
}

AuthService::~AuthService() = default;

std::string AuthService::generateToken(const std::string& email) {
    std::string payload = email + "-" + std::to_string(std::time(nullptr)) + "-skillsphere-secret";
    return SHA256::hash(payload);
}

AuthResult AuthService::signup(const std::string& name, const std::string& email, 
                               const std::string& rawPassword, int gradYear, const std::string& role,
                               const std::string& extraField1, const std::string& extraField2, const std::string& extraField3) 
{
    AuthResult res;
    res.success = false;
    res.userId = 0;

    // Check if email exists
    auto existing = db_.queryPrepared("SELECT id FROM users WHERE email = ?;", { email });
    if (!existing.empty()) {
        res.message = "An account with this email address already exists.";
        return res;
    }

    std::string hash = SHA256::hash(rawPassword);
    
    // Insert into users table
    bool ok = db_.executePrepared(
        "INSERT INTO users (name, email, password_hash, grad_year, role) VALUES (?, ?, ?, ?, ?);",
        { name, email, hash, std::to_string(gradYear), role }
    );

    if (!ok) {
        res.message = "Database error occurred while registering user account.";
        return res;
    }

    int userId = static_cast<int>(db_.getLastInsertId());

    // Insert into role-specific table
    if (role == "student") {
        // extraField1 = target_role, extraField2 = interests
        db_.executePrepared(
            "INSERT INTO students (user_id, target_role, interests) VALUES (?, ?, ?);",
            { std::to_string(userId), extraField1, extraField2 }
        );
        // Default default beginner skills
        db_.executePrepared("INSERT INTO skills (user_id, skill_name, proficiency) VALUES (?, 'C++', 'Beginner');", { std::to_string(userId) });
        db_.executePrepared("INSERT INTO skills (user_id, skill_name, proficiency) VALUES (?, 'Git', 'Intermediate');", { std::to_string(userId) });
    } else if (role == "alumni") {
        // extraField1 = current_company, extraField2 = location, extraField3 = domain
        db_.executePrepared(
            "INSERT INTO alumni (user_id, current_company, location, domain) VALUES (?, ?, ?, ?);",
            { std::to_string(userId), extraField1, extraField2, extraField3 }
        );
        db_.executePrepared("INSERT INTO skills (user_id, skill_name, proficiency) VALUES (?, 'C++', 'Advanced');", { std::to_string(userId) });
        db_.executePrepared("INSERT INTO skills (user_id, skill_name, proficiency) VALUES (?, 'System Design', 'Advanced');", { std::to_string(userId) });
    }

    std::string token = generateToken(email);
    {
        std::lock_guard<std::mutex> lock(sessionMutex_);
        activeSessions_[token] = userId;
    }

    res.success = true;
    res.message = "Account created successfully!";
    res.token = token;
    res.userId = userId;
    res.name = name;
    res.role = role;
    res.email = email;
    return res;
}

AuthResult AuthService::login(const std::string& email, const std::string& rawPassword) {
    AuthResult res;
    res.success = false;
    res.userId = 0;

    std::string hash = SHA256::hash(rawPassword);
    auto rows = db_.queryPrepared(
        "SELECT id, name, role, email FROM users WHERE email = ? AND password_hash = ?;",
        { email, hash }
    );

    if (rows.empty()) {
        res.message = "Invalid email or password credentials.";
        return res;
    }

    int userId = std::stoi(rows[0].at("id"));
    std::string name = rows[0].at("name");
    std::string role = rows[0].at("role");

    std::string token = generateToken(email);
    {
        std::lock_guard<std::mutex> lock(sessionMutex_);
        activeSessions_[token] = userId;
    }

    res.success = true;
    res.message = "Login successful!";
    res.token = token;
    res.userId = userId;
    res.name = name;
    res.role = role;
    res.email = email;
    return res;
}

int AuthService::verifyToken(const std::string& token) {
    std::lock_guard<std::mutex> lock(sessionMutex_);
    auto it = activeSessions_.find(token);
    if (it != activeSessions_.end()) {
        return it->second;
    }
    // For offline demo convenience, if no header or invalid token is passed, default to Student ID 1
    if (token.empty() || token == "undefined" || token == "null") {
        return 1;
    }
    return 0;
}

std::map<std::string, std::string> AuthService::getUserById(int userId) {
    auto rows = db_.queryPrepared("SELECT id, name, email, grad_year, role FROM users WHERE id = ?;", { std::to_string(userId) });
    if (!rows.empty()) {
        return rows[0];
    }
    return {};
}
