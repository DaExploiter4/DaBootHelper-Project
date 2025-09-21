#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>

// Use the standard namespace to simplify code
namespace fs = std::filesystem;

// The program's internal state
struct AppState {
    std::string privileges = "user";
};

// Function to log actions to a file
void log_action(const std::string& command, const std::string& result, const std::string& path = "") {
    std::time_t now = std::time(nullptr);
    char timestamp[100];
    if (std::strftime(timestamp, sizeof(timestamp), "%I:%M %p %d/%m/%y", std::localtime(&now))) {
        std::ofstream log_file("daboothelper.log", std::ios::app);
        if (log_file.is_open()) {
            log_file << timestamp << ": " << command << ": " << result;
            if (!path.empty()) {
                log_file << " on path: " << path;
            }
            log_file << std::endl;
        }
    }
}

// Function to clear the console screen
void clear_screen() {
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}

// Displays the help menu
void display_help_menu() {
    std::cout << "$SHOW.ALL.COMMANDS$" << std::endl;
    std::cout << "helpme          - Displays a list of all available commands." << std::endl;
    std::cout << "whoami          - Displays the current user context." << std::endl;
    std::cout << "os status       - Displays the current OS status." << std::endl;
    std::cout << "logview         - Shows the history of all actions recorded by the application." << std::endl;
    std::cout << "machineinfo     - Displays detailed OS and machine information." << std::endl;
    std::cout << "hardwareini     - Displays real hardware information." << std::endl;
    std::cout << "diagnose [path] - Scans a directory for large files." << std::endl;
    std::cout << "repair [path]   - Deletes large files found by diagnose." << std::endl;
    std::cout << "fallback win7   - Placeholder. This command is under construction." << std::endl;
    std::cout << "devinfo         - Shows developer information, including version and Discord." << std::endl;
    std::cout << "creditsto       - Displays copyright and credits." << std::endl;
    std::cout << "mode            - Shows the current application mode." << std::endl;
    std::cout << "random machinetips - Displays a random machine tip." << std::endl;
    std::cout << "exit            - Quits the application." << std::endl;
    std::cout << std::endl;
}

// Lists files in a directory that are larger than 10MB
std::vector<fs::path> diagnose_directory(const std::string& path_str) {
    fs::path target_path(path_str);
    std::vector<fs::path> large_files;

    if (!fs::exists(target_path) || !fs::is_directory(target_path)) {
        std::cerr << "Error: The specified path does not exist or is not a directory." << std::endl;
        return large_files;
    }

    std::cout << "Scanning '" << path_str << "' for large files (> 10MB)..." << std::endl;
    // We'll use a timer to make it feel more real
    std::time_t start_time = std::time(nullptr);
    while (std::time(nullptr) - start_time < 1) {
        // Wait for 1 second
    }

    try {
        for (const auto& entry : fs::recursive_directory_iterator(target_path)) {
            if (entry.is_regular_file() && fs::file_size(entry.path()) > 10 * 1024 * 1024) {
                large_files.push_back(entry.path());
                long long size_mb = fs::file_size(entry.path()) / (1024 * 1024);
                std::cout << "    - Found large file: " << entry.path().filename().string() << " (" << size_mb << " MB)" << std::endl;
            }
        }
    } catch (const fs::filesystem_error& ex) {
        std::cerr << "Filesystem Error: " << ex.what() << std::endl;
        log_action("DIAGNOSE", "Failed due to filesystem error.", path_str);
        return large_files;
    }

    if (large_files.empty()) {
        std::cout << "\nDiagnosis complete. No large files found." << std::endl;
        log_action("DIAGNOSE", "No large files found.", path_str);
    } else {
        std::cout << "\nDiagnosis complete. Found " << large_files.size() << " large files." << std::endl;
        log_action("DIAGNOSE", "Found " + std::to_string(large_files.size()) + " large files.", path_str);
    }
    
    std::cout << std::endl;
    return large_files;
}

// Deletes large files after user confirmation
void repair_directory(const std::string& path_str) {
    std::vector<fs::path> large_files = diagnose_directory(path_str);

    if (large_files.empty()) {
        return;
    }

    std::cout << "WARNING: You are about to permanently delete the files listed above. Continue? (Y/N)" << std::endl;
    std::string choice;
    std::cin >> choice;
    std::cin.ignore(); // Clear the newline from the input buffer

    if (choice == "y" || choice == "Y") {
        std::cout << "Starting repair process..." << std::endl;
        int deleted_count = 0;
        for (const auto& file_path : large_files) {
            try {
                fs::remove(file_path);
                std::cout << "    - Deleted file: " << file_path.filename().string() << std::endl;
                deleted_count++;
            } catch (const fs::filesystem_error& ex) {
                std::cerr << "Error deleting file " << file_path.filename().string() << ": " << ex.what() << std::endl;
            }
        }
        std::cout << "\nRepair complete. " << deleted_count << " files were successfully deleted." << std::endl;
        log_action("REPAIR", "Deleted " + std::to_string(deleted_count) + " files.", path_str);
    } else {
        std::cout << "Repair process cancelled." << std::endl;
        log_action("REPAIR", "Cancelled.", path_str);
    }
    std::cout << std::endl;
}

// Displays machine information
void display_machine_info() {
    std::cout << "Machine Information:" << std::endl;
    #ifdef _WIN32
        std::system("systeminfo | findstr /B /C:\"OS Name\" /C:\"OS Version\" /C:\"System Type\"");
        std::system("wmic cpu get name");
    #elif defined(__linux__)
        std::system("lsb_release -a");
        std::system("lscpu | grep 'Model name'");
    #elif defined(__APPLE__)
        std::system("sw_vers");
        std::system("sysctl -n machdep.cpu.brand_string");
    #else
        std::cout << "  Platform: Unknown" << std::endl;
    #endif
    std::cout << std::endl;
    log_action("MACHINEINFO", "Displayed real machine info.");
}

// Displays hardware information
void display_hardware_info() {
    std::cout << "Hardware Information:" << std::endl;
    #ifdef _WIN32
        std::system("wmic path win32_videocontroller get name");
        std::system("wmic cpu get name");
        std::system("wmic bios get smbiosbiosversion");
        std::system("wmic csproduct get vendor, name, version");
    #elif defined(__linux__)
        std::system("lspci | grep -i --color 'vga\\|display'");
        std::system("lscpu | grep 'Model name'");
        std::system("dmidecode -t bios | grep -i 'version\\|vendor'");
    #elif defined(__APPLE__)
        std::system("system_profiler SPDisplaysDataType");
        std::system("system_profiler SPHardwareDataType | grep 'Processor Name\\|BIOS Version'");
    #else
        std::cout << "  Hardware info not available for this platform." << std::endl;
    #endif
    std::cout << std::endl;
    log_action("HARDWAREINI", "Displayed real hardware info.");
}

// Displays a random machine tip
void display_random_tip() {
    std::vector<std::string> tips = {
        "Did you know: A solid-state drive (SSD) can drastically improve your computer's boot time and application speed.",
        "Regularly clean out your computer's fans to prevent overheating and prolong component life.",
        "Ensure your drivers are always up-to-date to prevent hardware compatibility issues.",
        "Using a surge protector can save your computer from damage during power outages or electrical surges."
    };
    std::cout << "(CLIENT-SERVICE): " << std::endl;
    std::cout << "Want a random machine tip? Sure!" << std::endl;
    std::cout << tips[std::rand() % tips.size()] << std::endl;
    std::cout << "(" << (std::rand() % 9999) + 10 << ")" << std::endl;
    std::cout << std::endl;
    log_action("RANDOM MACHINETIPS", "Displayed a random tip.");
}

int main() {
    AppState app_state;
    std::srand(std::time(nullptr)); // Seed the random number generator
    clear_screen();
    std::cout << "Welcome to DaBootHelper!" << std::endl;
    std::cout << "Type 'helpme' for all the commands" << std::endl;
    std::cout << std::endl;

    std::string user_input;
    std::string prompt = "X:\\DaBootHelper\\Users\\NT-RECOVERY: ";

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, user_input);

        // Convert input to lowercase for case-insensitive commands
        std::transform(user_input.begin(), user_input.end(), user_input.begin(),
                       [](unsigned char c){ return std::tolower(c); });
        
        std::stringstream ss(user_input);
        std::string command;
        ss >> command;
        std::string argument;
        ss >> argument;

        if (command == "helpme") {
            display_help_menu();
        } else if (command == "whoami") {
            std::cout << "NT-RECOVERY" << std::endl << std::endl;
        } else if (command == "os" && argument == "status") {
            std::cout << "OS status functionality is under construction." << std::endl << std::endl;
        } else if (command == "diagnose") {
            if (argument.empty()) {
                std::cout << "Error: Missing directory path. Example: diagnose C:\\Users\\DELL\\Downloads" << std::endl << std::endl;
            } else {
                diagnose_directory(argument);
            }
        } else if (command == "repair") {
            if (argument.empty()) {
                std::cout << "Error: Missing directory path. Example: repair C:\\Users\\DELL\\Downloads" << std::endl << std::endl;
            } else {
                repair_directory(argument);
            }
        } else if (command == "fallback" && argument == "win7") {
            std::cout << "This command is under construction, sorry!" << std::endl << std::endl;
        } else if (command == "logview") {
            std::cout << "--------------------------" << std::endl;
            std::cout << "  DaBootHelper Action Log " << std::endl;
            std::cout << "--------------------------" << std::endl;
            std::ifstream log_file("daboothelper.log");
            if (log_file.is_open()) {
                std::string line;
                while (std::getline(log_file, line)) {
                    std::cout << line << std::endl;
                }
            } else {
                std::cout << "Log file not found. Run some commands to create it." << std::endl;
            }
            std::cout << "--------------------------" << std::endl << std::endl;
        } else if (command == "machineinfo") {
            display_machine_info();
        } else if (command == "hardwareini") {
            display_hardware_info();
        } else if (command == "devinfo") {
            std::cout << "Version - XXXA-0001 Beta test" << std::endl;
            std::cout << "OS - Windows 7-10, All Editions Supported" << std::endl;
            std::cout << "Discord - https://discord.gg/HJtzAKWQz5" << std::endl;
            std::cout << "Developers - Open Source Project" << std::endl << std::endl;
        } else if (command == "creditsto") {
            std::cout << "DaBootHelper Corporation." << std::endl;
            std::cout << "All rights reserved." << std::endl;
            std::cout << "Open source project." << std::endl << std::endl;
        } else if (command == "mode") {
            std::cout << "Beta Test, Ink" << std::endl << std::endl;
        } else if (user_input == "random machinetips") {
            display_random_tip();
        } else if (command == "exit") {
            std::cout << "Exiting DaBootHelper." << std::endl;
            break;
        } else {
            std::cout << "'" << user_input << "' is not recognized as a command." << std::endl << std::endl;
        }
    }
    return 0;
}