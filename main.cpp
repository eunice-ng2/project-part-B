#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <charconv>
#include <limits>
#include <utility>

struct Reader {
    int id;
    std::string name;
    std::string contact;
    std::string address;
};

std::vector<Reader> readers;
int nextID = 1; 

std::string encodeField(const std::string& value) {
    std::string encoded;
    for (char ch : value) {
        switch (ch) {
            case '\\': encoded += "\\\\"; break;
            case '\t': encoded += "\\t"; break;
            case '\n': encoded += "\\n"; break;
            case '\r': encoded += "\\r"; break;
            default: encoded += ch; break;
        }
    }
    return encoded;
}

bool decodeField(const std::string& encoded, std::string& value) {
    value.clear();
    for (std::size_t i = 0; i < encoded.size(); ++i) {
        if (encoded[i] != '\\') {
            value += encoded[i];
            continue;
        }
        if (++i == encoded.size()) return false;
        switch (encoded[i]) {
            case '\\': value += '\\'; break;
            case 't': value += '\t'; break;
            case 'n': value += '\n'; break;
            case 'r': value += '\r'; break;
            default: return false;
        }
    }
    return true;
}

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
    std::ofstream ofs(filename);
    if (!ofs.is_open()) {
        std::cerr << "Failed to open file for writing.\n";
        return;
    }

    for (const auto& r : readers) {
        ofs << r.id << '\t' << encodeField(r.name) << '\t'
            << encodeField(r.contact) << '\t' << encodeField(r.address) << '\n';
    }
    if (!ofs) {
        std::cerr << "Failed to write data to " << filename << ".\n";
        return;
    }
    std::cout << "Data saved to " << filename << "\n";
}

void loadData(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        std::cout << "No data file found. Starting fresh.\n";
        return;
    }

    std::vector<Reader> loadedReaders;
    int loadedNextID = 1;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(ifs, line)) {
        ++lineNumber;
        std::vector<std::string> fields;
        std::size_t start = 0;
        while (true) {
            const std::size_t delimiter = line.find('\t', start);
            fields.push_back(line.substr(start, delimiter - start));
            if (delimiter == std::string::npos) break;
            start = delimiter + 1;
        }

        int id;
        const char* idStart = fields[0].data();
        const char* idEnd = idStart + fields[0].size();
        const auto result = std::from_chars(idStart, idEnd, id);
        if (fields.size() != 4 || result.ec != std::errc{} ||
            result.ptr != idEnd || id <= 0 ||
            id == std::numeric_limits<int>::max()) {
            std::cerr << "Invalid data at line " << lineNumber << " in "
                      << filename << ". Existing reader data was not changed.\n";
            return;
        }

        Reader r;
        r.id = id;
        if (!decodeField(fields[1], r.name) ||
            !decodeField(fields[2], r.contact) ||
            !decodeField(fields[3], r.address)) {
            std::cerr << "Invalid escape sequence at line " << lineNumber
                      << " in " << filename
                      << ". Existing reader data was not changed.\n";
            return;
        }

        if (r.id >= loadedNextID) loadedNextID = r.id + 1;
        loadedReaders.push_back(r);
    }

    if (ifs.bad()) {
        std::cerr << "Failed to read data from " << filename
                  << ". Existing reader data was not changed.\n";
        return;
    }

    readers = std::move(loadedReaders);
    nextID = loadedNextID;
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
    loadData("readers.tsv");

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
                saveData("readers.tsv");
                break;
            case 6:
                loadData("readers.tsv");
                break;
            case 0:
                std::cout << "Exiting program.\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    saveData("readers.tsv");
    return 0;
}