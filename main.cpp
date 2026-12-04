#include <iostream>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

struct Reader {
    int id;
    std::string name;
    std::string contact;
    std::string address;
};

std::vector<Reader> readers;
int nextID = 1; 

std::string readReaderAddress() {
    std::string address;
    do {
        std::cout << "Enter address (STUDENT or FACULTY): ";
        std::getline(std::cin, address);
        if (address != "STUDENT" && address != "FACULTY") {
            std::cout << "Invalid address. Enter STUDENT or FACULTY.\n";
        }
    } while (address != "STUDENT" && address != "FACULTY");
    return address;
}

void registerReader() {
    Reader newReader;
    newReader.id = nextID++;
    std::cout << "Enter name: ";
    std::getline(std::cin, newReader.name);
    std::cout << "Enter contact: ";
    std::getline(std::cin, newReader.contact);
    newReader.address = readReaderAddress();

    readers.push_back(newReader);
    std::cout << "Reader registered with ID: " << newReader.id << "\n";
}

// Function to query a reader by ID
void queryReader() {
    int id;
    std::cout << "Enter reader ID to query: ";
    std::cin >> id;
    std::cin.ignore();

    for (const auto& r : readers) {
        if (r.id == id) {
            std::cout << "ID: " << r.id << "\n"
                      << "Name: " << r.name << "\n"
                      << "Contact: " << r.contact << "\n"
                      << "Address: " << r.address << "\n";
            return;
        }
    }
    std::cout << "Reader not found.\n";
}

void modifyReader() {
    int id;
    std::cout << "Enter reader ID to modify: ";
    std::cin >> id;
    std::cin.ignore();

    for (auto& r : readers) {
        if (r.id == id) {
            std::cout << "Enter new name: ";
            std::getline(std::cin, r.name);
            std::cout << "Enter new contact: ";
            std::getline(std::cin, r.contact);
            r.address = readReaderAddress();
            std::cout << "Reader info updated.\n";
            return;
        }
    }
    std::cout << "Reader not found.\n";
}

void listReaders() {
    if (readers.empty()) {
        std::cout << "No readers registered.\n";
        return;
    }
    for (const auto& r : readers) {
        std::cout << "------------------------\n";
        std::cout << "ID: " << r.id << "\n"
                  << "Name: " << r.name << "\n"
                  << "Contact: " << r.contact << "\n"
                  << "Address: " << r.address << "\n";
    }
    std::cout << "------------------------\n";
}

void saveData(const std::string& filename) {
    json j;
    for (const auto& r : readers) {
        j["readers"].push_back({
            {"id", r.id},
            {"name", r.name},
            {"contact", r.contact},
            {"address", r.address}
        });
    }
    std::ofstream ofs(filename);
    if (ofs.is_open()) {
        ofs << j.dump(4);
        std::cout << "Data saved to " << filename << "\n";
    } else {
        std::cerr << "Failed to open file for writing.\n";
    }
}

void loadData(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        std::cout << "No data file found. Starting fresh.\n";
        return;
    }
    json j;
    ifs >> j;
    readers.clear();
    for (const auto& item : j["readers"]) {
        Reader r;
        r.id = item["id"];
        r.name = item["name"];
        r.contact = item["contact"];
        r.address = item["address"];

        if (r.id >= nextID) nextID = r.id + 1;

        readers.push_back(r);
    }
    std::cout << "Data loaded from " << filename << "\n";
}

void showMenu() {
    std::cout << "\n=== Reader Management Menu ===\n";
    std::cout << "1. Register new reader\n";
    std::cout << "2. Query reader by ID\n";
    std::cout << "3. Modify reader info\n";
    std::cout << "4. List all readers\n";
    std::cout << "5. Save data\n";
    std::cout << "6. Load data\n";
    std::cout << "0. Exit\n";
    std::cout << "Select an option: ";
}

int main() {
    loadData("readers.json"); 

    int choice;
    do {
        showMenu();
        std::cin >> choice;
        std::cin.ignore(); 

        switch (choice) {
            case 1:
                registerReader();
                break;
            case 2:
                queryReader();
                break;
            case 3:
                modifyReader();
                break;
            case 4:
                listReaders();
                break;
            case 5:
                saveData("readers.json");
                break;
            case 6:
                loadData("readers.json");
                break;
            case 0:
                std::cout << "Exiting program.\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    saveData("readers.json");
    return 0;
}