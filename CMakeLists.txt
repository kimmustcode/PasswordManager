cmake_minimum_required(VERSION 3.10)

# Project Name
project(PasswordManager VERSION 1.0)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Tell CMake to find Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Enable automatic conversion of Qt files
set(CMAKE_AUTOUIC ON) # Handles .ui files
set(CMAKE_AUTOMOC ON) # Handles Signals/Slots
set(CMAKE_AUTORCC ON) # Handles icons/images


set(CMAKE_EXE_LINKER_FLAGS "-static -static-libgcc -static-libstdc++")
# Define your executable and the files it uses
add_executable(PasswordManager 
    src/main.cpp 
    src/core/generator.cpp 
    src/core/encryption.cpp
    src/database/database.cpp
    src/ui/mainwindow.cpp
)

# Link the Qt6 libraries to your app
target_link_libraries(PasswordManager PRIVATE Qt6::Widgets)

# Tell CMake where to find the header
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Tell CMake where to find the library file
target_link_libraries(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/libsodium.a)

# Crucial for MinGW static linking
target_compile_definitions(${PROJECT_NAME} PRIVATE SODIUM_STATIC)

find_package(SQLite3 REQUIRED)
target_link_libraries(PasswordManager PRIVATE SQLite::SQLite3)