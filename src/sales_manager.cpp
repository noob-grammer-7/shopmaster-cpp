// include header file
#include "../include/sales_manager.h"
#include "../include/product_manager.h"
#include "../include/customer_manager.h"

// add new sales
bool SalesManager::add(Sales sales)
{
    std::string row = utility::getCsvRow({
        std::to_string(sales.getSalesId()),
        std::to_string(sales.getEmployeeId()),
        utility::getPreciseDouble(sales.getNetAmount()),
        utility::getPreciseDouble(sales.getDiscount()),
        utility::getPreciseDouble(sales.getGrossAmount()),
        utility::getPreciseDouble(sales.getTender()),
        utility::getPreciseDouble(sales.getChange()),
        utility::getDateString(sales.getDate(), true),
        utility::getTimeString(sales.getTime(), true),
    });

    return project_setup::appendRow(project_setup::filenames["sales"], row);
}

// generate sales id
int SalesManager::generateId()
{
    std::ifstream fin(project_setup::filenames["sales"]);

    if (!fin)
    {
        return 1;
    }

    int id = 1;

    std::string line;

    std::getline(fin, line); // skip heading

    while (std::getline(fin, line))
    {
        Sales sales;
        std::vector<std::string> data = utility::getLineData(line);

        if (sales.setByLineData(data))
        {
            if (sales.getSalesId() >= id)
            {
                id = sales.getSalesId() + 1;
            }
        }
    }

    return id;
}

// get sales by sales id
bool SalesManager::fetchSalesReportById(int sales_id, Sales &sales)
{
    std::ifstream fin(project_setup::filenames["sales"]);

    if (!fin)
    {
        return false;
    }

    bool found = false;

    std::string line;

    std::getline(fin, line); // skip heading

    while (std::getline(fin, line))
    {
        Sales temp_sales;
        std::vector<std::string> data = utility::getLineData(line);

        if (temp_sales.setByLineData(data))
        {
            if (temp_sales.getSalesId() == sales_id)
            {
                sales = temp_sales;
                found = true;
                break;
            }
        }
    }

    return found;
}

// fetch sales by customer name
std::vector<Sales> SalesManager::fetchSalesReportsByCustomerName(std::string target_name)
{
    std::string name;

    std::vector<Sales> list;
    std::vector<Sales> all_sales = SalesManager::fetchSalesReports(0, 0, 0);

    std::vector<Customer> all_customers = CustomerManager::fetchAllCustomers();

    utility::convertToLowerCase(target_name); // convert targeted customer name into lowercase

    for (Sales sales : all_sales)
    {
        for (Customer customer : all_customers)
        {
            if (customer.getSalesId() == sales.getSalesId())
            {
                name = customer.getName();
                utility::convertToLowerCase(name); // convert customer name into lowercase

                if (name.find(target_name) != std::string::npos)
                {
                    list.push_back(sales);
                    break;
                }
            }
        }
    }

    return list;
}

// get all sales report
std::vector<Sales> SalesManager::fetchSalesReports(int year, int month, int day)
{
    std::ifstream fin(project_setup::filenames["sales"]);

    if (!fin)
    {
        return {};
    }

    Sales sale;

    std::string line;
    std::vector<Sales> sales;

    std::getline(fin, line); // skip heading

    while (std::getline(fin, line))
    {
        std::vector<std::string> data = utility::getLineData(line);

        if (sale.setByLineData(data))
        {
            if (year != 0 && month == 0 && day == 0)
            {
                if (sale.getDate()[0] == year)
                {
                    sales.push_back(sale);
                }
            }
            else if (year != 0 && month != 0 && day == 0)
            {
                if (sale.getDate()[0] == year && sale.getDate()[1] == month)
                {
                    sales.push_back(sale);
                }
            }
            else if (year != 0 && month != 0 && day != 0)
            {
                if (sale.getDate()[0] == year && sale.getDate()[1] == month && sale.getDate()[2] == day)
                {
                    sales.push_back(sale);
                }
            }
            else if (year == 0 && month == 0 && day == 0)
            {
                sales.push_back(sale);
            }
        }
    }

    return sales;
}
