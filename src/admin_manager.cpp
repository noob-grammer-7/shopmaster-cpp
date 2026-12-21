// include header file
#include "../include/admin_manager.h"

// check if admin has been already registered
bool AdminManager::registrationStatus()
{
    std::ifstream file(project_setup::filenames["admin"]);

    if (!file)
    {
        return false;
    }

    Admin admin;

    std::string line;

    std::getline(file, line); // skip healine

    std::getline(file, line);

    if (line.length() == 0)
    {
        return false;
    }
    else
    {
        std::vector<std::string> data = utility::getLineData(line);
        return admin.setByLineData(data); // set admin using line data
    }
}

// register
bool AdminManager::registration(Admin admin)
{
    return this->update(admin);
}

// login
bool AdminManager::login(std::string username, std::string password)
{
    Admin admin, input;
    input.setUsername(username); // apply the same formatting as the stored username

    return this->fetch(admin) && input.getUsername() == admin.getUsername() && project_setup::verifyPassword(project_setup::ACCOUNT_TYPE::ADMIN, project_setup::admin_id, password);
}

// fetch admin details
bool AdminManager::fetch(Admin &admin)
{
    std::ifstream fin(project_setup::filenames["admin"]);

    if (!fin)
    {
        return false;
    }

    bool status = false;

    std::string line;

    std::getline(fin, line); // heading
    std::getline(fin, line); // actual data

    if (!line.empty())
    {
        status = admin.setByLineData(utility::getLineData(line));
        admin.setPassword(project_setup::fetchPassword(project_setup::ACCOUNT_TYPE::ADMIN, project_setup::admin_id));
    }

    return status;
}

// update admin details
bool AdminManager::update(Admin admin)
{
    // password goes to the binary file, everything else to the csv file
    if (!admin.getPassword().empty() && !project_setup::savePassword(project_setup::ACCOUNT_TYPE::ADMIN, project_setup::admin_id, admin.getPassword()))
    {
        return false;
    }

    return project_setup::rewriteFile(project_setup::filenames["admin"], {utility::getCsvRow({admin.getUsername(), admin.getName()})});
}
