#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <ctime>
#include <limits>
#include <stdexcept>
#include <cstdlib>

using namespace std;

const string MENU_FILE = "menu.txt";
const string ORDERS_FILE = "orders.txt";
const string ADMIN_PASS = "admin123";
const int RECEIPT_WIDTH = 55;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char ch, int width)
{
    for (int i = 0; i < width; i++)
        cout << ch;
    cout << endl;
}

void printCentered(string text, int width)
{
    int padding = (width - (int)text.size()) / 2;
    if (padding < 0)
        padding = 0;
    for (int i = 0; i < padding; i++)
        cout << ' ';
    cout << text << endl;
}

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidInput()
{
    int input;
    cin >> input;
    if (cin.fail())
    {
        clearInput();
        throw invalid_argument("Oops, invalid input! Please type numbers only.");
    }
    return input;
}

class MenuItem
{
private:
    int code;
    string name;
    double price;
    int stock;

public:
    MenuItem()
    {
        code = 0;
        name = "";
        price = 0.0;
        stock = 0;
    }

    MenuItem(int c, string n, double p, int s)
    {
        code = c;
        name = n;
        price = p;
        stock = s;
    }

    int getCode()
    {
        return code;
    }

    string getName()
    {
        return name;
    }

    double getPrice()
    {
        return price;
    }

    int getStock()
    {
        return stock;
    }

    void setStock(int s)
    {
        stock = s;
    }

    void setPrice(double p)
    {
        price = p;
    }

    bool reduceStock(int qty)
    {
        if (qty <= stock)
        {
            stock -= qty;
            return true;
        }
        return false;
    }

    void display()
    {
        cout << "| " << left
             << setw(6) << code
             << setw(24) << name
             << setw(10) << fixed << setprecision(2) << price
             << setw(8) << stock
             << " |" << endl;
    }
};

class OrderItem
{
public:
    MenuItem item;
    int quantity;
    double subtotal;

    OrderItem(MenuItem m, int q)
    {
        item = m;
        quantity = q;
        subtotal = m.getPrice() * q;
    }
};

class Order
{
private:
    vector<OrderItem> items;
    double totalAmount;
    string timestamp;

public:
    Order()
    {
        totalAmount = 0.0;
        time_t now = time(0);
        char buf[64];
        strftime(buf, sizeof(buf), "%d-%b-%Y  %H:%M:%S", localtime(&now));
        timestamp = string(buf);
    }

    void addItem(OrderItem oi)
    {
        items.push_back(oi);
        totalAmount += oi.subtotal;
    }

    double getTotal()
    {
        return totalAmount;
    }

    string getTimestamp()
    {
        return timestamp;
    }

    vector<OrderItem> getItems()
    {
        return items;
    }

    bool isEmpty()
    {
        return items.empty();
    }
};

class Person
{
protected:
    string name;

public:
    Person(string n)
    {
        name = n;
    }

    virtual ~Person() {}

    string getName()
    {
        return name;
    }

    virtual void showRole() = 0;
};

class User : public Person
{
public:
    User(string n) : Person(n) {}

    void showRole()
    {
        cout << "\n  [Logged in as : Customer (" << name << ")]\n";
    }
};

class Admin : public Person
{
public:
    Admin(string n) : Person(n) {}

    void showRole()
    {
        cout << "\n  [Logged in as : Administrator (" << name << ")]\n";
    }

    static bool authenticate(string pass)
    {
        return (pass == ADMIN_PASS);
    }
};

vector<MenuItem> loadMenu()
{
    vector<MenuItem> menu;
    ifstream file(MENU_FILE);

    if (!file.is_open())
    {
        cout << "\n  [WARNING] Looks like we couldn't find " << MENU_FILE << ".\n";
        return menu;
    }

    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        try
        {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos || p2 == string::npos || p3 == string::npos)
                continue;

            int code = stoi(line.substr(0, p1));
            string name = line.substr(p1 + 1, p2 - p1 - 1);
            double price = stod(line.substr(p2 + 1, p3 - p2 - 1));
            int stock = stoi(line.substr(p3 + 1));

            menu.push_back(MenuItem(code, name, price, stock));
        }
        catch (...)
        {
        }
    }
    file.close();
    return menu;
}

void saveMenu(vector<MenuItem> menu)
{
    ofstream file(MENU_FILE);
    if (!file.is_open())
        return;

    file << "# Code|Name|Price|Stock\n";
    for (int i = 0; i < (int)menu.size(); i++)
    {
        file << menu[i].getCode() << "|" << menu[i].getName() << "|"
             << fixed << setprecision(2) << menu[i].getPrice() << "|"
             << menu[i].getStock() << "\n";
    }
    file.close();
}

void saveOrderToFile(Order order, string customerName)
{
    ofstream file(ORDERS_FILE, ios::app);
    if (!file.is_open())
        return;

    file << "\n";
    for (int i = 0; i < RECEIPT_WIDTH; i++)
        file << '=';
    file << "\n";
    file << " GRAND CRYSTAL HOTEL\n";
    for (int i = 0; i < RECEIPT_WIDTH; i++)
        file << '-';
    file << "\n";
    file << " Customer  : " << customerName << "\n";
    file << " Date/Time : " << order.getTimestamp() << "\n";
    for (int i = 0; i < RECEIPT_WIDTH; i++)
        file << '-';
    file << "\n";

    vector<OrderItem> items = order.getItems();
    for (int i = 0; i < (int)items.size(); i++)
    {
        file << " " << left << setw(20) << items[i].item.getName()
             << setw(6) << items[i].quantity
             << setw(10) << fixed << setprecision(2) << items[i].item.getPrice()
             << setw(12) << items[i].subtotal << "\n";
    }
    for (int i = 0; i < RECEIPT_WIDTH; i++)
        file << '-';
    file << "\n";
    file << "TOTAL : Rs. " << fixed << setprecision(2) << order.getTotal() << "\n";
    for (int i = 0; i < RECEIPT_WIDTH; i++)
        file << '=';
    file << "\n";
    file.close();
}

void displayMenu(vector<MenuItem> menu)
{
    cout << "\n";
    printLine('=', RECEIPT_WIDTH);
    printCentered("GRAND CRYSTAL HOTEL - RESTAURANT MENU", RECEIPT_WIDTH);
    printLine('=', RECEIPT_WIDTH);
    cout << "| " << left << setw(6) << "Code" << setw(24) << "Item Name"
         << setw(10) << "Price(Rs)" << setw(8) << "Stock" << " |" << endl;
    printLine('-', RECEIPT_WIDTH);
    for (int i = 0; i < (int)menu.size(); i++)
        menu[i].display();
    printLine('=', RECEIPT_WIDTH);
    cout << endl;
}

int findItemByCode(vector<MenuItem> menu, int code)
{
    for (int i = 0; i < (int)menu.size(); i++)
    {
        if (menu[i].getCode() == code)
            return i;
    }
    return -1;
}

void runUserMode(vector<MenuItem> &menu, Person *activeSession)
{
    clearScreen();
    activeSession->showRole();
    Order order;

    displayMenu(menu);

    while (true)
    {
        cout << "\n  [Enter Item Code] or [0 to Finish]: ";
        int choice;
        try
        {
            choice = getValidInput();
        }
        catch (invalid_argument &e)
        {
            clearScreen();
            displayMenu(menu);
            cout << "\n  [!] " << e.what() << " Let's try that again.\n";
            continue;
        }

        if (choice == 0)
            break;

        int idx = findItemByCode(menu, choice);
        if (idx == -1)
        {
            cout << "  [!] Hmm, I don't see an item with that code. Try again.\n";
            continue;
        }

        if (menu[idx].getStock() <= 0)
        {
            cout << "  [!] Oh no! Sorry, \"" << menu[idx].getName() << "\" is completely sold out.\n";
            continue;
        }

        cout << "  How many would you like? (We have " << menu[idx].getStock() << " left): ";
        int qty;
        try
        {
            qty = getValidInput();
        }
        catch (invalid_argument &e)
        {
            clearScreen();
            displayMenu(menu);
            cout << "\n  [!] " << e.what() << " Cancelled adding that item.\n";
            continue;
        }

        if (qty <= 0 || qty > menu[idx].getStock())
        {
            cout << "  [!] That quantity doesn't make sense or we don't have enough in stock.\n";
            continue;
        }

        menu[idx].reduceStock(qty);
        order.addItem(OrderItem(menu[idx], qty));
        cout << "  [+] Awesome, added " << qty << "x " << menu[idx].getName() << " to your order.\n";
    }

    if (order.isEmpty())
    {
        cout << "\n  Looks like you didn't order anything. Heading back to the main menu!\n";
        return;
    }

    clearScreen();
    cout << "\n";
    printLine('=', RECEIPT_WIDTH);
    printCentered("ORDER SUMMARY", RECEIPT_WIDTH);
    printLine('=', RECEIPT_WIDTH);

    vector<OrderItem> orderItems = order.getItems();
    for (int i = 0; i < (int)orderItems.size(); i++)
    {
        cout << "  " << left << setw(20) << orderItems[i].item.getName()
             << "x" << setw(6) << orderItems[i].quantity
             << "Rs. " << fixed << setprecision(2) << orderItems[i].subtotal << "\n";
    }
    printLine('-', RECEIPT_WIDTH);
    cout << right << setw(42) << "TOTAL AMOUNT TO PAY : Rs. " << order.getTotal() << "\n";
    cout << "\n";

    double paid = 0.0;
    while (paid < order.getTotal())
    {
        cout << "  Enter payment amount (Rs.): ";
        cin >> paid;
        if (cin.fail())
        {
            clearInput();
            cout << "  [!] Please enter a valid money amount.\n";
            paid = 0.0;
        }
        else if (paid < order.getTotal())
        {
            cout << "  [!] That's not quite enough. Your balance is Rs. " << order.getTotal() << "\n";
        }
    }

    clearScreen();
    cout << "\n";
    printLine('*', RECEIPT_WIDTH);
    printCentered("* GRAND CRYSTAL HOTEL  *", RECEIPT_WIDTH);
    printCentered("* Official Receipt    *", RECEIPT_WIDTH);
    printLine('*', RECEIPT_WIDTH);
    cout << "  Customer  : " << activeSession->getName() << "\n";
    cout << "  Date/Time : " << order.getTimestamp() << "\n";
    printLine('-', RECEIPT_WIDTH);

    for (int i = 0; i < (int)orderItems.size(); i++)
    {
        cout << "  " << left << setw(20) << orderItems[i].item.getName()
             << "x" << setw(4) << orderItems[i].quantity
             << "Rs. " << fixed << setprecision(2) << orderItems[i].subtotal << "\n";
    }
    printLine('-', RECEIPT_WIDTH);
    cout << right << setw(42) << "TOTAL   :  Rs. " << order.getTotal() << "\n";
    cout << right << setw(42) << "PAID    :  Rs. " << paid << "\n";
    cout << right << setw(42) << "CHANGE  :  Rs. " << (paid - order.getTotal()) << "\n";
    printLine('*', RECEIPT_WIDTH);
    printCentered("Thank you for your visit!", RECEIPT_WIDTH);
    printLine('*', RECEIPT_WIDTH);
    cout << "\n  Press ENTER to continue...";
    clearInput();
    cin.get();

    saveOrderToFile(order, activeSession->getName());
    saveMenu(menu);
}

void calculateTotalRevenue()
{
    ifstream file(ORDERS_FILE);
    if (!file.is_open())
    {
        cout << "\n  [!] We don't have any orders yet, so revenue is zero.\n";
        return;
    }

    string line;
    double totalRevenue = 0.0;
    string searchStr = "TOTAL : Rs. ";

    while (getline(file, line))
    {
        size_t pos = line.find(searchStr);
        if (pos != string::npos)
        {
            string amountStr = line.substr(pos + searchStr.length());
            try
            {
                totalRevenue += stod(amountStr);
            }
            catch (...)
            {
            }
        }
    }
    file.close();

    cout << "\n  [$$$] TOTAL LIFETIME REVENUE: Rs. "
         << fixed << setprecision(2) << totalRevenue << "\n";
}

void runAdminMode(vector<MenuItem> &menu, Person *activeSession)
{
    clearScreen();
    activeSession->showRole();

    while (true)
    {
        cout << "\n";
        printLine('=', 40);
        printCentered("ADMINISTRATOR DASHBOARD", 40);
        printLine('=', 40);
        cout << "  1. View Current Menu & Stock\n";
        cout << "  2. Update Item Stock\n";
        cout << "  3. View All Customer Orders\n";
        cout << "  4. View Total Revenue\n";
        cout << "  0. Logout / Exit Admin Mode\n";
        printLine('-', 40);
        cout << "  Choice: ";

        int choice;
        try
        {
            choice = getValidInput();
        }
        catch (invalid_argument &e)
        {
            clearScreen();
            cout << "  [!] " << e.what() << "\n";
            continue;
        }

        if (choice == 1)
        {
            clearScreen();
            displayMenu(menu);
        }
        else if (choice == 2)
        {
            clearScreen();
            displayMenu(menu);
            cout << "  Enter Item Code to update: ";
            int code;
            try
            {
                code = getValidInput();
            }
            catch (...)
            {
                continue;
            }

            int idx = findItemByCode(menu, code);
            if (idx == -1)
            {
                cout << "  [!] Item not found.\n";
                continue;
            }

            cout << "  Current stock for " << menu[idx].getName() << ": " << menu[idx].getStock() << "\n";
            cout << "  Enter new stock amount: ";
            int newStock;
            try
            {
                newStock = getValidInput();
            }
            catch (...)
            {
                continue;
            }

            if (newStock < 0)
            {
                cout << "  [!] Stock cannot be negative.\n";
                continue;
            }

            menu[idx].setStock(newStock);
            saveMenu(menu);
            cout << "  [+] Stock successfully updated!\n";
        }
        else if (choice == 3)
        {
            clearScreen();
            ifstream file(ORDERS_FILE);
            if (!file.is_open())
            {
                cout << "\n  [!] No orders file found.\n";
                continue;
            }
            string line;
            cout << "\n--- PAST ORDERS ---\n";
            while (getline(file, line))
                cout << line << "\n";
            file.close();
        }
        else if (choice == 4)
        {
            clearScreen();
            calculateTotalRevenue();
        }
        else if (choice == 0)
        {
            clearScreen();
            cout << "\n  Logging out of Admin Mode...\n";
            return;
        }
        else
        {
            clearScreen();
            cout << "  [!] Invalid Option.\n";
        }
    }
}

int main()
{
    vector<MenuItem> menu = loadMenu();

    if (menu.empty())
    {
        cout << "\n  [!] Uh oh. Couldn't find anything on the menu. Make sure menu.txt is setup correctly!\n\n";
    }

    Person *currentSession = nullptr;

    while (true)
    {
        clearScreen();
        cout << "\n";
        printLine('*', RECEIPT_WIDTH);
        printCentered("WELCOME TO GRAND CRYSTAL HOTEL", RECEIPT_WIDTH);
        printCentered("Hotel Management System", RECEIPT_WIDTH);
        printLine('*', RECEIPT_WIDTH);
        cout << "\n";

        cout << "  Please Select Your Role:\n";
        cout << "    1. Customer (Place Order)\n";
        cout << "    2. Administrator (Manage System)\n";
        cout << "    0. Exit System\n\n";
        cout << "  Choice: ";

        int modeChoice;
        try
        {
            modeChoice = getValidInput();
        }
        catch (invalid_argument &e)
        {
            cout << "  [!] " << e.what() << "\n";
            continue;
        }

        if (modeChoice == 0)
        {
            cout << "\n  Shutting down system. Have a great day!\n";
            break;
        }

        if (modeChoice == 1)
        {
            clearInput();
            cout << "  Who's ordering today? Enter your name: ";
            string name;
            getline(cin, name);
            if (name.empty())
                name = "Guest";

            currentSession = new User(name);
            runUserMode(menu, currentSession);
        }
        else if (modeChoice == 2)
        {
            string password;
            cout << "  Enter Admin Password: ";
            cin >> password;

            if (Admin::authenticate(password))
            {
                currentSession = new Admin("System Manager");
                runAdminMode(menu, currentSession);
            }
            else
            {
                cout << "\n  [!] Access Denied: Incorrect Password. Nice try though!\n";
                cout << "  Press ENTER to return to menu...";
                clearInput();
                cin.get();
            }
        }
        else
        {
            cout << "\n  [!] Invalid Choice. Please pick 1, 2, or 0.\n";
            cout << "  Press ENTER to continue...";
            clearInput();
            cin.get();
        }

        if (currentSession != nullptr)
        {
            delete currentSession;
            currentSession = nullptr;
        }
    }

    return 0;
}