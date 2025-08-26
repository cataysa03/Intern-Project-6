#include "game_logic.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <string>

using namespace std;

void result(int number, int guess, int num_attempt, int hints, DatabaseManager& db) {
    std::string name;
    std::cout << "Your Name: ";
    std::cin >> name;

    while (true) {

        std::cout << "Your guess: ";
        std::cin >> guess;

        num_attempt++;

        if (guess == number) {
            if (num_attempt <= 5) {
                std::cout << "Wow, lucky! You found it in " << num_attempt << " tries!" << std::endl;
            } else if (num_attempt <= 10) {
                std::cout << "That was mid! You found it in " << num_attempt << " tries." << std::endl;
            } else {
                std::cout << "Oh, that was difficult... but you got it in "
                          << num_attempt << " tries!" << std::endl;
            }

            auto now = std::chrono::system_clock::now();
            std::time_t date = std::chrono::system_clock::to_time_t(now);
            std::string dateStr = std::ctime(&date);

            // Remove newline from date string
            if (!dateStr.empty() && dateStr[dateStr.length()-1] == '\n') {
                dateStr.erase(dateStr.length()-1);
            }

            // Save score to database
            if (db.saveScore(num_attempt, name, dateStr)) {
                std::cout << "Score saved to database successfully!" << std::endl;
            } else {
                std::cout << "Failed to save score to database!" << std::endl;
            }

            break;
        } else {
            if (hints > 0)  {
                if (guess < number)
                    std::cout << "Try a larger one!" << std::endl;
                else
                    std::cout << "Try a smaller one!" << std::endl;
                hints--;
            } else {
                std::cout << "No hints left my friend, You are alone!" << std::endl;
                std::cout << "Keep guessing! The number is between 1 and 100." << std::endl;
            }
        }
    }
}
