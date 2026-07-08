#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <sqlite3.h>

// OOP Pillar: Encapsulation — Hides raw sqlite3 handles and memory lifecycle management inside a clean RAII wrapper class.

class Database {
public:
    explicit Database(const std::string& dbPath);
    ~Database();

    // Prevent copying to maintain strict ownership of database handle
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    // Executes a non-query SQL command (INSERT, UPDATE, DELETE, CREATE, PRAGMA)
    bool execute(const std::string& sql);

    // Executes a query and returns result rows as a vector of column_name->value maps
    std::vector<std::map<std::string, std::string>> query(const std::string& sql);

    // Executes a parameterized SQL query with string parameters
    std::vector<std::map<std::string, std::string>> queryPrepared(const std::string& sql, const std::vector<std::string>& params);
    
    // Executes a parameterized SQL statement (INSERT/UPDATE/DELETE) with string parameters
    bool executePrepared(const std::string& sql, const std::vector<std::string>& params);

    // Get last inserted row id
    int64_t getLastInsertId();

    // Initialize schema and seed from SQL files
    bool initFromSqlFile(const std::string& filePath);

private:
    sqlite3* dbHandle_;
    std::mutex dbMutex_;
    std::string dbPath_;
};

#endif // DATABASE_HPP
