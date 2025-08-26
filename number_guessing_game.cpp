#include <iostream>
#include <cstdlib>
#include <ctime>
#include "database.h"
#include "database_config.h"
#include "game_logic.h"

using namespace std;

int main(){
    // Initialize random seed
    srand(time(0));
    
    // Initialize database connection using configuration
    DatabaseManager db(DB_NAME, DB_USER, DB_PASSWORD, DB_HOST, DB_PORT);
    
    if (!db.isConnected()) {
        cout << "Failed to connect to database!" << endl;
        cout << "Make sure PostgreSQL is running and the database '" << DB_NAME << "' exists." << endl;
        cout << "You may need to create the database first: CREATE DATABASE " << DB_NAME << ";" << endl;
        return 1;
    }
    
    // Initialize database tables
    if (!db.initializeDatabase()) {
        cout << "Failed to initialize database." << endl;
        return 1;
    }
    
    // Get best score for display
    Score bestScore = db.getBestScore();
    
    cout << "Welcome to the Number Guessing Game!" << endl;
    cout << "I'm thinking of a number between 1 and 100." << endl;
    cout << "You have 3 hints to help you find it!" << endl;
    cout << "------------" << endl;
    
    if (bestScore.attempts == -1) {
        cout << "There is no score yet. Be the first to play!" << endl;
    } else {
        cout << "The Best Score Is: " << bestScore.attempts << "  Name: " << bestScore.name << "  Date: " << bestScore.date << endl;
    }
    cout << "------------" << endl;
    cout << "Let's start!" << endl;
    
    int number = rand() %100 + 1;
    int guess = 0;  // Initialize guess variable
    int num_attemp = 0;
    int hints = 3;
    

    
    // Call the game logic function
    result(number, guess, num_attemp, hints, db);
    
    return 0;
}
