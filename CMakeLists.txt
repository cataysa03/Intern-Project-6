cmake_minimum_required(VERSION 3.10)
project(NumberGuessingGame VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include directories for Homebrew packages
include_directories(/opt/homebrew/include)

# Library directories
link_directories(/opt/homebrew/lib)

# Main game executable
add_executable(NumberGuessingGame 
    number_guessing_game.cpp 
    database.cpp 
    game_logic.cpp
)

# PDF generator executable
add_executable(PDFUtils 
    pdf_utils.cpp
)

# Link libraries for main game (libpqxx includes PostgreSQL dependencies)
target_link_libraries(NumberGuessingGame PRIVATE pqxx)

# Link libraries for PDF generator (requires PoDoFo)
target_link_libraries(PDFUtils PRIVATE podofo)

# Set compiler flags for better compatibility
set_target_properties(NumberGuessingGame PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

set_target_properties(PDFUtils PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)
