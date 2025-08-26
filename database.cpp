#include "database.h"
#include <iostream>
#include <sstream>

DatabaseManager::DatabaseManager(const std::string& dbname, const std::string& user, 
                               const std::string& password, const std::string& host, 
                               const std::string& port) {
    // Build connection string
    std::ostringstream oss;
    oss << "dbname=" << dbname 
        << " user=" << user;
    
    if (!password.empty()) {
        oss << " password=" << password;
    }
    
    if (host != "localhost") {
        oss << " host=" << host;
    }
    
    if (port != "5432") {
        oss << " port=" << port;
    }
    
    connection_string = oss.str();
    conn = nullptr;
    
    try {
        conn = new pqxx::connection(connection_string);
        std::cout << "Connected to PostgreSQL database successfully!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed to connect to database: " << e.what() << std::endl;
        conn = nullptr;
    }
}

DatabaseManager::~DatabaseManager() {
    closeConnection();
}

bool DatabaseManager::isConnected() {
    return conn != nullptr && conn->is_open();
}

bool DatabaseManager::initializeDatabase() {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return false;
    }
    
    try {
        pqxx::work txn(*conn);
        
        // Create scores table if it doesn't exist
        const std::string create_table_sql = R"(
            CREATE TABLE IF NOT EXISTS scores (
                id SERIAL PRIMARY KEY,
                attempts INTEGER NOT NULL,
                name VARCHAR(100) NOT NULL,
                date VARCHAR(100) NOT NULL,
                created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
            )
        )";
        
        txn.exec(create_table_sql);
        txn.commit();
        
        std::cout << "Database initialized successfully!" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize database: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::saveScore(int attempts, const std::string& name, const std::string& date) {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return false;
    }
    
    try {
        pqxx::work txn(*conn);
        
        const std::string insert_sql = 
            "INSERT INTO scores (attempts, name, date) VALUES ($1, $2, $3)";
        
        txn.exec_params(insert_sql, attempts, name, date);
        txn.commit();
        
        std::cout << "Score saved successfully!" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Failed to save score: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Score> DatabaseManager::getScores() {
    std::vector<Score> scores;
    
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return scores;
    }
    
    try {
        pqxx::work txn(*conn);
        
        const std::string select_sql = 
            "SELECT attempts, name, date FROM scores ORDER BY attempts ASC, created_at DESC";
        
        pqxx::result result = txn.exec(select_sql);
        
        for (const auto& row : result) {
            Score score;
            score.attempts = row[0].as<int>();
            score.name = row[1].as<std::string>();
            score.date = row[2].as<std::string>();
            scores.push_back(score);
        }
        
        txn.commit();
        
    } catch (const std::exception& e) {
        std::cerr << "Failed to get scores: " << e.what() << std::endl;
    }
    
    return scores;
}

Score DatabaseManager::getBestScore() {
    Score bestScore;
    bestScore.attempts = -1; // Indicates no score found
    
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return bestScore;
    }
    
    try {
        pqxx::work txn(*conn);
        
        const std::string select_sql = 
            "SELECT attempts, name, date FROM scores ORDER BY attempts ASC, created_at DESC LIMIT 1";
        
        pqxx::result result = txn.exec(select_sql);
        
        if (!result.empty()) {
            const auto& row = result[0];
            bestScore.attempts = row[0].as<int>();
            bestScore.name = row[1].as<std::string>();
            bestScore.date = row[2].as<std::string>();
        }
        
        txn.commit();
        
    } catch (const std::exception& e) {
        std::cerr << "Failed to get best score: " << e.what() << std::endl;
    }
    
    return bestScore;
}

void DatabaseManager::closeConnection() {
    if (conn != nullptr) {
        if (conn->is_open()) {
            conn->close();
        }
        delete conn;
        conn = nullptr;
    }
}
