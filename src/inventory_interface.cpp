// include header file
#include "../include/inventory_interface.h"

// sell
void inventory_interface::sell(int current_emp_id)
{
    std::vector<Product> available_products = ProductManager::fetchProductsByStatus(PRODUCT_STATUS::AVAILABLE);

    if (available_products.empty())
    {
        utility::header("SELL PRODUCT");
        utility::showMessage(utility::MESSAGE_TYPE::INFO, "No product available!\n");
        std::cout << "\nPress any key to continue...";
        utility::pauseScreen();
        return;
    }

    int id, qty, max_qty;
    bool product_found, already_added;
    double net_amount, discount, gross_amount, tender, change;

    std::string buffer;
    const std::vector<int> spaces = {6, 25, 12, 7, 10};

    Sales sales;
    Customer customer;

    std::vector<Product> cart;

    utility::header("SELL PRODUCT");

    utility::showLine(spaces, {"ID", "Name", "Rate", "Qty"});

    for (Product product : available_products)
    {
        utility::showLine(spaces, {std::to_string(product.getId()), product.getName(), utility::getFormattedDouble(product.getRate()), std::to_string(product.getQuantity())});
    }

    while (true)
    {
        id = 0;
        qty = 0;

        product_found = false;
        already_added = false;
        net_amount = 0.0;
        discount = 0.0;
        gross_amount = 0.0;
        tender = 0.0;
        change = 0.0;

        std::cout << "\nEnter product ID to sell :: ";
        utility::readLine(buffer);

        try
        {
            id = utility::parseInt(buffer);

            if (id <= 0)
            {
                utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInvalid id!");
            }
        }
        catch (const std::exception &)
        {
            utility::showMessage(utility::MESSAGE_TYPE::FAILURE, "\nInvalid input!");
        }

        if (id > 0)
        {
            // check of the product id is valid
            for (Product product : available_products)
            {
                if (product.getId() == id)
                {
                    max_qty = product.getQuantity();
                    product_found = true;
                    break;
                }
            }

            if (!product_found)
            {
                utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nNo product found with this ID!");
            }
            else
            {
                // check if the product is already added
                for (Product product : cart)
                {
                    if (product.getId() == id)
                    {
                        already_added = true;
                        utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nThis product is already added!");
                        break;
                    }
                }

                // check for available products
                if (!already_added)
                {
                    // get quantity from user
                    while (true)
                    {
                        std::cout << "\nEnter quantity :: ";

                        utility::readLine(buffer);

                        // input validation
                        try
                        {
                            qty = utility::parseInt(buffer);

                            // input quantity = 0
                            if (qty <= 0)
                            {
                                utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInvalid quantity!\n");
                                continue;
                            }

                            // input quantity > available quantity
                            if (qty > max_qty)
                            {
                                std::string msg = "\nSorry, only " + std::to_string(max_qty) + " available!\n";
                                utility::showMessage(utility::MESSAGE_TYPE::INFO, msg);
                                continue;
                            }

                            break;
                        }
                        catch (const std::exception &)
                        {
                            utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInvalid input!\n");
                            continue;
                        }
                    }

                    // quantity validation
                    for (Product product : available_products)
                    {
                        if (product.getId() == id)
                        {
                            product.setQuantity(qty);
                            cart.push_back(product);
                            std::cout << "\nProduct added!";
                            break;
                        }
                    }
                }
            }
        }

        std::cout << "\n\nDo you want to add more products [y/n]? :: ";
        utility::readLine(buffer);

        if (buffer == "y" || buffer == "Y")
        {
            continue;
        }
        else
        {
            if (cart.empty())
            {
                utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nNo product added!");
                std::cout << "\n\nPress any key to continue...";
                utility::pauseScreen();
                break;
            }

            // show cart
            utility::header("SELL PRODUCT");

            std::cout << "CART DETAILS\n\n";

            utility::showLine(spaces, {"ID", "Name", "Rate", "Qty", "Total"});

            for (Product product : cart)
            {
                double total = product.getRate() * product.getQuantity();
                net_amount += total;
                utility::showLine(spaces, {std::to_string(product.getId()), product.getName(), utility::getFormattedDouble(product.getRate()), std::to_string(product.getQuantity()), utility::getFormattedDouble(total)});
            }
        }

        net_amount = utility::roundMoney(net_amount);

        std::cout << "\nNet amount    :: " << utility::getFormattedDouble(net_amount);

        while (true)
        {
            std::cout << "\n\nDiscount (%)  :: ";
            utility::readLine(buffer);

            if (buffer.empty())
            {
                discount = 0.0;
                break;
            }
            else
            {
                try
                {
                    discount = utility::parseDouble(buffer);

                    if (discount < 0 || discount > 100)
                    {
                        utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInvalid input!");
                        continue;
                    }

                    break;
                }
                catch (const std::exception &)
                {
                    utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInvalid input!");
                }
            }
        }

        gross_amount = utility::roundMoney(net_amount - (discount / 100) * net_amount);

        // ask for proceeding to checkout
        std::cout << "\nProceed to checkout [y/n]? :: ";
        utility::readLine(buffer);

        if (buffer != "y" && buffer != "Y")
        {
            utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nCheckout cancelled!");
            std::cout << "\n\nPress any key to continue...";
            utility::pauseScreen();
            break;
        }

        // tender
        while (true)
        {
            std::cout << "\nGross amount  :: " << utility::getFormattedDouble(gross_amount) << "\n";
            std::cout << "\nTender amount :: ";
            utility::readLine(buffer);

            try
            {
                tender = utility::roundMoney(utility::parseDouble(buffer));

                if (tender < gross_amount)
                {
                    utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInsufficient amount!\n");
                    continue;
                }

                change = utility::roundMoney(tender - gross_amount);
                break;
            }
            catch (const std::exception &)
            {
                utility::showMessage(utility::MESSAGE_TYPE::INFO, "\nInvalid amount!\n");
            }
        }

        int sales_id = SalesManager::generateId(); // get sales id

        // set sales id to all products
        for (Product &product : cart)
        {
            product.setSalesId(sales_id);
        }

        // get customer details
        // name
        std::cout << "\nCustomer name :: ";
        utility::readLine(buffer);

        // set customer details
        utility::isBlank(buffer) ? customer.setName("Unknown") : customer.setName(buffer);
        customer.setSalesId(sales_id); // set sales id to customer

        // set sales details
        sales.setSalesId(sales_id);
        sales.setEmployeeId(current_emp_id);
        sales.setNetAmount(net_amount);
        sales.setDiscount(discount);
        sales.setGrossAmount(gross_amount);
        sales.setChange(change);
        sales.setTender(tender);

        std::array<int, 6> current_date_time = utility::getCurrentDateTime(); // current date & time

        sales.setDate({current_date_time[0], current_date_time[1], current_date_time[2]});
        sales.setTime({current_date_time[3], current_date_time[4], current_date_time[5]});

        // save sales
        if (sales_interface::saveInvoice(sales, cart, customer))
        {
            sales_interface::showInvoice(sales, cart, customer); // show invoice
        }
        else
        {
            utility::showMessage(utility::MESSAGE_TYPE::FAILURE, "\nSale could not be saved completely! Check the stock and sales records before trying again.\n");
        }

        std::cout << "\nPress any key to continue...";
        utility::pauseScreen();

        break;
    }
}
