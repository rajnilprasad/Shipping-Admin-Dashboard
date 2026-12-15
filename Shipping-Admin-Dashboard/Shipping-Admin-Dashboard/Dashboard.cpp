#include "Dashboard.h"
#include "Helper.h"
#include <iostream>
#include <iomanip>
#include <fstream>

Dashboard::Dashboard(const std::string& filePath)
    : dataFilePath(filePath), nextIdCounter(1001) {
    LoadUsers();
    LoadShipments();
}

void Dashboard::LoadUsers() {
    users.emplace_back("admin", "admin123", UserRole::Admin);
    users.emplace_back("staff", "staff123", UserRole::Standard);
}

void Dashboard::LoadShipments() {
    std::ifstream inFile(dataFilePath);
    if (!inFile.is_open()) {
        return; // First run: file will be created when data is saved
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        try {
            Shipment s = Shipment::Deserialize(line);
            shipments.push_back(s);
            nextIdCounter++;
        }
        catch (const std::exception&) {
            // Skip malformed lines safely
        }
    }
}

void Dashboard::SaveShipments() const {
    std::ofstream outFile(dataFilePath);
    if (!outFile.is_open()) {
        std::cout << "Warning: Could not open " << dataFilePath << " for saving.\n";
        return;
    }
    for (const auto& s : shipments) {
        outFile << s.Serialize() << '\n';
    }
}

std::string Dashboard::GenerateTrackingId() {
    return "SHP-" + std::to_string(nextIdCounter++);
}

void Dashboard::PrintTableHeader() const {
    std::cout << "\n" << std::left
        << std::setw(12) << "Tracking ID"
        << std::setw(16) << "Sender"
        << std::setw(16) << "Recipient"
        << std::setw(18) << "Destination"
        << std::setw(10) << "Weight"
        << std::setw(14) << "Status" << '\n';
    std::cout << std::string(86, '-') << '\n';
}

void Dashboard::ViewAllShipments() const {
    if (shipments.empty()) {
        std::cout << "\nNo shipments found.\n";
        return;
    }
    PrintTableHeader();
    for (const auto& s : shipments) {
        s.PrintRow();
    }
}

void Dashboard::FilterByStatus() const {
    std::cout << "\nFilter by Status:\n"
        << "1. Pending\n2. In Transit\n3. Delivered\n4. Delayed\n";
    int choice = Helper::GetValidatedInt("Select status (1-4): ", 1, 4);
    DeliveryStatus target = static_cast<DeliveryStatus>(choice);

    bool found = false;
    for (const auto& s : shipments) {
        if (s.GetStatus() == target) {
            if (!found) PrintTableHeader();
            s.PrintRow();
            found = true;
        }
    }
    if (!found) {
        std::cout << "\nNo shipments match that status.\n";
    }
}

void Dashboard::SearchByTrackingId() const {
    std::string id = Helper::GetNonEmptyString("\nEnter Tracking ID (e.g., SHP-1001): ");
    for (const auto& s : shipments) {
        if (s.GetTrackingId() == id) {
            PrintTableHeader();
            s.PrintRow();
            return;
        }
    }
    std::cout << "No shipment found with ID: " << id << '\n';
}

void Dashboard::CreateShipment() {
    std::cout << "\n--- Create New Shipment ---\n";
    std::string sender = Helper::GetNonEmptyString("Sender Name: ");
    std::string recipient = Helper::GetNonEmptyString("Recipient Name: ");
    std::string destination = Helper::GetNonEmptyString("Destination City: ");
    double weight = Helper::GetValidatedDouble("Package Weight (lbs, 0.1 - 5000): ", 0.1, 5000.0);

    std::string id = GenerateTrackingId();
    shipments.emplace_back(id, sender, recipient, destination, weight, DeliveryStatus::Pending);
    SaveShipments();

    std::cout << "Shipment created successfully! Tracking ID: " << id << '\n';
}

void Dashboard::UpdateShipmentStatus() {
    std::string id = Helper::GetNonEmptyString("\nEnter Tracking ID to update: ");
    for (auto& s : shipments) {
        if (s.GetTrackingId() == id) {
            std::cout << "Current Status: " << s.GetStatusString() << '\n'
                << "1. Pending\n2. In Transit\n3. Delivered\n4. Delayed\n";
            int choice = Helper::GetValidatedInt("New Status (1-4): ", 1, 4);
            s.SetStatus(static_cast<DeliveryStatus>(choice));
            SaveShipments();
            std::cout << "Status updated to " << s.GetStatusString() << ".\n";
            return;
        }
    }
    std::cout << "No shipment found with ID: " << id << '\n';
}

void Dashboard::Run() {
    while (true) {
        std::cout << "\n=== SHIPPING ADMIN DASHBOARD LOGIN ===\n"
            << "1. Login\n"
            << "2. Exit\n";
        int startChoice = Helper::GetValidatedInt("Choose option (1-2): ", 1, 2);
        if (startChoice == 2) {
            std::cout << "Exiting program. Goodbye!\n";
            return;
        }

        std::string username = Helper::GetNonEmptyString("Username: ");
        std::string password = Helper::GetNonEmptyString("Password: ");

        bool authenticated = false;
        for (const auto& u : users) {
            if (u.GetUsername() == username && u.VerifyPassword(password)) {
                currentUser = u;
                authenticated = true;
                break;
            }
        }

        if (!authenticated) {
            std::cout << "Invalid username or password.\n";
            continue;
        }

        bool loggedIn = true;
        while (loggedIn) {
            std::cout << "\n=== DASHBOARD [" << currentUser.GetUsername()
                << " | " << currentUser.GetRoleString() << "] ===\n"
                << "1. View All Shipments\n"
                << "2. Filter Shipments by Status\n"
                << "3. Search by Tracking ID\n";

            if (currentUser.IsAdmin()) {
                std::cout << "4. Create New Shipment\n"
                    << "5. Update Shipment Status\n"
                    << "6. Logout\n";
                int choice = Helper::GetValidatedInt("Choose option (1-6): ", 1, 6);
                switch (choice) {
                case 1: ViewAllShipments(); break;
                case 2: FilterByStatus(); break;
                case 3: SearchByTrackingId(); break;
                case 4: CreateShipment(); break;
                case 5: UpdateShipmentStatus(); break;
                case 6: loggedIn = false; break;
                }
            }
            else {
                std::cout << "4. Logout\n";
                int choice = Helper::GetValidatedInt("Choose option (1-4): ", 1, 4);
                switch (choice) {
                case 1: ViewAllShipments(); break;
                case 2: FilterByStatus(); break;
                case 3: SearchByTrackingId(); break;
                case 4: loggedIn = false; break;
                }
            }
        }
    }
}
