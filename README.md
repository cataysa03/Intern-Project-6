# Number Guessing Game - Internship Project 🎮

This is my internship project where I learned to build a C++ application with database integration and PDF generation capabilities. It's a simple number guessing game that stores scores in PostgreSQL and can generate PDF documentation.

## What I Learned 📚

- **C++ Programming**: Basic syntax, classes, functions, and file handling
- **Database Integration**: Connecting to PostgreSQL using libpqxx
- **Build Systems**: Using CMake to manage dependencies and compilation
- **PDF Generation**: Creating PDFs from text using PoDoFo library
- **Project Structure**: Organizing code into multiple files and headers

## Project Overview 🏗️

This is a number guessing game where:
- The computer picks a random number (1-100)
- You get 3 hints to help you guess
- Your score (number of attempts) is saved to a database
- You can view the best score achieved
- There's also a PDF utility for generating documentation

## Files in the Project 📁

- `number_guessing_game.cpp` - Main game file
- `game_logic.cpp/h` - Game logic and scoring
- `database.cpp/h` - Database connection and operations
- `database_config.h` - Database settings
- `pdf_utils.cpp/h` - PDF generation utilities
- `setup_database.sql` - Database table creation script
- `CMakeLists.txt` - Build configuration
- `install.sh` - Easy setup script

## Quick Start 🚀

### Prerequisites
- macOS with Homebrew (or Linux with package manager)
- Basic C++ knowledge
- PostgreSQL database

### Easy Installation
```bash
# Clone the repository
git clone <your-repo-url>
cd NumberGuessingGame

# Run the installation script (macOS)
./install.sh
```

### Manual Installation
```bash
# Install dependencies
brew install postgresql libpqxx podofo cmake

# Start PostgreSQL
brew services start postgresql

# Create database
createdb number_guessing_game

# Build the project
mkdir build && cd build
cmake .. && make
```

### Running the Game
```bash
# From the build directory
./bin/NumberGuessingGame
```

## How It Works 🔍

1. **Game Start**: Computer generates a random number
2. **Player Input**: You enter your guess
3. **Hints**: You get 3 hints during the game
4. **Scoring**: Number of attempts is recorded
5. **Database**: Score is saved with your name and date
6. **Leaderboard**: Best score is displayed

## Database Setup 🗄️

The game uses PostgreSQL to store scores. The `setup_database.sql` file creates the necessary table:

```sql
CREATE TABLE scores (
    id SERIAL PRIMARY KEY,
    attempts INTEGER NOT NULL,
    name VARCHAR(100) NOT NULL,
    date VARCHAR(20) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

## PDF Generation 📄

The PDF utility can create documentation from:
- Text content
- README files
- Code examples

## What I Struggled With 😅

- **CMake Configuration**: Getting the right library paths
- **Database Connection**: Understanding connection strings
- **Error Handling**: Proper exception handling in C++
- **Memory Management**: Avoiding memory leaks

## Future Improvements 🚀

- Add a graphical user interface
- Implement user authentication
- Add more game modes
- Create a web interface
- Add sound effects

## Notes for Other Students 📝

This project is intentionally kept simple to focus on learning fundamentals. Don't worry if the code isn't perfect - the goal is to understand the concepts and get something working!

## Dependencies 📦

- **libpqxx**: PostgreSQL C++ client library
- **PoDoFo**: PDF generation library
- **CMake**: Build system
- **PostgreSQL**: Database server

## License 📄

This is an educational project. Feel free to use and modify for learning purposes!

---

**Built during my internship to learn C++, databases, and project development** 🎓
