#pragma once
#include <vector>
#include <string>
#include "User.h"
#include "Shipment.h"

class Dashboard {
private:
    std::vector<User> users;
    std::vector<Shipment> shipments;
    User currentUser;
    std::string dataFilePath;
    int nextIdCounter;

    void LoadUsers();
    void LoadShipments();
    void SaveShipments() const;
    std::string GenerateTrackingId();
    void PrintTableHeader() const;

    void ViewAllShipments() const;
    void FilterByStatus() const;
    void SearchByTrackingId() const;
    void CreateShipment();
    void UpdateShipmentStatus();

public:
    Dashboard(const std::string& filePath = "shipments.txt");
    void Run();
};
