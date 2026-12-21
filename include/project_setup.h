#pragma once

// include header files
#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>
#include <cstdint>
#include <ctime>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

// file handling
#include <fstream>
#include <sstream>
#include <filesystem>

// multi-threading
#include <thread>
#include <chrono>

// data-types
#include <string>
#include <array>
#include <map>
#include <vector>
#include <algorithm>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

// user-defined header files
#include "utility.h"

// namespace
namespace project_setup
{
    // variables
    extern std::string project_name;
    extern std::map<std::string, std::string> filenames;
    extern std::map<std::string, std::vector<std::string>> headlines;

    // binary password file
    enum class ACCOUNT_TYPE : std::int32_t
    {
        ADMIN = 1,
        EMPLOYEE = 2,
    };

    struct PasswordRecord // fixed-size record of the password file
    {
        std::int32_t account_type;
        std::int32_t account_id;
        char password[256]; // null-terminated
    };

    constexpr int admin_id = 1; // there is only one admin
    constexpr size_t max_password_length = sizeof(PasswordRecord::password) - 1;

    bool savePassword(ACCOUNT_TYPE, int, const std::string &);   // add or update password
    bool verifyPassword(ACCOUNT_TYPE, int, const std::string &); // check password
    std::string fetchPassword(ACCOUNT_TYPE, int);                // fetch password :: empty if not found
    std::map<int, std::string> fetchAllPasswords(ACCOUNT_TYPE);  // fetch passwords of all accounts :: id => password

    // functions
    bool fileSetup();                                          // setup files
    bool createNewFile(std::string, std::vector<std::string>); // create new file
    bool rewriteFile(const std::string &, const std::vector<std::string> &); // replace all rows of a file safely
    bool appendRow(const std::string &, const std::string &);                // append a row to a file
}
