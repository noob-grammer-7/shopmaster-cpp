// include header file
#include "../include/product_manager.h"

// convert product into csv row
static std::string toRow(const Product &product)
{
    return utility::getCsvRow({
        std::to_string(product.getId()),
        product.getName(),
        utility::getPreciseDouble(product.getRate()),
        std::to_string(product.getQuantity()),
        utility::getDateString(product.getAddedDate(), true),
        utility::getDateString(product.getRemovedDate(), true),
        utility::getDateString(product.getLastModifiedDate(), true),
        product.getStatusString(),
    });
}

// save all products
static bool saveAll(const std::vector<Product> &products)
{
    std::vector<std::string> rows;

    for (const Product &product : products)
    {
        rows.push_back(toRow(product));
    }

    return project_setup::rewriteFile(project_setup::filenames["product"], rows);
}

// find product by id
static Product *findById(std::vector<Product> &products, int id)
{
    for (Product &product : products)
    {
        if (product.getId() == id)
        {
            return &product;
        }
    }

    return nullptr;
}

// set sold product using line data
static bool setSoldProduct(Product &product, const std::vector<std::string> &data)
{
    try
    {
        product.setSalesId(std::stoi(data.at(0)));
        product.setId(std::stoi(data.at(1)));
        product.setName(data.at(2));
        product.setRate(std::stod(data.at(3)));
        product.setQuantity(std::stoi(data.at(4)));
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

// add new product
bool ProductManager::add(Product &product)
{
    return project_setup::appendRow(project_setup::filenames["product"], toRow(product));
}

// fetch product
bool ProductManager::fetch(int target_id, Product &product) const
{
    std::ifstream fin(project_setup::filenames["product"]);

    if (!fin)
    {
        return false;
    }

    bool found = false;

    std::string line;

    std::getline(fin, line); // skip header

    while (std::getline(fin, line))
    {
        Product temp_product;
        std::vector<std::string> line_data = utility::getLineData(line);

        if (temp_product.setByLineData(line_data))
        {
            if (temp_product.getId() == target_id)
            {
                found = true;
                product = temp_product;
                break;
            }
        }
    }

    return found;
}

// update product details
bool ProductManager::update(int target_id, Product &product)
{
    std::vector<Product> products = ProductManager::fetchAllProducts();
    Product *target = findById(products, target_id);

    if (target == nullptr)
    {
        return false;
    }

    target->setName(product.getName());
    target->setRate(product.getRate());
    target->setLastModifiedDate(product.getLastModifiedDate());

    return saveAll(products);
}

// remove product
bool ProductManager::remove(int target_id)
{
    std::vector<Product> products = ProductManager::fetchAllProducts();
    Product *target = findById(products, target_id);

    if (target == nullptr)
    {
        return false;
    }

    std::array<int, 6> current_date_time = utility::getCurrentDateTime();
    target->setRemovedDate({current_date_time[0], current_date_time[1], current_date_time[2]});
    target->setStatus(PRODUCT_STATUS::REMOVED);

    return saveAll(products);
}

// fetch all products
std::vector<Product> ProductManager::fetchAllProducts()
{
    std::ifstream fin(project_setup::filenames["product"]);

    if (!fin)
    {
        return {};
    }

    std::string line;
    std::getline(fin, line); // skip header
    std::vector<Product> products;

    while (std::getline(fin, line))
    {
        Product product;
        std::vector<std::string> line_data = utility::getLineData(line);

        if (product.setByLineData(line_data))
        {
            products.push_back(std::move(product));
        }
    }

    return products;
}

// restock
bool ProductManager::restock(int id, int qty)
{
    std::vector<Product> products = ProductManager::fetchAllProducts();
    Product *target = findById(products, id);

    if (target == nullptr || target->getStatus() == PRODUCT_STATUS::REMOVED || qty <= 0 || target->getQuantity() > std::numeric_limits<int>::max() - qty)
    {
        return false;
    }

    target->setQuantity(target->getQuantity() + qty);

    if (target->getQuantity() > 0)
    {
        target->setStatus(PRODUCT_STATUS::AVAILABLE);
    }

    return saveAll(products);
}

// search by id
bool ProductManager::searchById(int target_id, Product &product) const
{
    return this->fetch(target_id, product);
}

// check if the product name is available :: removed products don't reserve their name
bool ProductManager::isValidProductName(const std::string &new_name, int ignored_id) const
{
    std::string name = new_name;
    utility::convertToLowerCase(name);

    for (const Product &product : ProductManager::fetchAllProducts())
    {
        std::string old_name = product.getName();
        utility::convertToLowerCase(old_name);

        if (old_name == name && product.getId() != ignored_id && product.getStatus() != PRODUCT_STATUS::REMOVED)
        {
            return false;
        }
    }

    return true;
}

// get valid id :: get greatest id + 1
int ProductManager::getValidId() const
{
    int new_id = 1;

    for (const Product &product : ProductManager::fetchAllProducts())
    {
        new_id = std::max(new_id, product.getId() + 1);
    }

    return new_id;
}

// sell product
bool ProductManager::sellProduct(std::vector<Product> cart)
{
    std::vector<Product> products = ProductManager::fetchAllProducts();

    // update stock & product status
    for (const Product &sold : cart)
    {
        Product *target = findById(products, sold.getId());

        if (target == nullptr || target->getStatus() != PRODUCT_STATUS::AVAILABLE || sold.getQuantity() <= 0 || target->getQuantity() < sold.getQuantity())
        {
            return false;
        }

        target->setQuantity(target->getQuantity() - sold.getQuantity());

        if (target->getQuantity() == 0)
        {
            target->setStatus(PRODUCT_STATUS::OUT_OF_STOCK);
        }
    }

    if (!saveAll(products))
    {
        return false;
    }

    // record sold products
    bool status = true;

    for (const Product &sold : cart)
    {
        std::string row = utility::getCsvRow({
            std::to_string(sold.getSalesId()),
            std::to_string(sold.getId()),
            sold.getName(),
            utility::getPreciseDouble(sold.getRate()),
            std::to_string(sold.getQuantity()),
        });

        status = project_setup::appendRow(project_setup::filenames["sold_products"], row) && status;
    }

    return status;
}

// search by name
std::vector<Product> ProductManager::searchByName(std::string target_name) const
{
    std::vector<Product> results;

    utility::convertToLowerCase(target_name); // convert target name into lowercase

    for (const Product &product : ProductManager::fetchAllProducts())
    {
        std::string name = product.getName();
        utility::convertToLowerCase(name); // convert name into lowercase

        if (name.find(target_name) != std::string::npos)
        {
            results.push_back(product);
        }
    }

    return results;
}

// fetch products by status
std::vector<Product> ProductManager::fetchProductsByStatus(PRODUCT_STATUS status)
{
    std::ifstream fin(project_setup::filenames["product"]);

    if (!fin)
    {
        return {};
    }

    std::string buffer;
    std::vector<Product> products;

    std::getline(fin, buffer); // skip header

    while (std::getline(fin, buffer))
    {
        Product temp_product;

        bool response = temp_product.setByLineData(utility::getLineData(buffer));

        if (response && temp_product.getStatus() == status)
        {
            products.push_back(std::move(temp_product));
        }
    }

    return products;
}

// fetch sold products by sales id
std::vector<Product> ProductManager::fetchSoldProductsBySalesId(int sales_id)
{
    std::vector<Product> products;

    for (const Product &product : ProductManager::fetchAllSoldProducts())
    {
        if (product.getSalesId() == sales_id)
        {
            products.push_back(product);
        }
    }

    std::reverse(products.begin(), products.end()); // restore the order in which they were sold

    return products;
}

// fetch all sold products
std::vector<Product> ProductManager::fetchAllSoldProducts()
{
    std::ifstream fin(project_setup::filenames["sold_products"]);

    std::string buffer;
    std::vector<Product> products;

    std::getline(fin, buffer); // header

    while (std::getline(fin, buffer))
    {
        Product product;

        if (setSoldProduct(product, utility::getLineData(buffer)))
        {
            products.push_back(product);
        }
    }

    std::reverse(products.begin(), products.end()); // for placing latest sold product on top

    return products;
}
