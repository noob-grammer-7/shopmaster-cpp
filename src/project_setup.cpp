// include header files
#include "../include/project_setup.h"

// project name
std::string project_setup::project_name = "ShopMaster - Shop Management"; // app name

// filenames
std::map<std::string, std::string> project_setup::filenames = {
    {"admin", "admin.csv"},
    {"shop", "shop.csv"},
    {"employee", "employees.csv"},
    {"customer", "customers.csv"},
    {"product", "products.csv"},
    {"sales", "sales.csv"},
    {"sold_products", "sold_products.csv"},
    {"password", "passwords.dat"}, // binary file
};

// headlines
std::map<std::string, std::vector<std::string>> project_setup::headlines = {
    {
        filenames["admin"], // file
        {
            "Username",
            "Name",
        }, // heading titles
    },
    {
        filenames["shop"],
        {
            "Name",
            "PAN",
            "Contact Number",
            "Currency",
            "District",
            "Municipality",
            "Tole/Village",
            "Ward",
        },
    },
    {
        filenames["employee"],
        {
            "ID",
            "Username",
            "Name",
            "Contact Number",
            "Added Date",
            "Removed Date",
            "Last Modified",
            "Status",
        },
    },
    {
        filenames["customer"],
        {
            "Sales ID",
            "Name",
        },
    },
    {
        filenames["sales"],
        {
            "Sales ID",
            "Employee ID",
            "Net Amount",
            "Discount",
            "Gross Amount",
            "Tender",
            "Change",
            "Date",
            "Time",
        },
    },
    {
        filenames["product"],
        {
            "ID",
            "Name",
            "Rate",
            "Quantity",
            "Added On",
            "Removed On",
            "Last Modified",
            "Status",
        },
    },
    {
        filenames["sold_products"],
        {
            "Sales ID",
            "Product ID",
            "Name",
            "Rate",
            "Quantity",
        },
    },
};

// read next record
static bool readRecord(std::istream &in, project_setup::PasswordRecord &record)
{
    if (!in.read(reinterpret_cast<char *>(&record), sizeof(record)))
    {
        return false;
    }

    record.password[project_setup::max_password_length] = '\0'; // never read past the record, even if the file is damaged

    return true;
}

// add or update password
bool project_setup::savePassword(project_setup::ACCOUNT_TYPE type, int id, const std::string &password)
{
    if (password.empty() || password.length() > max_password_length || password.find('\0') != std::string::npos)
    {
        return false;
    }

    const std::string filename = project_setup::filenames["password"];

    if (!std::filesystem::exists(filename))
    {
        std::ofstream create(filename, std::ios::binary);
    }

    std::fstream file(filename, std::ios::in | std::ios::out | std::ios::binary);

    if (!file)
    {
        return false;
    }

    // find the position of the existing record, or the end of the last complete record
    std::streamoff position = 0;
    project_setup::PasswordRecord record;

    while (readRecord(file, record))
    {
        if (record.account_type == static_cast<std::int32_t>(type) && record.account_id == id)
        {
            break;
        }

        position += sizeof(project_setup::PasswordRecord);
    }

    project_setup::PasswordRecord new_record = {}; // unused bytes are filled with zero
    new_record.account_type = static_cast<std::int32_t>(type);
    new_record.account_id = id;
    password.copy(new_record.password, max_password_length);

    file.clear(); // clear end of file state
    file.seekp(position);
    file.write(reinterpret_cast<const char *>(&new_record), sizeof(new_record));
    file.close();

    return !file.fail();
}

// fetch password
std::string project_setup::fetchPassword(project_setup::ACCOUNT_TYPE type, int id)
{
    std::map<int, std::string> passwords = project_setup::fetchAllPasswords(type);
    auto password = passwords.find(id);

    return password != passwords.end() ? password->second : "";
}

// fetch passwords of all accounts
std::map<int, std::string> project_setup::fetchAllPasswords(project_setup::ACCOUNT_TYPE type)
{
    std::ifstream fin(project_setup::filenames["password"], std::ios::binary);

    project_setup::PasswordRecord record;
    std::map<int, std::string> passwords;

    while (readRecord(fin, record))
    {
        if (record.account_type == static_cast<std::int32_t>(type))
        {
            passwords[record.account_id] = record.password;
        }
    }

    return passwords;
}

// check password
bool project_setup::verifyPassword(project_setup::ACCOUNT_TYPE type, int id, const std::string &password)
{
    std::string stored = project_setup::fetchPassword(type, id);

    return !stored.empty() && stored == password; // an account without a stored password can't log in
}

// move passwords of older versions from the csv file into the binary file
static bool movePasswords(const std::string &filename, size_t password_index)
{
    std::ifstream fin(filename);
    std::string line;
    std::vector<std::string> rows;

    std::getline(fin, line); // skip heading
    const size_t total_fields = utility::getLineData(line).size();

    const bool is_admin = filename == project_setup::filenames["admin"];
    bool skipped = false;

    while (std::getline(fin, line))
    {
        std::vector<std::string> data = utility::getLineData(line);

        try
        {
            if (data.size() != total_fields)
            {
                throw std::invalid_argument("damaged row");
            }

            int id = is_admin ? project_setup::admin_id : std::stoi(data[0]);
            std::string password = data[password_index];

            if (!password.empty() && !project_setup::savePassword(is_admin ? project_setup::ACCOUNT_TYPE::ADMIN : project_setup::ACCOUNT_TYPE::EMPLOYEE, id, password))
            {
                return false; // old file is still untouched
            }

            data.erase(data.begin() + password_index);
            rows.push_back(utility::getCsvRow(data));
        }
        catch (const std::exception &)
        {
            skipped = skipped || !utility::isBlank(line);
            continue;
        }

        if (is_admin)
        {
            break; // only the first row is used
        }
    }

    fin.close();

    // keep the old file if some of its rows could not be moved
    if (skipped)
    {
        std::error_code error;
        std::filesystem::copy_file(filename, filename + ".bak", std::filesystem::copy_options::skip_existing, error);

        if (error)
        {
            return false;
        }
    }

    return project_setup::rewriteFile(filename, rows);
}

// file setup
bool project_setup::fileSetup()
{
    bool status = true;

    for (const auto &[filename, titles] : headlines)
    {
        std::ifstream fin(filename);

        if (fin.is_open())
        {
            std::string line;
            std::getline(fin, line);
            fin.close();

            std::vector<std::string> actual_titles = utility::getLineData(line);

            if (actual_titles == titles)
            {
                continue;
            }

            // files of older versions have a password column
            auto password_title = std::find(actual_titles.begin(), actual_titles.end(), "Password");

            if (password_title != actual_titles.end())
            {
                size_t password_index = password_title - actual_titles.begin();
                actual_titles.erase(password_title);

                if (actual_titles == titles)
                {
                    status = movePasswords(filename, password_index) && status;
                    continue;
                }
            }

            // unexpected headline :: keep a copy of the old file instead of discarding its data
            std::string backup = filename + ".bak";

            for (int i = 1; std::filesystem::exists(backup); i++)
            {
                backup = filename + "." + std::to_string(i) + ".bak";
            }

            std::error_code error;
            std::filesystem::rename(filename, backup, error);

            if (error)
            {
                status = false;
                continue;
            }
        }

        status = createNewFile(filename, titles) && status;
    }

    return status;
}

// create new file
bool project_setup::createNewFile(std::string filename, std::vector<std::string> titles)
{
    std::ofstream fout(filename);
    fout << utility::getCsvRow(titles) << "\n";
    fout.close();

    return !fout.fail();
}

// replace all rows of a file
bool project_setup::rewriteFile(const std::string &filename, const std::vector<std::string> &rows)
{
    const std::string temporary_file = filename + ".tmp";

    std::ofstream fout(temporary_file);
    fout << utility::getCsvRow(headlines.at(filename)) << "\n";

    for (const std::string &row : rows)
    {
        fout << row << "\n";
    }

    fout.close(); // must be closed before renaming

    std::error_code error;

    if (fout.fail())
    {
        std::filesystem::remove(temporary_file, error);
        return false;
    }

    // rename replaces the old file, so the original stays intact if anything fails
    std::filesystem::rename(temporary_file, filename, error);

    return !error;
}

// append a row to a file
bool project_setup::appendRow(const std::string &filename, const std::string &row)
{
    std::ofstream fout(filename, std::ios::app);
    fout << row << "\n";
    fout.close();

    return !fout.fail();
}
