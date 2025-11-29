#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cctype>
#include <limits.h>
#include <map>
#include <unordered_map>
using namespace std;

// Utility function to convert string to uppercase
inline void toUpper(string &s)
{
    for (char &c : s)
        c = toupper(c);
}

// Utility function to print a horizontal line/separator
inline void br(char c)
{
    cout << setfill(c) << setw(105) << '\n'
         << setfill(' ');
}

// Constants for data validation and business rules
const int MAX_YEAR = 2025;                        // Maximum allowed car year
const int MAX_LICENSE_PLATE_LENGTH = 7;           // Standard license plate length
const string CAR_DATABASE = "./car_database.txt"; // Data storage file

// Enum class representing possible car status
enum class CarStatus
{
    UNDEFINED,  // Default/unknown status
    AVAILABLE,  // Car is available for sale
    RESERVED,   // Car is reserved for a customer
    SOLD,       // Car has been sold
    MAINTENANCE // Car is in maintenance
};

/**
 * Car class representing a vehicle in the inventory
 * Demonstrates encapsulation, validation, and serialization
 */
class Car
{
private:
    // Private data members
    string licensePlate; // Unique identifier (format: A123456)
    string make;         // Manufacturer (e.g., TOYOTA)
    string model;        // Model name (e.g., CAMRY)
    int year;            // Manufacturing year (2000-2025)
    int mileage;         // Current mileage (cannot decrease)
    double price;        // Selling price (non-negative)
    CarStatus status;    // Current availability status

public:
    /**
     * Constructor: Direct initialization with parameters
     *          Member initialization list + setter validation
     */
    Car(const string &_licensePlate, const string &_make = "", const string &_model = "", const int &_year = MAX_YEAR, const int &_mileage = 0, const double &_price = 0, CarStatus _status = CarStatus::UNDEFINED)
        : licensePlate(_licensePlate), make(_make), model(_model), year(_year), mileage(_mileage), price(_price), status(_status)
    {
        // Setters for validation to ensure data integrity
        setLicensePlate(_licensePlate);
        setMakeModel(_make, _model);
        setYear(_year);
        updateMileage(_mileage);
        setPrice(_price);
    }

    ~Car() = default;

    // Getter methods - provide read-only access to private members
    string getLicensePlate() const { return licensePlate; }
    string getMake() const { return make; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    int getMileage() const { return mileage; }
    double getPrice() const { return price; }
    CarStatus getStatus() const { return status; }

    // Setter methods
    /**
     * Set license plate with validation
     * Format: First character uppercase letter, remaining characters digits
     */
    void setLicensePlate(const string &newPlate)
    {
        if (!isValidLicensePlate(newPlate))
        {
            cerr << "*** Error: License Plate is missing!" << endl;
            return;
        }
        licensePlate = newPlate;
    }

    /**
     * Set make and model with validation
     * Converts to uppercase and validates character set
     */
    void setMakeModel(const string &newMake, const string &newModel)
    {
        if (!isValidMakeModel(newMake, newModel))
        {
            make = model = "UNDEFINED"; // Set to UNDEFINED if validation fails
            cerr << "^^^ Warning: Make/Model is UNDEFINED!" << endl;
            return;
        }
        make = newMake, model = newModel;
        toUpper(make); // Normalize to uppercase
        toUpper(model);
    }

    /**
     * Set year with validation
     * Constrain year between 2000 and MAX_YEAR
     */
    void setYear(const int &newYear)
    {
        year = (newYear >= 2000 && newYear <= MAX_YEAR) ? newYear : MAX_YEAR;
    }

    /**
     * Update mileage with validation
     * Mileage cannot be negative and cannot decrease
     */
    void updateMileage(const int &newMileage)
    {
        if (newMileage < 0)
        {
            cerr << "*** Error: Mileage cannot be negative!" << endl;
            return;
        }
        if (newMileage >= mileage)
        {
            mileage = newMileage; // Normal case - mileage increases
        }
        else
        {
            // Violation - Mileage cannot decrease
            cerr << "^^^ Warning: New mileage (" << newMileage
                 << ") cannot be less than current mileage (" << mileage
                 << ") for car: [" << licensePlate << "]." << endl;
        }
    }

    /**
     * Set price with validation
     * Price cannot be negative - set to 0 if invalid
     */
    void setPrice(const double &newPrice)
    {
        price = (newPrice < 0) ? 0 : newPrice;
    }

    // Set status - Convert string to enum using helper function
    void setStatus(const string &statusStr)
    {
        status = stringToStatus(statusStr);
    }

    /**
     * Static validation method for license plate format
     * Format: [A-Z][0-9]{1,6} (1 uppercase letter + 1-6 digits)
     */
    static bool isValidLicensePlate(const string &plate)
    {
        // Check: first char uppercase, not empty, within length limit
        if (!(plate[0] >= 'A' && plate[0] <= 'Z') || plate.empty() || plate.size() > MAX_LICENSE_PLATE_LENGTH)
            return false;

        // Check remaining characters are all digits
        for (int i = 1; plate[i]; ++i)
        {
            if (!isdigit(plate[i]))
                return false;
        }

        return true;
    }

    // Static validation for make and model strings
    static bool isValidMakeModel(const string &newMake, const string &newModel)
    {
        if (newMake.empty() || newModel.empty())
            return false;

        // Prevent delimiter characters that could break file format
        if (newMake.find('|') != string::npos || newModel.find('|') != string::npos)
            return false;

        // Define allowed character sets for make and model
        string validMakeChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz- ";
        string validModelChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz -0123456789";

        // Check if strings contain only allowed characters
        return newMake.find_first_not_of(validMakeChars) == string::npos &&
               newModel.find_first_not_of(validModelChars) == string::npos;
    }

    // Convert CarStatus enum to human-readable string
    static string statusToString(CarStatus status)
    {
        switch (status)
        {
        case CarStatus::UNDEFINED:
            return "UNDEFINED";
        case CarStatus::AVAILABLE:
            return "AVAILABLE";
        case CarStatus::RESERVED:
            return "RESERVED";
        case CarStatus::SOLD:
            return "SOLD";
        case CarStatus::MAINTENANCE:
            return "MAINTENANCE";
        default:
            return "UNDEFINED";
        }
    }

    // Convert string to CarStatus enum (case-insensitive)
    static CarStatus stringToStatus(const string &statusStr)
    {
        string upperStatus = statusStr;
        toUpper(upperStatus); // Normalize to uppercase for comparison

        if (upperStatus == "AVAILABLE")
            return CarStatus::AVAILABLE;
        if (upperStatus == "RESERVED")
            return CarStatus::RESERVED;
        if (upperStatus == "SOLD")
            return CarStatus::SOLD;
        if (upperStatus == "MAINTENANCE")
            return CarStatus::MAINTENANCE;
        return CarStatus::UNDEFINED; // Default for unknown strings
    }

    /**
     * Serialize car data to string for file storage
     * Uses pipe delimiter for field separation
     */
    string serialize() const
    {
        ostringstream oss;
        oss << licensePlate << '|'
            << make << '|'
            << model << '|'
            << year << '|'
            << mileage << '|'
            << price << '|'
            << statusToString(status);
        return oss.str();
    }

    /**
     * Static method to create Car object from serialized string
     * Performs string parsing and type conversion
     */
    static Car deserialize(const string &data)
    {
        istringstream iss(data);
        string token;
        vector<string> tokens;

        // Parse all pipe-delimited fields into vector
        while (getline(iss, token, '|'))
        {
            tokens.push_back(token);
        }

        // Create Car object using vector elements
        return Car(tokens[0], tokens[1], tokens[2], stoi(tokens[3]), stoi(tokens[4]), stod(tokens[5]), stringToStatus(tokens[6]));
    }

    // Display a formatted table header for vehicle inventory data
    static void displayTableHeader()
    {
        br('-');
        cout << left << setw(16) << "License Plate"
             << setw(16) << "Make"
             << setw(23) << "Model"
             << setw(8) << "Year"
             << setw(15) << "Mileage(mi)"
             << setw(15) << "Price($)"
             << setw(12) << "Status"
             << right << '\n';
    }

    /**
     * Overloaded output stream operator for displaying Car objects
     * Formats car data in a tabular row that aligns with displayTableHeader()
     */
    friend ostream &operator<<(ostream &out, const Car &obj)
    {
        // Draw separator line matching the header width
        br('-');
        out << left << setw(16) << obj.licensePlate
            << setw(16) << obj.make
            << setw(23) << obj.model
            << setw(8) << obj.year
            << setw(15) << obj.mileage
            << setw(15) << fixed << setprecision(2) << obj.price
            << setw(12) << statusToString(obj.status)
            << right;
        return out;
    }
};

/**
 * Enum for update operation types
 * Used in menu system for update choices
 */
enum class InventoryUpdates
{
    L_PLATE = 1, // Update license plate
    MAKE_MODEL,  // Update make and model
    YEAR,        // Update year
    MILEAGE,     // Update mileage
    PRICE,       // Update price
    STATUS       // Update status
};

/**
 * Enum for search category types
 * Used in display and search operations
 */
enum class Categories
{
    MAKE = 2, // Search by manufacturer
    MODEL,    // Search by model name
    STATUS    // Search by status
};

// InputUtils namespace - collection of input validation functions
namespace InputUtils
{
    // Get string input with prompt
    string getStringInput(const string &prompt)
    {
        string input = "";
        cout << "   >>> " << prompt << ": "; // Display formatted prompt
        // Loop until valid non-empty input is received
        while (!getline(cin, input) || input.size() == 0)
            cout << "~~~ Invalid input!\n   >>> ";
        return input;
    }

    //  Get integer input with range validation
    int getIntInput(const string &prompt, int min = 0, int max = INT_MAX)
    {
        int value;
        cout << "   >>> " << prompt << ": ";
        // Continue looping until valid integer within range is received
        while (!(cin >> value) || value < min || value > max)
        {
            cout << "~~~ Invalid input!\n   >>> Enter a number between "
                 << min << " and " << max << ": ";
            // Clear error flags if cin entered fail state (non-integer input)
            cin.clear();
            // Clear invalid input from buffer
            cin.ignore(1000, '\n');
        }
        // Remove trailing newline after successful input
        cin.ignore(1000, '\n');
        return value;
    }

    // Get double input with non-negative validation
    double getDoubleInput(const string &prompt)
    {
        double value;
        cout << "   >>> " << prompt << ": ";
        while (!(cin >> value) || value < 0)
        {
            cout << "~~~ Invalid input!\n   >>> Enter a positive number: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore(1000, '\n');
        return value;
    }

    // Get yes/no input with validation
    bool yesNoInput(const string &prompt)
    {
        string input;
        cout << "\n   >>> " << prompt << "? (YES/NO): ";
        // Keep asking until we get valid input
        while (getline(cin, input))
        {
            // Make the input ALL CAPS so we don't care about capitalization
            toUpper(input);
            if (input == "YES")
                return true;
            else if (input == "NO")
                return false;
            // Go back if input rather than YES or NO
            else
                cout << "~~~ Invalid input!\n   >>> Please enter (YES or NO): ";
        }
        return false;
    }

    // Helper function for menu choice validation
    const int getChoiceHelp(int min, int max)
    {
        int choice;
        while (!(cin >> choice) || choice < min || choice > max)
        {
            cout << "~~~ Invalid choice!\n   >>> Please enter " << min << '-' << max << ": ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore(1000, '\n');
        return choice;
    }
}

// Inventory class - manages collection of cars
class Inventory
{
private:
    // Main storage - license plate to Car mapping
    map<string, Car> cars; // Maintains sorted order by license plate
    // Category indices
    // Maps manufacturer names to lists of cars from that manufacturer
    unordered_map<string, vector<Car>> categoryMake;
    // Maps model names to lists of cars of that model
    unordered_map<string, vector<Car>> categoryModel;
    // Maps status values to lists of cars with that status
    unordered_map<string, vector<Car>> categoryStatus;

    // Prevent copying of Inventory
    Inventory(const Inventory &) = delete;
    Inventory &operator=(const Inventory &) = delete;

    // Load inventory data from file
    bool loadFromFile()
    {
        // Create input file stream object for database file
        ifstream file(CAR_DATABASE);
        if (!file.is_open()) // Starting with an empty file
        {
            cout << "^^^ Info: No existing database found. Starting with empty inventory." << endl;
            return true;
        }

        string line;         // A buffer to hold each line read from the file
        int loadedCount = 0; // Track number of loaded cars
        // Read file line by line until end of file
        while (getline(file, line))
        {
            // Convert serialized string back into Car object
            // deserialize() parses pipe-delimited fields and creates Car instance
            Car tempCar = Car::deserialize(line);
            // Add car to main storage using license plate as key
            cars.insert({tempCar.getLicensePlate(), tempCar});

            // Add car to all category indices
            categoryMake[tempCar.getMake()].push_back(tempCar);
            categoryModel[tempCar.getModel()].push_back(tempCar);
            categoryStatus[Car::statusToString(tempCar.getStatus())].push_back(tempCar);

            ++loadedCount;
        }

        file.close();
        return true; // file loaded successfully
    }

    // Save inventory data to file
    bool saveToFile()
    {
        // Create output file stream object for database file
        ofstream file(CAR_DATABASE);
        if (!file.is_open())
        {
            cerr << "*** Error: Could not open " << CAR_DATABASE << " for writing!" << endl;
            return false;
        }

        // Serialize each car and write to file
        for (const auto &car : cars)
            file << car.second.serialize() << '\n';

        file.close();
        return true; // All data successfully saved to file
    }

    /**
     * Helper method to remove car from specific category
     * Used during updates and deletions to maintain category integrity
     */
    void removeFromCategoryHelper(const Car &car, unordered_map<string, vector<Car>> &category, const string &key)
    {
        // Find the vector associated with the category key
        auto it = category.find(key);
        if (it != category.end()) // Check if the category bucket exists
        {
            // Get reference to the actual vector of cars in this category
            vector<Car> &vec = it->second;
            int i = 0;
            // Search for the car in category vector
            for (Car &c : vec)
            {
                // Identify target car by unique license plate
                if (c.getLicensePlate() == car.getLicensePlate())
                    break; // Found target car
                ++i;       // Track position index for later removal
            }
            // If car found! Remove car from category vector using its position index
            if (i != vec.size())
                vec.erase(vec.begin() + i);
        }
    }

    /**
     * Handles the process of moving car between categories
     * Removes from old categories and adds to new categories
     */
    void updateCategoryHelper(const Car &oldCar, const Car &newCar)
    {
        // Update make category
        removeFromCategoryHelper(oldCar, categoryMake, oldCar.getMake());
        categoryMake[newCar.getMake()].push_back(newCar);
        // Update model category
        removeFromCategoryHelper(oldCar, categoryModel, oldCar.getModel());
        categoryModel[newCar.getModel()].push_back(newCar);
        // Update status category
        removeFromCategoryHelper(oldCar, categoryStatus, Car::statusToString(oldCar.getStatus()));
        categoryStatus[Car::statusToString(newCar.getStatus())].push_back(newCar);
    }

public:
    // Constructor - automatically loads data from file
    Inventory()
    {
        loadFromFile();
    }

    // Destructor - automatically saves data to file when program exits
    ~Inventory()
    {
        if (!saveToFile())
            cerr << "*** Error: Inventory data may not have been saved correctly!" << endl;
    }

    // Check if car exists by license plate
    bool foundCar(const string &licensePlate) const
    {
        auto it = cars.find(licensePlate);
        return (it != cars.end());
    }

    // Display single car information
    void displayCar(const string &licensePlate) const
    {
        if (foundCar(licensePlate))
        {
            Car::displayTableHeader();
            cout << cars.at(licensePlate) << endl;
            return;
        }
        cout << "--- Car Not Found! ---" << endl;
    }

    // Add new car to inventory with validation
    bool addCar(const Car &newCar)
    {
        if (!Car::isValidLicensePlate(newCar.getLicensePlate()))
        {
            cerr << "*** Error: Cannot add invalid car to inventory!" << endl;
            return false;
        }

        // Add to main storage AND category maps simultaneously
        cars.insert({newCar.getLicensePlate(), newCar});
        categoryMake[newCar.getMake()].push_back(newCar);
        categoryModel[newCar.getModel()].push_back(newCar);
        categoryStatus[Car::statusToString(newCar.getStatus())].push_back(newCar);
        saveToFile(); // Persist changes
        return true;  // Car added successfully
    }

    // Update existing car attributes
    bool updateCar(const string &licensePlate, InventoryUpdates choice)
    {
        auto it = cars.find(licensePlate);
        if (it == cars.end())
        {
            return false; // Car not found
        }
        // Create a copy to preserve original car state for category cleanup
        Car oldCar = it->second;
        string temp;
        // Process user-selected update operation
        switch (choice)
        {
        case InventoryUpdates::L_PLATE:
        {
            // License plate is the map key - requires structural changes
            cout << "   >>> Enter new License Plate: ";
            getline(cin, temp);
            Car updatedCar = it->second;
            updatedCar.setLicensePlate(temp); // Update car object internally
            cars.insert({temp, updatedCar});  // Re-insert with new key
            cars.erase(it);                   // Remove entry with old key
        }
        break;
        case InventoryUpdates::MAKE_MODEL:
        {
            // Update both make and model simultaneously
            cout << "   >>> Enter new Make: ";
            getline(cin, temp);
            string model;
            cout << "   >>> Enter new Model: ";
            getline(cin, model);
            it->second.setMakeModel(temp, model);
            break;
        }
        case InventoryUpdates::YEAR:
            // Update year
            cout << "   >>> Enter new Year: ";
            getline(cin, temp);
            it->second.setYear(stoi(temp));
            break;
        case InventoryUpdates::MILEAGE:
            // Update mileage - cannot decrease
            cout << "   >>> Enter new Mileage: ";
            getline(cin, temp);
            it->second.updateMileage(stoi(temp));
            break;
        case InventoryUpdates::PRICE:
            // Update price - cannot be negative
            cout << "   >>> Enter new Price: ";
            getline(cin, temp);
            it->second.setPrice(stod(temp));
            break;
        case InventoryUpdates::STATUS:
            // Status update with string-to-enum conversion
            cout << "   >>> Enter new Status (AVAILABLE/RESERVED/SOLD/MAINTENANCE): ";
            getline(cin, temp);
            it->second.setStatus(temp);
            break;
        }
        // Remove from old categories, add to new categories
        updateCategoryHelper(oldCar, it->second);
        saveToFile(); // Persist changes
        return true;
    }

    /**
     * Remove car from inventory with confirmation
     * from all storage locations (main map + all category indices)
     */
    bool removeCar(const string &licensePlate)
    {
        auto it = cars.find(licensePlate);
        if (it != cars.end())
        {
            // Display car information for user confirmation before deletion
            Car::displayTableHeader();
            cout << it->second << endl;
            if (InputUtils::yesNoInput("Confirm Deletion"))
            {
                // Preserve car data for category cleanup
                Car tempCar = it->second;
                // Remove from main storage
                cars.erase(it);
                // Remove from all category indices
                removeFromCategoryHelper(tempCar, categoryMake, tempCar.getMake());
                removeFromCategoryHelper(tempCar, categoryModel, tempCar.getModel());
                removeFromCategoryHelper(tempCar, categoryStatus, Car::statusToString(tempCar.getStatus()));
                saveToFile(); // Persist changes
                return true;  // Car completely removed
            }
            else
            {
                cerr << "*** Error: Car removal failed!" << endl;
                return false;
            }
        }
        cout << "--- Car Not Found! ---" << endl;
        return false;
    }

    // Display all cars in the inventory
    void showAllCars() const
    {
        // Handle empty inventory case
        if (cars.empty())
        {
            cout << "Inventory is empty!" << endl;
            return;
        }
        // Display inventory summary with count
        cout << "=== Car Inventory (" << cars.size() << " cars) ===" << endl;
        Car::displayTableHeader();
        // Iterate through all cars in sorted order (map property)
        for (auto it = cars.begin(); it != cars.end(); ++it)
            cout << it->second << endl;
    }

    /**
     * Display cars filtered by category (make, model, or status)
     * choice: The category value to filter by (e.g., "HONDA", "CIVIC", "SOLD")
     * ctg: The category type to filter by (make, model, or status)
     */
    void showCarsByCategory(const string &choice, int ctg)
    {
        // Convert integer choice to type-safe enum
        Categories tempCtg = static_cast<Categories>(ctg);
        switch (tempCtg)
        {
        case Categories::MAKE:
            // Check if category exists and has cars
            if (categoryMake[choice].empty())
            {
                cout << "No " << choice << " in the inventory!" << endl;
                return;
            }
            // Display category header
            cout << "=== " << choice << " (" << categoryMake[choice].size()
                 << (categoryMake[choice].size() == 1 ? ") car ===" : ") cars ===") << endl;
            Car::displayTableHeader();
            // Iterate through pre-filtered category vector
            for (const auto &car : categoryMake[choice])
            {
                cout << car << endl;
            }
            break;
        case Categories::MODEL:
            if (categoryModel[choice].empty())
            {
                cout << "No " << choice << " in the inventory!" << endl;
                return;
            }
            cout << "=== " << choice << " (" << categoryModel[choice].size()
                 << (categoryModel[choice].size() == 1 ? ") car ===" : ") cars ===") << endl;
            Car::displayTableHeader();
            for (const auto &car : categoryModel[choice])
            {
                cout << car << endl;
            }
            break;
        case Categories::STATUS:
            if (categoryStatus[choice].empty())
            {
                cout << "No car with " << choice << " status in the inventory!" << endl;
                return;
            }
            // Special formatting for MAINTENANCE status
            if (choice == "MAINTENANCE")
            {
                cout << "=== " << categoryStatus[choice].size()
                     << (categoryStatus[choice].size() == 1 ? " car ===" : " cars in MAINTENANCE ===") << endl;
            }
            else
            {
                cout << "=== " << categoryStatus[choice].size() << ' ' << choice
                     << (categoryStatus[choice].size() == 1 ? " car ===" : " cars ===") << endl;
            }
            Car::displayTableHeader();
            for (const auto &car : categoryStatus[choice])
            {
                cout << car << endl;
            }
            break;
        }
    }
};

/**
 * enum for main menu options with explicit values
 * Each option corresponds to a major functionality of the system
 */
enum class MainMenu
{
    ADD_CAR = 1, // Add a new car to inventory
    DISPLAY_CAR, // Search and display a single car
    MODIFY_CAR,  // Update existing car attributes
    DELETE_CAR,  // Remove car from inventory
    DISPLAY_ALL, // Show multiple cars (all or filtered)
    EXIT         // Terminate the application
};

/**
 * App class - main application controller
 * Handles user interface and menu navigation
 */
class App
{
private:
    Inventory inv; // Composition - App HAS-A Inventory

public:
    App() {}
    ~App() {}

    /**
     * Application entry point - the "main" method of the App class
     * Displays welcome screen and starts the main interaction loop
     */
    void start()
    {
        br('=');
        // Display welcome banner
        cout << "*\\_____________________________________________           ______                                      /* " << endl;
        cout << "**\\     === Car Inventory Management System ===        __/__||__\\__                                  /** " << endl;
        cout << "***\\-------------------------------------------       |             \\                               /*** " << endl;
        cout << "****\\                                                  -(O)-----(O)--                              /**** " << endl;
        br('=');
        handleInput(); // Start the main interactive loop
    }

private:
    /**
     * Display main menu options
     * Show all available operations to the user
     */
    void displayMainMenu()
    {
        cout << "\t1. Add New Car" << endl;
        cout << "\t2. Display Car" << endl;
        cout << "\t3. Update Car" << endl;
        cout << "\t4. Delete Car" << endl;
        cout << "\t5. Display Cars" << endl;
        cout << "\t6. Exit" << endl;
        cout << "   >>> Choose an option (1-6): ";
    }

    /**
     * Display modification options and get user choice
     * Show all car attributes that can be modified
     */
    const int modifyCarHelp()
    {
        int min = static_cast<int>(InventoryUpdates::L_PLATE);
        int max = static_cast<int>(InventoryUpdates::STATUS);
        cout << "\tWhat To Modify: " << endl;
        cout << "\t\t" << static_cast<int>(InventoryUpdates::L_PLATE) << ". License Plate" << endl;
        cout << "\t\t" << static_cast<int>(InventoryUpdates::MAKE_MODEL) << ". Make/Model" << endl;
        cout << "\t\t" << static_cast<int>(InventoryUpdates::YEAR) << ". Year" << endl;
        cout << "\t\t" << static_cast<int>(InventoryUpdates::MILEAGE) << ". Mileage" << endl;
        cout << "\t\t" << static_cast<int>(InventoryUpdates::PRICE) << ". Price" << endl;
        cout << "\t\t" << static_cast<int>(InventoryUpdates::STATUS) << ". Status" << endl;
        cout << "\t   >>> Enter Your Choice(" << min << '-' << max << "): ";
        // Input validation for consistent behavior
        return (InputUtils::getChoiceHelp(min, max));
    }

    /**
     * Display car viewing options submenu
     * Allow user to choose how to view cars
     */
    const int displayCarsHelp(int min = 1, int max = 4)
    {
        cout << "\t\t1. Show all cars" << endl;
        cout << "\t\t2. Show cars by 'make'" << endl;
        cout << "\t\t3. Show cars by 'model'" << endl;
        cout << "\t\t4. Show cars by 'status'" << endl;
        cout << "   >>> Choose an option (" << min << '-' << max << "): ";
        return (InputUtils::getChoiceHelp(min, max));
    }

    /**
     * Main input handling loop - the core of the application
     * Processes user menu selections and delegates to appropriate functions
     * Runs continuously until user chooses to exit
     */
    void handleInput()
    {
        while (1) // Infinite loop until exit chosen
        {
            displayMainMenu();
            // Get input as a validated MainMenu enum
            MainMenu choice = (MainMenu)(InputUtils::getChoiceHelp((int)(MainMenu::ADD_CAR), (int)(MainMenu::EXIT)));
            switch (choice)
            {
            case MainMenu::ADD_CAR: // Continuous add mode - user can add multiple cars in sequence
                cout << setfill('#') << setw(60) << "  Add New Car" << endl;
                while (1)
                {
                    addNewCar();
                    if (!InputUtils::yesNoInput("Add More"))
                        break;
                }
                br('=');
                break;
            case MainMenu::DISPLAY_CAR: // Continuous search mode
                cout << setfill('#') << setw(60) << "  Search for a Car" << endl;
                while (1)
                {
                    searchCar();
                    if (!InputUtils::yesNoInput("Search More"))
                        break;
                }
                br('=');
                break;
            case MainMenu::MODIFY_CAR: // Continuous modify mode
                cout << setfill('#') << setw(60) << "  Modify a Car" << endl;
                while (1)
                {
                    modifyCar();
                    if (!InputUtils::yesNoInput("Modify More"))
                        break;
                }
                br('=');
                break;
            case MainMenu::DELETE_CAR: // Continuous delete mode
                cout << setfill('#') << setw(60) << "  Delete a Car" << endl;
                while (1)
                {
                    deleteCar();
                    if (!InputUtils::yesNoInput("Delete More"))
                        break;
                }
                br('=');
                break;
            case MainMenu::DISPLAY_ALL: // Flexible display mode with multiple viewing options
                cout << setfill('#') << setw(60) << "  Display Cars" << endl;
                while (1)
                {
                    // Get display preference
                    int ctgChoice = displayCarsHelp();
                    // Determine what filter value user wants based on their choice
                    string strChoice = (ctgChoice == 2)   ? InputUtils::getStringInput("Enter 'make'")
                                       : (ctgChoice == 3) ? InputUtils::getStringInput("Enter 'model'")
                                       : (ctgChoice == 4) ? InputUtils::getStringInput("Enter 'status'")
                                                          : "DEFAULT"; // Show all cars
                    displayCars(strChoice, ctgChoice);
                    if (!InputUtils::yesNoInput("Display More"))
                        break;
                }
                br('=');
                break;
            case MainMenu::EXIT:
                cout << setfill(' ') << "Thank you for visiting us! See you soon ;)\n"
                     << endl;
                return; // Exit application
            }
        }
    }

    /**
     * Add new car
     * Guides user through input with validation
     */
    void addNewCar()
    {
        // Get and validate license plate (primary key)
        string licencePlate = InputUtils::getStringInput("Enter New License Plate");
        // Check for duplicates before proceeding
        if (inv.foundCar(licencePlate))
        {
            cerr << "*** Error: Car with License Plate:[" << licencePlate << "] already exists!" << endl;
            return; // Early exit - duplicate found
        }
        // Validate license plate format
        if (!Car::isValidLicensePlate(licencePlate))
        {
            cerr << "*** Error: Invalid License Plate! Valid License Plate is: [A~Z][0~9]" << endl;
            return; // Early exit - invalid format
        }
        // Get and validate make and model
        string make = InputUtils::getStringInput("Enter New Make");
        string model = InputUtils::getStringInput("Enter New Model");
        if (!Car::isValidMakeModel(make, model))
        {
            cerr << "*** Error: Invalid Make/Model!" << endl
                 << "\tAllowed Characters for Make: (A~Z),(a~z) and (0~9)" << endl
                 << "\tAllowed Characters for Model: (A~Z),(a~z),(0~9) and '-'" << endl;
            return;
        }
        // Get numeric attributes with range validation
        int year = InputUtils::getIntInput("Enter New Year", 2000, MAX_YEAR);
        int mileage = InputUtils::getIntInput("Enter New Mileage(mi)");
        double price = InputUtils::getDoubleInput("Enter New Price($)");
        // Get status with automatic conversion from string to enum
        string str_status = InputUtils::getStringInput("Enter New Status (AVAILABLE/RESERVED/SOLD/MAINTENANCE/UNDEFINED(Default))");

        // All validation passed - safe to create and add
        inv.addCar(Car(licencePlate, make, model, year, mileage, price, Car::stringToStatus(str_status)));
    }

    /**
     * Search and display a single car by license plate
     * Shows car details in formatted table view
     */
    void searchCar()
    {
        string licencePlate = InputUtils::getStringInput("Enter License Plate");
        if (!Car::isValidLicensePlate(licencePlate))
        {
            cerr << "*** Error: Invalid License Plate!" << endl;
            return;
        }

        inv.displayCar(licencePlate); // Delegate to inventory for actual display
    }

    /**
     * Modify existing car attributes
     * Uses submenu to determine which attribute to update
     */
    void modifyCar()
    {
        string licencePlate = InputUtils::getStringInput("Enter License Plate");
        if (!Car::isValidLicensePlate(licencePlate))
        {
            cerr << "*** Error: Invalid License Plate!" << endl;
            return;
        }
        if (!inv.foundCar(licencePlate))
        {
            cout << "--- Car Not Found! ---" << endl;
            return;
        }
        // Get modification type and delegate to inventory
        inv.updateCar(licencePlate, static_cast<InventoryUpdates>(modifyCarHelp()));
    }

    /**
     * Delete car from inventory with confirmation
     * Handles all validation and user confirmation
     */
    void deleteCar()
    {
        string licencePlate = InputUtils::getStringInput("Enter License Plate");
        if (!Car::isValidLicensePlate(licencePlate))
        {
            cerr << "*** Error: Invalid License Plate!" << endl;
            return;
        }
        inv.removeCar(licencePlate); // Delegate to inventory (handles confirmation)
    }

    /**
     * Display cars based on user-selected filter criteria
     * Flexible method that handles both "show all" and filtered views
     * strChoice: The filter value (make, model, status, or "DEFAULT")
     * ctgChoice: The type of filter (1=all, 2=make, 3=model, 4=status)
     */
    void displayCars(string &strChoice, int ctgChoice)
    {
        toUpper(strChoice); // Normalize for case-insensitive category lookup
        if (strChoice == "DEFAULT")
        {
            inv.showAllCars(); // Show complete inventory
        }
        else
        {
            // Show filtered view using pre-built category indices
            inv.showCarsByCategory(strChoice, ctgChoice);
        }
    }
};

/**
 * Main function - application entry point
 * All application logic delegated to App class
 */
int main()
{
    system("cls"); // Clear console

    App app;     // Create application instance
    app.start(); // Start application

    return 0; // Successful execution
}
