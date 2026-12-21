// include header file
#include "../include/customer.h"

// setter :: sales id
void Customer::setSalesId(int sales_id)
{
    this->sales_id = sales_id;
}

// setter :: sales name
void Customer::setName(std::string name)
{
    utility::convertToWordCase(name);
    this->name = name;
}

// set customer by line data
bool Customer::setByLineData(std::vector<std::string> data)
{
    try
    {
        this->setSalesId(std::stoi(data.at(0)));
        this->setName(data.at(1));
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

// getter :: sales id
int Customer::getSalesId() const
{
    return this->sales_id;
}

// getter :: name
std::string Customer::getName() const
{
    return this->name;
}
