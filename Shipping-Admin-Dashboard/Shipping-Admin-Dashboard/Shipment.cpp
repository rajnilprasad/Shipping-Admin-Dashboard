#include "Shipment.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Shipment::Shipment()
    : trackingId(""), sender(""), recipient(""), destination(""),
    weightLbs(0.0), status(DeliveryStatus::Pending) {
}

Shipment::Shipment(const std::string& id, const std::string& snd, const std::string& rcp,
    const std::string& dest, double weight, DeliveryStatus st)
    : trackingId(id), sender(snd), recipient(rcp), destination(dest),
    weightLbs(weight), status(st) {
}

std::string Shipment::GetTrackingId() const { return trackingId; }
std::string Shipment::GetSender() const { return sender; }
std::string Shipment::GetRecipient() const { return recipient; }
std::string Shipment::GetDestination() const { return destination; }
double Shipment::GetWeight() const { return weightLbs; }
DeliveryStatus Shipment::GetStatus() const { return status; }

std::string Shipment::GetStatusString() const {
    switch (status) {
    case DeliveryStatus::Pending:   return "Pending";
    case DeliveryStatus::InTransit: return "In Transit";
    case DeliveryStatus::Delivered: return "Delivered";
    case DeliveryStatus::Delayed:   return "Delayed";
    default:                        return "Unknown";
    }
}

void Shipment::SetStatus(DeliveryStatus newStatus) {
    status = newStatus;
}

void Shipment::PrintRow() const {
    std::cout << std::left
        << std::setw(12) << trackingId
        << std::setw(16) << sender
        << std::setw(16) << recipient
        << std::setw(18) << destination
        << std::setw(10) << std::fixed << std::setprecision(1) << weightLbs
        << std::setw(14) << GetStatusString() << '\n';
}

std::string Shipment::Serialize() const {
    std::ostringstream oss;
    oss << trackingId << '|' << sender << '|' << recipient << '|'
        << destination << '|' << weightLbs << '|' << static_cast<int>(status);
    return oss.str();
}

Shipment Shipment::Deserialize(const std::string& line) {
    std::stringstream ss(line);
    std::string id, snd, rcp, dest, weightStr, statusStr;

    std::getline(ss, id, '|');
    std::getline(ss, snd, '|');
    std::getline(ss, rcp, '|');
    std::getline(ss, dest, '|');
    std::getline(ss, weightStr, '|');
    std::getline(ss, statusStr, '|');

    double weight = std::stod(weightStr);
    int statusCode = std::stoi(statusStr);

    return Shipment(id, snd, rcp, dest, weight, static_cast<DeliveryStatus>(statusCode));
}
