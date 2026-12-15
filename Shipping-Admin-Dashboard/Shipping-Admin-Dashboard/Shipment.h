#pragma once
#include <string>

enum class DeliveryStatus {
    Pending = 1,
    InTransit = 2,
    Delivered = 3,
    Delayed = 4
};

class Shipment {
private:
    std::string trackingId;
    std::string sender;
    std::string recipient;
    std::string destination;
    double weightLbs;
    DeliveryStatus status;

public:
    Shipment();
    Shipment(const std::string& id, const std::string& snd, const std::string& rcp,
        const std::string& dest, double weight, DeliveryStatus st);

    std::string GetTrackingId() const;
    std::string GetSender() const;
    std::string GetRecipient() const;
    std::string GetDestination() const;
    double GetWeight() const;
    DeliveryStatus GetStatus() const;
    std::string GetStatusString() const;

    void SetStatus(DeliveryStatus newStatus);
    void PrintRow() const;

    std::string Serialize() const;
    static Shipment Deserialize(const std::string& line);
};
