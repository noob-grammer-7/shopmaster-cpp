// include header file
#include "../include/admin.h"

// setter :: name
void Admin::setName(std::string name)
{
    utility::convertToWordCase(name);
    this->name = name;
}

// setter :: username
void Admin::setUsername(std::string username)
{
    utility::eraseWhiteSpace(username);
    utility::convertToLowerCase(username);
    this->username = username;
}

// setter :: password
void Admin::setPassword(std::string password)
{
    this->password = password;
}

// set by line data
bool Admin::setByLineData(std::vector<std::string> data)
{
    try
    {
        this->username = data.at(0);
        this->name = data.at(1);
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

// getters
// getter :: username
std::string Admin::getUsername() const
{
    return this->username;
}

// getter :: password
std::string Admin::getPassword() const
{
    return this->password;
}

// getter :: name
std::string Admin::getName() const
{
    return this->name;
}
