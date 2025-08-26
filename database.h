#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <pqxx/pqxx>
#include <vector>

struct Score {
    int attempts;
    std::string name;
    std::string date;
};

class DatabaseManager {
private:
    pqxx::connection* conn;
    std::string connection_string;

public:
    DatabaseManager(const std::string& dbname, const std::string& user, 
                   const std::string& password = "", const std::string& host = "localhost", 
                   const std::string& port = "5432");
    ~DatabaseManager();
    
    bool isConnected();
    bool initializeDatabase();
    bool saveScore(int attempts, const std::string& name, const std::string& date);
    std::vector<Score> getScores();
    Score getBestScore();
    void closeConnection();
};

#endif // DATABASE_H
