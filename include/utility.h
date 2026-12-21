#pragma once

// include header file
#include "project_setup.h"

// utility
namespace utility
{
    // variable
    enum class MESSAGE_TYPE
    {
        RESET,
        INFO,
        SUCCESS,
        FAILURE
    };

    inline const std::string password_mask = "********"; // shown instead of a password :: fixed length, so the real length stays hidden

    extern std::map<MESSAGE_TYPE, std::string> message_type_map;

    // functions
    void clearScreen();                                        // clear screen
    void pauseScreen();                                        // pause screen
    void header(std::string);                                  // header
    void showLine(std::vector<int>, std::vector<std::string>); // show headline
    void showMessage(MESSAGE_TYPE, std::string);               // show message
    void showOption(int, std::string);                         // show option
    void convertToLowerCase(std::string &);                    // convert strign into lowercase string
    void convertToWordCase(std::string &);                     // convert string into wordcase string
    void convertToUpperCase(std::string &);                    // convert string into uppercase
    void eraseWhiteSpace(std::string &);                       // erase white space

    void readLine(std::string &);                              // read a line from user (exits when input ends)
    void readPassword(std::string &);                          // read a password from user, showing * for each character
    void readRequired(const std::string &, std::string &);     // show prompt until a non-empty line is entered
    void readRequiredPassword(const std::string &, std::string &, size_t); // show prompt until a non-empty password (within the maximum length) is entered

    int parseInt(const std::string &);       // strict conversion :: throws if the text is not a whole number
    double parseDouble(const std::string &); // strict conversion :: throws if the text is not a finite number
    double roundMoney(double);               // round to 2 decimal places
    bool isBlank(const std::string &);       // check if string is empty or only has white spaces

    std::string getDateString(std::array<int, 3>, bool); // get date string
    std::string getTimeString(std::array<int, 3>, bool); // get time string
    std::string getFormattedDouble(double);              // get formatted double as string
    std::string getPreciseDouble(double);                // get double as string without losing digits (for storage)

    std::array<int, 3> getDateFromString(std::string); // get date from string
    std::array<int, 3> getTimeFromString(std::string); // get time from string
    std::array<int, 6> getCurrentDateTime();           // get current date & time

    std::string getCsvRow(const std::vector<std::string> &);      // join fields into a csv row
    std::vector<std::string> getLineData(const std::string &);    // split a csv row into fields
}
