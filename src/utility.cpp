// include header file
#include "../include/utility.h"

// variables
std::map<utility::MESSAGE_TYPE, std::string> utility::message_type_map = {
    {MESSAGE_TYPE::RESET, "\033[0m"},
    {MESSAGE_TYPE::INFO, "\033[33m"},
    {MESSAGE_TYPE::SUCCESS, "\033[32m"},
    {MESSAGE_TYPE::FAILURE, "\033[31m"},
};

// clear screen
void utility::clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// pause screen
void utility::pauseScreen()
{
    std::cout << std::flush;

#ifdef _WIN32
    if (_isatty(_fileno(stdin))) // nothing to wait for when input is redirected
    {
        _getch();
    }
#else
    if (isatty(STDIN_FILENO))
    {
        std::string buffer;
        utility::readLine(buffer);
    }
#endif
}

// read a line from user
void utility::readLine(std::string &str)
{
    // without this check, the menus would loop forever once the input ends
    if (!std::getline(std::cin, str))
    {
        std::cout << "\n";
        std::exit(0);
    }
}

// read a password from user, showing * for each character
void utility::readPassword(std::string &str)
{
    std::cout << std::flush;

#ifdef _WIN32
    if (!_isatty(_fileno(stdin))) // nothing to hide when input is redirected
    {
        utility::readLine(str);
        return;
    }

    auto readKey = []
    { return _getch(); };
#else
    termios old_settings;

    if (tcgetattr(STDIN_FILENO, &old_settings) != 0) // nothing to hide when input is redirected
    {
        utility::readLine(str);
        return;
    }

    // read key by key without showing the typed characters
    termios new_settings = old_settings;
    new_settings.c_lflag &= ~(ICANON | ECHO | ISIG);
    new_settings.c_cc[VMIN] = 1;
    new_settings.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

    auto readKey = []
    { return std::cin.get(); };
#endif

    str.clear();
    bool cancelled = false;

    while (true)
    {
        int key = readKey();

        if (key == '\r' || key == '\n')
        {
            break;
        }

        if (key == 3 || key == EOF) // ctrl + c or end of input
        {
            cancelled = true;
            break;
        }

#ifdef _WIN32
        if (key == 0 || key == 0xE0) // arrow & function keys send a second code
        {
            readKey();
            continue;
        }
#endif

        if (key == '\b' || key == 127) // backspace
        {
            if (!str.empty())
            {
                str.pop_back();
                std::cout << "\b \b" << std::flush;
            }
        }
        else if (key >= 32) // ignore other control characters
        {
            str += static_cast<char>(key);
            std::cout << '*' << std::flush;
        }
    }

#ifndef _WIN32
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
#endif

    std::cout << "\n";

    if (cancelled)
    {
        std::exit(0);
    }
}

// show prompt until a non-empty line is entered
void utility::readRequired(const std::string &prompt, std::string &str)
{
    while (true)
    {
        std::cout << prompt;
        utility::readLine(str);

        if (!utility::isBlank(str))
        {
            return;
        }

        utility::showMessage(MESSAGE_TYPE::FAILURE, "\nThis field is required!\n");
    }
}

// show prompt until a non-empty password is entered
void utility::readRequiredPassword(const std::string &prompt, std::string &str, size_t max_length)
{
    while (true)
    {
        std::cout << prompt;
        utility::readPassword(str);

        if (utility::isBlank(str))
        {
            utility::showMessage(MESSAGE_TYPE::FAILURE, "\nThis field is required!\n");
        }
        else if (str.length() > max_length)
        {
            utility::showMessage(MESSAGE_TYPE::FAILURE, "\nMaximum " + std::to_string(max_length) + " characters allowed!\n");
        }
        else
        {
            return;
        }
    }
}

// strict string to int conversion
int utility::parseInt(const std::string &str)
{
    size_t position = 0;
    int value = std::stoi(str, &position);

    if (!utility::isBlank(str.substr(position)))
    {
        throw std::invalid_argument("not a whole number");
    }

    return value;
}

// strict string to double conversion
double utility::parseDouble(const std::string &str)
{
    size_t position = 0;
    double value = std::stod(str, &position);

    if (!utility::isBlank(str.substr(position)) || !std::isfinite(value))
    {
        throw std::invalid_argument("not a number");
    }

    return value;
}

// round to 2 decimal places
double utility::roundMoney(double amount)
{
    return std::round(amount * 100.0) / 100.0;
}

// check if string is empty or only has white spaces
bool utility::isBlank(const std::string &str)
{
    return std::all_of(str.begin(), str.end(), [](unsigned char c)
                       { return std::isspace(c); });
}

// header
void utility::header(std::string title)
{
    const int total_dash = 50;

    int remaining_dash = 50 - title.length();

    utility::clearScreen();
    std::cout << std::string(total_dash, '=') << "\n";
    std::cout << std::setw(remaining_dash / 2) << "" << title << "\n";
    std::cout << std::string(total_dash, '=') << "\n\n";
}

// headline
void utility::showLine(std::vector<int> space, std::vector<std::string> data)
{
    int i = 0;
    std::cout << std::left;

    for (const auto &datum : data)
    {
        std::cout << std::setw(space[i++]) << datum;
    }

    std::cout << "\n";
}

// show message
void utility::showMessage(MESSAGE_TYPE type, std::string message)
{
    std::cout << message_type_map[type] << message << message_type_map[MESSAGE_TYPE::RESET];
}

// show options
void utility::showOption(int serial, std::string title)
{
    std::string serial_str = "[" + std::to_string(serial) + "]";
    std::cout << serial_str << " " << title << "\n";
}

// join fields into a csv row :: fields containing commas or quotes are quoted
std::string utility::getCsvRow(const std::vector<std::string> &fields)
{
    std::string row;

    for (size_t i = 0; i < fields.size(); i++)
    {
        if (i > 0)
        {
            row += ',';
        }

        if (fields[i].find_first_of(",\"") == std::string::npos)
        {
            row += fields[i];
            continue;
        }

        row += '"';
        for (char c : fields[i])
        {
            if (c == '"')
            {
                row += '"'; // escape quote by doubling it
            }
            row += c;
        }
        row += '"';
    }

    return row;
}

// split a csv row into fields :: empty fields are kept, including the last one
std::vector<std::string> utility::getLineData(const std::string &line)
{
    size_t start = 0;
    std::vector<std::string> data;

    while (true)
    {
        std::string cell;
        size_t end = std::string::npos;
        bool quoted = false;

        if (start < line.size() && line[start] == '"')
        {
            size_t i = start + 1;

            for (; i < line.size(); i++)
            {
                if (line[i] != '"')
                {
                    cell += line[i];
                }
                else if (i + 1 < line.size() && line[i + 1] == '"')
                {
                    cell += '"';
                    i++;
                }
                else
                {
                    // closing quote must be followed by a comma or the end of line
                    quoted = i + 1 == line.size() || line[i + 1] == ',';
                    end = i + 1;
                    break;
                }
            }
        }

        if (!quoted) // plain field
        {
            end = std::min(line.find(',', start), line.size());
            cell = line.substr(start, end - start);
        }

        data.push_back(cell);

        if (end >= line.size())
        {
            break;
        }

        start = end + 1;
    }

    return data;
}

// convert string into lowercase string
void utility::convertToLowerCase(std::string &str)
{
    std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c)
                   { return static_cast<char>(std::tolower(c)); });
}

// convert string into wordcase string
void utility::convertToWordCase(std::string &str)
{
    bool newWord = true; // Track if we’re at the start of a new word

    std::transform(str.begin(), str.end(), str.begin(), [&](unsigned char c)
                   {
                       if (std::isspace(c))
                       {
                           newWord = true; // Next character starts a new word
                           return c;
                       }

                       if (newWord)
                       {
                           newWord = false;
                           return static_cast<unsigned char>(std::toupper(c));
                       }

                       return static_cast<unsigned char>(std::tolower(c)); // lowercase rest
                   });
}

// convert string into uppercase
void utility::convertToUpperCase(std::string &str)
{
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c)
                   { return static_cast<char>(std::toupper(c)); });
}

// erase white space
void utility::eraseWhiteSpace(std::string &str)
{
    str.erase(std::remove_if(str.begin(), str.end(), [](unsigned char c)
                             { return std::isspace(c); }), str.end());
}

// get date string
std::string utility::getDateString(std::array<int, 3> date, bool adding)
{
    if (date[0] == 0)
    {
        return adding ? "" : "-";
    }
    else
    {
        std::string date_string = "";
        date_string.append(std::to_string(date[0]));
        date[1] < 10 ? date_string.append("-0") : date_string.append("-");
        date_string.append(std::to_string(date[1]));
        date[2] < 10 ? date_string.append("-0") : date_string.append("-");
        date_string.append(std::to_string(date[2]));

        return date_string;
    }
}

// get time string
std::string utility::getTimeString(std::array<int, 3> time, bool adding)
{
    if (time[0] < 0) // unknown time :: hour 0 is a valid time
    {
        return adding ? "" : "-";
    }
    else
    {
        std::string time_string = "";
        time[0] < 10 ? time_string.append("0") : time_string.append("");
        time_string.append(std::to_string(time[0]));
        time[1] < 10 ? time_string.append(":0") : time_string.append(":");
        time_string.append(std::to_string(time[1]));
        time[2] < 10 ? time_string.append(":0") : time_string.append(":");
        time_string.append(std::to_string(time[2]));

        return time_string;
    }
}

// get formatted double as string
std::string utility::getFormattedDouble(double dbl)
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << dbl;
    return oss.str();
}

// get double as string without losing digits
std::string utility::getPreciseDouble(double dbl)
{
    std::ostringstream oss;
    oss << std::setprecision(15) << dbl;
    return oss.str();
}

// get date from string
std::array<int, 3> utility::getDateFromString(std::string str)
{
    if (str == "")
    {
        return {0, 0, 0};
    }

    std::string cell;
    std::array<int, 3> data = {0, 0, 0};

    std::stringstream ss(str);

    std::getline(ss, cell, '-');
    data[0] = std::stoi(cell);

    std::getline(ss, cell, '-');
    data[1] = std::stoi(cell);

    std::getline(ss, cell, '-');
    data[2] = std::stoi(cell);

    return data;
}

// get time from string
std::array<int, 3> utility::getTimeFromString(std::string str)
{
    if (str == "")
    {
        return {-1, -1, -1}; // unknown time
    }

    std::string cell;
    std::array<int, 3> data = {0, 0, 0};

    std::stringstream ss(str);

    std::getline(ss, cell, ':');
    data[0] = std::stoi(cell);

    std::getline(ss, cell, ':');
    data[1] = std::stoi(cell);

    std::getline(ss, cell, ':');
    data[2] = std::stoi(cell);

    return data;
}

// get current date & time
std::array<int, 6> utility::getCurrentDateTime()
{
    std::array<int, 6> data;

    std::chrono::system_clock::time_point now = std::chrono::system_clock::now(); // get current time as a time_point

    std::time_t current_time = std::chrono::system_clock::to_time_t(now); // convert to time_t (for c-tyle representation)

    std::tm *local_time = std::localtime(&current_time); // convert to local time || convert to tm struct

    // std::cout << "Current date & time :: " << std::put_time(local_time, "%Y-%m-%d %H:%M:%S"); // print the formatted date & time

    data[0] = 1900 + local_time->tm_year; // date :: year
    data[1] = local_time->tm_mon + 1;     // date :: month
    data[2] = local_time->tm_mday;        // date :: day
    data[3] = local_time->tm_hour;        // time :: hour
    data[4] = local_time->tm_min;         // time :: minute
    data[5] = local_time->tm_sec;         // time :: second

    return data;
}
