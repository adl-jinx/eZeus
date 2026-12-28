#pragma once

#include <vector>

enum class eResourceType;
class eReadStream;
class eWriteStream;

// Physical inventory stays with the owner. Lots retain the original commodity
// even when a vendor cart displays a single combined "food" count.
struct eFoodLot {
    eResourceType type;
    int amount;
    int days;
};

struct eFoodFreshness {
    int amount = 0;
    int percent = 100;
    int daysLeft = -1; // Unlimited, or no stock.
    int expiring = 0; // Current stock expiring within the next 30 days.
    bool paused = false;
};

class eFoodStock {
public:
    static bool tracks(eResourceType type);
    static int lifetime(eResourceType type);
    void add(eResourceType type, int amount, int days = 0);
    int count(eResourceType mask) const;
    eFoodFreshness freshness(eResourceType type) const;
    eResourceType oldest(eResourceType mask) const;
    void remove(eResourceType mask, int amount, eFoodStock* dest = nullptr, int scale = 1);
    void replaceDelivery(eResourceType type, int amount, eFoodStock& cargo, int scale);
    std::vector<eFoodLot> advance(int days);
    void read(eReadStream& src);
    void write(eWriteStream& dst) const;
private:
    std::vector<eFoodLot> lots;
};
