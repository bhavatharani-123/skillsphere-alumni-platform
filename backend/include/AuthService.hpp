#ifndef AUTH_SERVICE_HPP
#define AUTH_SERVICE_HPP

#include "Database.hpp"
#include <string>
#include <map>
#include <mutex>
#include <memory>

struct AuthResult {
    bool success;
    std::string message;
    std::string token;
    int userId;
    std::string name;
    std::string role;
    std::string email;

    std::string toJson() const;
};

// OOP Pillar: Encapsulation — Encapsulates user authentication, password cryptographic hashing, and session lifecycle management within a secure service layer.
class AuthService {
public:
    explicit AuthService(Database& db);
    ~AuthService();

    // Registers a new user (student or alumni) and issues a session token
    AuthResult signup(const std::string& name, const std::string& email, 
                      const std::string& rawPassword, int gradYear, const std::string& role,
                      const std::string& extraField1, const std::string& extraField2, const std::string& extraField3);

    // Authenticates user credentials against stored SHA-256 hash and issues a token
    AuthResult login(const std::string& email, const std::string& rawPassword);

    // Validates token and returns authenticated user_id (or 0 if invalid)
    int verifyToken(const std::string& token);

    // Get user details by ID
    std::map<std::string, std::string> getUserById(int userId);

private:
    Database& db_;
    std::map<std::string, int> activeSessions_; // token -> user_id
    std::mutex sessionMutex_;

    std::string generateToken(const std::string& email);
};

#endif // AUTH_SERVICE_HPP
