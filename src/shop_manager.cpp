// include header file
#include "../include/shop_manager.h"

// check registration status
bool ShopManager::registrationStatus()
{
    std::ifstream fin(project_setup::filenames["shop"]);

    if (!fin)
    {
        return false;
    }

    Shop shop;

    std::string line;

    std::getline(fin, line); // heading
    std::getline(fin, line); // shop data

    if (line.empty())
    {
        return false;
    }
    else
    {
        return shop.setByLineData(utility::getLineData(line));
    }
}

// register shop
bool ShopManager::registration(Shop shop)
{
    return this->update(shop);
}

// fetch shop details
bool ShopManager::fetch(Shop &shop)
{
    std::ifstream fin(project_setup::filenames["shop"]);

    if (!fin)
    {
        return false;
    }

    std::string line;
    std::getline(fin, line); // heading
    std::getline(fin, line); // shop details

    if (!fin)
    {
        return false;
    }

    return shop.setByLineData(utility::getLineData(line));
}

// update shop details
bool ShopManager::update(Shop shop)
{
    std::string row = utility::getCsvRow({
        shop.getName(),
        shop.getPan(),
        shop.getContactNumber(),
        shop.getCurrency(),
        shop.getDistrict(),
        shop.getMunicipality(),
        shop.getToleVillage(),
        std::to_string(shop.getWard()),
    });

    return project_setup::rewriteFile(project_setup::filenames["shop"], {row});
}

// get currency
std::string ShopManager::getCurrency()
{
    Shop shop;
    ShopManager shopManager;

    return shopManager.fetch(shop) ? shop.getCurrency() + ". " : "";
}
