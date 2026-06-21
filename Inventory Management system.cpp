#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>

using namespace std;

bool login(const string usernames[], const string passwords[], int numUsers, const string& inputUsername, const string& inputPassword) {
    for (int i = 0; i < numUsers; i++) {
        if (usernames[i] == inputUsername && passwords[i] == inputPassword) {
            return true; 
        }
    }
    return false; 
}

void saveInventoryToFile(const string names[], const float prices[], const int quantities[], int numitems) {
    cout << "Saving Inventory...\n";  
    ofstream outFile("inventory.txt", ios::out | ios::trunc);  
    if (!outFile) {
        cout << "Error opening file to save inventory.\n";
        return;
    }

    for (int i = 0; i < numitems; i++) {
        outFile << names[i] << endl;
        outFile << prices[i] << endl;
        outFile << quantities[i] << endl;
    }
    outFile.close();
    cout << "Inventory saved to file.\n";  
}



void addItem(string names[], float prices[], int quantities[], int &numitems) {
    string itemName;
    cout << "Enter name of item: ";
    cin >> itemName;

    for (int i = 0; i < numitems; i++) {
        if (names[i] == itemName) {
            cout << "Item \"" << itemName << "\" is already added.\n";
            return;
        }
    }

    names[numitems] = itemName;

    float price;
    cout << "Enter price of item: $";
    cin >> price;
    while (price <= 0) {
        cout << "Invalid input. Price must be positive. Enter again: $";
        cin >> price;
    }
    prices[numitems] = price;

    int quantity;
    cout << "Enter quantity of item: ";
    cin >> quantity;
    while (quantity <= 0) {
        cout << "Invalid input. Quantity must be positive. Enter again: ";
        cin >> quantity;
    }
    quantities[numitems] = quantity;

    numitems++;
    cout << "Item added successfully!\n";

    saveInventoryToFile(names, prices, quantities, numitems);
}


void showlist(string names[], float prices[], int quantities[], int numitems) {
    if (numitems == 0) {
        cout << "No items in the inventory.\n";
        return;
    }

    cout << "\nItem List:\n";
    for (int i = 0; i < numitems; i++) {
        cout << "Item #" << (i + 1) << ": " << names[i] 
             << " | Price: $" << prices[i] 
             << " | Quantity: " << quantities[i] << endl;
    }
}

bool areStringsEqual(const string &str1, const string &str2) {
    return str1 == str2;
}

char toLowerCustom(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return ch + ('a' - 'A');
    }
    return ch; 
}

bool areStringsEqualIgnoreCase(const string& str1, const string& str2) {
    if (str1.size() != str2.size()) {
        return false; 
    }
    for (size_t i = 0; i < str1.size(); i++) {
        if (toLowerCustom(str1[i]) != toLowerCustom(str2[i])) {
            return false; 
        }
    }
    return true; 
}

void searchItem(string* names, float* prices, int* quantities, int numitems) {
    if (numitems == 0) {
        cout << "No items in the inventory to search.\n";
        return;
    }

    string searchName;
    cout << "Enter name of item to search: ";
    cin >> searchName;

    for (int i = 0; i < numitems; i++) {
        if (areStringsEqualIgnoreCase(*(names + i), searchName)) { 
            cout << "Item found:\n";
            cout << "Name: " << *(names + i) 
                 << " | Price: $" << *(prices + i) 
                 << " | Quantity: " << *(quantities + i) << endl;
            return;
        }
    }
    cout << "Item '" << searchName << "' not found in the inventory.\n";
}


void updateItem(string names[], float prices[], int quantities[], int numitems) {
    if (numitems == 0) {
        cout << "No items in the inventory to update.\n";
        return;
    }

    string searchName;
    cout << "Enter the name of the item you want to update: ";
    cin >> searchName;

    for (int i = 0; i < numitems; i++) {
        if (areStringsEqualIgnoreCase(names[i], searchName)) {
            cout << "Item found:\n";
            cout << "Name: " << names[i]
                 << " | Price: $" << prices[i]
                 << " | Quantity: " << quantities[i] << endl;

            int choice;
            cout << "What would you like to update?\n";
            cout << "1. Name\n";
            cout << "2. Price\n";
            cout << "3. Quantity\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string newName;
                    cout << "Enter the new name: ";
                    cin >> newName;
                    names[i] = newName;
                    cout << "Name updated successfully!\n";
                    break;
                }
                case 2: {
                    float newPrice;
                    cout << "Enter the new price: ";
                    cin >> newPrice;
                    prices[i] = newPrice;
                    cout << "Price updated successfully!\n";
                    break;
                }
                case 3: {
                    int newQuantity;
                    cout << "Enter the new quantity: ";
                    cin >> newQuantity;
                    quantities[i] = newQuantity;
                    cout << "Quantity updated successfully!\n";
                    break;
                }
                default:
                    cout << "Invalid choice. Update canceled.\n";
            }
            return;
        }
    }

    cout << "Item '" << searchName << "' not found in the inventory.\n";
}

void deleteItem(string names[], float prices[], int quantities[], int &numitems) {
    if (numitems == 0) {
        cout << "No items to delete.\n";
        return;
    }

    string searchName;
    cout << "Enter the name of the item to delete: ";
    cin >> searchName;

    for (int i = 0; i < numitems; i++) {
        if (areStringsEqualIgnoreCase(names[i], searchName)) {
            for (int j = i; j < numitems - 1; j++) {
                names[j] = names[j + 1];
                prices[j] = prices[j + 1];
                quantities[j] = quantities[j + 1];
            }
            numitems--;
            cout << "Item deleted successfully!\n";
            return;
        }
    }

    cout << "Item '" << searchName << "' not found in the inventory.\n";
}

void sortItemsByPrice(string names[], float prices[], int quantities[], int numitems) {
    for (int i = 0; i < numitems - 1; i++) {
        for (int j = i + 1; j < numitems; j++) {
            if (prices[i] > prices[j]) {
                float tempPrice = prices[i];
                prices[i] = prices[j];
                prices[j] = tempPrice;

                string tempName = names[i];
                names[i] = names[j];
                names[j] = tempName;

                int tempQuantity = quantities[i];
                quantities[i] = quantities[j];
                quantities[j] = tempQuantity;
            }
        }
    }
    cout << "Items sorted by price.\n";
}


void checkLowStock(string names[], float prices[], int quantities[], int numitems, int threshold) {
    cout << "Low Stock Items (below " << threshold << "):\n";
    bool foundLowStock = false;

    for (int i = 0; i < numitems; i++) {
        if (quantities[i] < threshold) {
            cout << names[i] << " | Quantity: " << quantities[i] << endl;
            foundLowStock = true;
        }
    }

    if (!foundLowStock) {
        cout << "No items below the stock threshold.\n";
    }
}



void clearAllItems(string names[], float prices[], int quantities[], int &numitems) {
    numitems = 0;
    cout << "All items have been removed from the inventory.\n";

    saveInventoryToFile(names, prices, quantities, numitems);
}

void viewItemsByPriceRange(string names[], float prices[], int quantities[], int numitems, float minPrice, float maxPrice) {
    cout << "Items within price range $" << minPrice << " - $" << maxPrice << ":\n";
    bool found = false;
    for (int i = 0; i < numitems; i++) {
        if (prices[i] >= minPrice && prices[i] <= maxPrice) {
            cout << names[i] << " | Price: $" << prices[i] << " | Quantity: " << quantities[i] << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "No items found in this price range.\n";
    }
}

void applyDiscount(string names[], float prices[], int numitems, float discountPercentage) {
    for (int i = 0; i < numitems; i++) {
        prices[i] -= prices[i] * (discountPercentage / 100);
    }
    cout << "A discount of " << discountPercentage << "% has been applied to all items.\n";
}

void findExtremes(string names[], float prices[], int quantities[], int numitems, bool findMostExpensive) {
    if (numitems == 0) {
        cout << "No items in the inventory.\n";
        return;
    }

    int extremeIndex = 0;
    for (int i = 1; i < numitems; i++) {
        if (findMostExpensive ? prices[i] > prices[extremeIndex] : prices[i] < prices[extremeIndex]) {
            extremeIndex = i;
        }
    }

    if (extremeIndex >= 0 && extremeIndex < numitems) {
        cout << (findMostExpensive ? "Most Expensive" : "Cheapest") << " Item:\n";
        cout << "Name: " << names[extremeIndex] << " | Price: $" << prices[extremeIndex] << " | Quantity: " << quantities[extremeIndex] << endl;
    } else {
        cout << "Error: Invalid index.\n";
    }
}

void sortItemsByName(string names[], float prices[], int quantities[], int numitems) {
    for (int i = 0; i < numitems - 1; i++) {
        for (int j = i + 1; j < numitems; j++) {
            if (names[i] > names[j]) {
                swap(names[i], names[j]);
                swap(prices[i], prices[j]);
                swap(quantities[i], quantities[j]);
            }
        }
    }
    cout << "Items sorted alphabetically by name.\n";
}

void purchaseItem(string names[], float prices[], int quantities[], int &numitems) {
    if (numitems == 0) {
        cout << "No items in the inventory to purchase.\n";
        return;
    }

    string searchName;
    int purchaseQuantity;
    cout << "Enter the name of the item you want to buy: ";
    cin >> searchName;

    for (int i = 0; i < numitems; i++) {
        if (areStringsEqual(names[i], searchName)) {
            cout << "Item found:\n";
            cout << "Name: " << names[i] 
                 << " | Price: $" << prices[i] 
                 << " | Quantity available: " << quantities[i] << endl;

            cout << "Enter quantity to purchase: ";
            cin >> purchaseQuantity;

            if (purchaseQuantity > quantities[i]) {
                cout << "Insufficient stock! Only " << quantities[i] << " items are available.\n";
            } else {
                quantities[i] -= purchaseQuantity; 
                cout << "Purchased " << purchaseQuantity << " " << names[i] 
                     << "(s). Remaining stock: " << quantities[i] << endl;
            }
            return;
        }
    }

    cout << "Item '" << searchName << "' not found in the inventory.\n";
}

void loadInventoryFromFile(string names[], float prices[], int quantities[], int &numitems) {
    ifstream inFile("inventory.txt");
    if (!inFile) {
        cout << "No inventory file found. Starting with an empty inventory.\n";
        return;
    }

    string name;
    float price;
    int quantity;

    numitems = 0;

    while (getline(inFile, name)) { 
        if (name.empty()) continue;  

        if (!(inFile >> price >> quantity)) {  
            cout << "Error reading item details. Skipping item.\n";
            break;
        }

        inFile.ignore();  

        names[numitems] = name;
        prices[numitems] = price;
        quantities[numitems] = quantity;
        numitems++;

     
    }

    inFile.close();
    cout << "Inventory loaded from file.\n";
}


int main() {
    string itemnames[100];
    float itemprices[100];
    int itemquantities[100];
    int numitems = 0;  
    int choice;
    const int numUsers = 5; 
    string usernames[numUsers] = {"SirHaider", "Rehan", "Aiman","Wahab", "Fatima"};
    string passwords[numUsers] = {"123", "7342", "6822","0000","789"};

    string inputUsername, inputPassword;
    
 loadInventoryFromFile(itemnames, itemprices, itemquantities, numitems);

    bool loggedIn = false;
while (!loggedIn) {
    string inputUsername, inputPassword;
    cout << "Enter username: ";
    cin >> inputUsername;

    cout << "Enter password: ";
    cin >> inputPassword;

    bool usernameFound = false;
    for (int i = 0; i < numUsers; i++) {
        if (usernames[i] == inputUsername) { 
            usernameFound = true;
            if (passwords[i] == inputPassword) { 
                cout << "Login successful!" << endl;
                loggedIn = true;
            } else {
                cout << "Password is incorrect! Try again.\n";
            }
            break;
        }
    }

    if (!usernameFound) {
        cout << "Invalid username! Try again.\n";
    }
}

do {
    cout << "\nInventory Management System\n";
    cout << "===========================\n";
    cout << "1. Add Item\n";
    cout << "2. View Item List\n";
    cout << "3. Search Item\n";
    cout << "4. Update Item\n";
    cout << "5. Delete Item\n";
    cout << "6. Sort Items by Price\n";
    cout << "7. Check Low Stock\n";
    cout << "8. Clear All Items\n";
    cout << "9. View Items by Price Range\n";
    cout << "10. Apply Discount\n";
    cout << "11. Find Most Expensive/Cheapest Item\n";
    cout << "12. Sort Items by Name\n";
    cout << "13. Purchase Item\n";
    cout << "14. View Saved Inventory\n"; 
    cout << "15. Exit\n";  
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            addItem(itemnames, itemprices, itemquantities, numitems);  
            break;
        case 2:
            showlist(itemnames, itemprices, itemquantities, numitems);
            break;
        case 3:
            searchItem(itemnames, itemprices, itemquantities, numitems);
            break;
        case 4:
            updateItem(itemnames, itemprices, itemquantities, numitems);
            break;
        case 5:
            deleteItem(itemnames, itemprices, itemquantities, numitems);
            break;
        case 6:
            sortItemsByPrice(itemnames, itemprices, itemquantities, numitems);
            break;
        case 7:
            int threshold;
            cout << "Enter the stock threshold: ";
            cin >> threshold;
            checkLowStock(itemnames, itemprices, itemquantities, numitems, threshold);
            break;
        case 8:
            clearAllItems(itemnames, itemprices, itemquantities, numitems);
            break;
        case 9:
            {
                float minPrice, maxPrice;
                cout << "Enter minimum price: ";
                cin >> minPrice;
                cout << "Enter maximum price: ";
                cin >> maxPrice;
                viewItemsByPriceRange(itemnames, itemprices, itemquantities, numitems, minPrice, maxPrice);
            }
            break;
        case 10:
            {
                float discountPercentage;
                cout << "Enter discount percentage: ";
                cin >> discountPercentage;
                applyDiscount(itemnames, itemprices, numitems, discountPercentage);
            }
            break;
        case 11:
            {
                int choice;
                cout << "Find:\n1. Most Expensive Item\n2. Cheapest Item\nEnter your choice: ";
                cin >> choice;
                bool findMostExpensive = (choice == 1);
                findExtremes(itemnames, itemprices, itemquantities, numitems, findMostExpensive);
            }
            break;
        case 12:
            sortItemsByName(itemnames, itemprices, itemquantities, numitems);
            break;
        case 13:
            purchaseItem(itemnames, itemprices, itemquantities, numitems);
            break;
        case 14:
            loadInventoryFromFile(itemnames, itemprices, itemquantities, numitems);
            showlist(itemnames, itemprices, itemquantities, numitems); 
            break;
        case 15:
            saveInventoryToFile(itemnames, itemprices, itemquantities, numitems); 
            cout << "Exiting the system\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
    }
} while (choice != 15);
	return 0;
}  
