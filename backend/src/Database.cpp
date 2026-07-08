#include "Database.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

Database::Database(const std::string& dbPath) : dbHandle_(nullptr), dbPath_(dbPath) {
    int rc = sqlite3_open(dbPath_.c_str(), &dbHandle_);
    if (rc != SQLITE_OK) {
        std::string err = sqlite3_errmsg(dbHandle_);
        sqlite3_close(dbHandle_);
        throw std::runtime_error("Failed to open SQLite database at " + dbPath + ": " + err);
    }
    execute("PRAGMA foreign_keys = ON;");
}

Database::~Database() {
    if (dbHandle_) {
        sqlite3_close(dbHandle_);
        dbHandle_ = nullptr;
    }
}

bool Database::execute(const std::string& sql) {
    std::lock_guard<std::mutex> lock(dbMutex_);
    char* errMsg = nullptr;
    int rc = sqlite3_exec(dbHandle_, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "[Database Error] SQL: " << sql << " | Error: " << (errMsg ? errMsg : "Unknown") << std::endl;
        if (errMsg) sqlite3_free(errMsg);
        return false;
    }
    return true;
}

std::vector<std::map<std::string, std::string>> Database::query(const std::string& sql) {
    std::lock_guard<std::mutex> lock(dbMutex_);
    std::vector<std::map<std::string, std::string>> results;
    sqlite3_stmt* stmt = nullptr;

    int rc = sqlite3_prepare_v2(dbHandle_, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "[Database Query Error] SQL: " << sql << " | Error: " << sqlite3_errmsg(dbHandle_) << std::endl;
        return results;
    }

    int colCount = sqlite3_column_count(stmt);
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        std::map<std::string, std::string> row;
        for (int i = 0; i < colCount; ++i) {
            const char* colName = sqlite3_column_name(stmt, i);
            const char* colText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));
            row[colName ? colName : ""] = colText ? colText : "";
        }
        results.push_back(row);
    }

    sqlite3_finalize(stmt);
    return results;
}

std::vector<std::map<std::string, std::string>> Database::queryPrepared(const std::string& sql, const std::vector<std::string>& params) {
    std::lock_guard<std::mutex> lock(dbMutex_);
    std::vector<std::map<std::string, std::string>> results;
    sqlite3_stmt* stmt = nullptr;

    int rc = sqlite3_prepare_v2(dbHandle_, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "[Database Prepared Query Error] SQL: " << sql << " | Error: " << sqlite3_errmsg(dbHandle_) << std::endl;
        return results;
    }

    for (size_t i = 0; i < params.size(); ++i) {
        sqlite3_bind_text(stmt, static_cast<int>(i + 1), params[i].c_str(), -1, SQLITE_TRANSIENT);
    }

    int colCount = sqlite3_column_count(stmt);
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        std::map<std::string, std::string> row;
        for (int i = 0; i < colCount; ++i) {
            const char* colName = sqlite3_column_name(stmt, i);
            const char* colText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));
            row[colName ? colName : ""] = colText ? colText : "";
        }
        results.push_back(row);
    }

    sqlite3_finalize(stmt);
    return results;
}

bool Database::executePrepared(const std::string& sql, const std::vector<std::string>& params) {
    std::lock_guard<std::mutex> lock(dbMutex_);
    sqlite3_stmt* stmt = nullptr;

    int rc = sqlite3_prepare_v2(dbHandle_, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "[Database Prepared Execute Error] SQL: " << sql << " | Error: " << sqlite3_errmsg(dbHandle_) << std::endl;
        return false;
    }

    for (size_t i = 0; i < params.size(); ++i) {
        sqlite3_bind_text(stmt, static_cast<int>(i + 1), params[i].c_str(), -1, SQLITE_TRANSIENT);
    }

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE && rc != SQLITE_ROW && rc != SQLITE_OK) {
        std::cerr << "[Database Step Error] Error: " << sqlite3_errmsg(dbHandle_) << std::endl;
        return false;
    }
    return true;
}

int64_t Database::getLastInsertId() {
    std::lock_guard<std::mutex> lock(dbMutex_);
    return sqlite3_last_insert_rowid(dbHandle_);
}

bool Database::initFromSqlFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "[Database Init Error] Could not open SQL file: " << filePath << std::endl;
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string sql = buffer.str();
    return execute(sql);
}
