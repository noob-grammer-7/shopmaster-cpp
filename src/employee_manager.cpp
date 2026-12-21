// include header file
#include "../include/employee_manager.h"

// convert employee into csv row :: password is stored separately in the binary file
static std::string toRow(Employee emp)
{
    return utility::getCsvRow({
        std::to_string(emp.getId()),
        emp.getUsername(),
        emp.getName(),
        emp.getContactNumber(),
        utility::getDateString(emp.getAddedDate(), true),
        utility::getDateString(emp.getRemovedDate(), true),
        utility::getDateString(emp.getLastModified(), true),
        emp.getStatusString(),
    });
}

// save all employees
static bool saveAll(const std::vector<Employee> &employees)
{
    std::vector<std::string> rows;

    for (const Employee &employee : employees)
    {
        rows.push_back(toRow(employee));
    }

    return project_setup::rewriteFile(project_setup::filenames["employee"], rows);
}

// add new employee
bool EmployeeManager::add(Employee emp)
{
    int valid_id = 1; // greatest id + 1

    for (const Employee &employee : EmployeeManager::fetchAllEmployees())
    {
        valid_id = std::max(valid_id, employee.getId() + 1);
    }

    emp.setId(valid_id);

    if (!project_setup::savePassword(project_setup::ACCOUNT_TYPE::EMPLOYEE, emp.getId(), emp.getPassword()))
    {
        return false;
    }

    return project_setup::appendRow(project_setup::filenames["employee"], toRow(emp));
}

// update employee
bool EmployeeManager::update(Employee emp)
{
    std::vector<Employee> employees = EmployeeManager::fetchAllEmployees();

    for (Employee &employee : employees)
    {
        if (employee.getId() == emp.getId())
        {
            if (!emp.getPassword().empty() && !project_setup::savePassword(project_setup::ACCOUNT_TYPE::EMPLOYEE, emp.getId(), emp.getPassword()))
            {
                return false;
            }

            employee = emp;
            return saveAll(employees);
        }
    }

    return false;
}

// remove employee
bool EmployeeManager::remove(int target_id)
{
    Employee employee;

    if (!this->fetch(target_id, employee))
    {
        return false;
    }

    std::array<int, 6> current_date_time = utility::getCurrentDateTime();
    employee.setRemovedDate({current_date_time[0], current_date_time[1], current_date_time[2]});
    employee.setStatus(EMPLOYEE_STATUS::INACTIVE);

    return this->update(employee);
}

// fetch employee
bool EmployeeManager::fetch(int target_id, Employee &employee)
{
    std::ifstream fin(project_setup::filenames["employee"]);

    if (!fin)
    {
        return false;
    }

    bool employee_found = false;

    std::string line;
    std::getline(fin, line); // heading

    while (std::getline(fin, line))
    {
        Employee temp_employee;

        if (temp_employee.setByLineData(utility::getLineData(line)) && temp_employee.getId() == target_id)
        {
            employee_found = true;
            employee = temp_employee;
            employee.setPassword(project_setup::fetchPassword(project_setup::ACCOUNT_TYPE::EMPLOYEE, target_id));
            break;
        }
    }

    return employee_found;
}

// login
bool EmployeeManager::login(std::string username, std::string password, int &current_emp_id)
{
    bool status = false;

    utility::convertToLowerCase(username); // usernames are stored in lowercase

    for (Employee employee : EmployeeManager::fetchAllEmployees())
    {
        if (employee.getStatus() == EMPLOYEE_STATUS::ACTIVE && employee.getUsername() == username && project_setup::verifyPassword(project_setup::ACCOUNT_TYPE::EMPLOYEE, employee.getId(), password))
        {
            current_emp_id = employee.getId();
            status = true;
            break;
        }
    }

    return status;
}

// get employee name
std::string EmployeeManager::getEmployeeName(int target_id)
{
    Employee employee;
    EmployeeManager employeeManager;

    return employeeManager.fetch(target_id, employee) ? employee.getName() : "Unknown";
}

// fetch all employees
std::vector<Employee> EmployeeManager::fetchAllEmployees()
{
    std::ifstream fin(project_setup::filenames["employee"]);

    if (!fin)
    {
        return {};
    }

    std::string line;
    std::vector<Employee> employees;
    std::map<int, std::string> passwords = project_setup::fetchAllPasswords(project_setup::ACCOUNT_TYPE::EMPLOYEE);

    std::getline(fin, line); // heading

    while (std::getline(fin, line))
    {
        Employee employee;

        if (employee.setByLineData(utility::getLineData(line)))
        {
            employee.setPassword(passwords[employee.getId()]);
            employees.push_back(employee);
        }
    }

    return employees;
}
