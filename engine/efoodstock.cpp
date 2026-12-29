#include "efoodstock.h"

#include "eresourcetype.h"
#include "enumbers.h"
#include "fileIO/ereadstream.h"
#include "fileIO/ewritestream.h"

#include <algorithm>
#include <cmath>

namespace {
int months(eResourceType type) {
    switch(type) {
    case eResourceType::fish: return eNumbers::sShelfLifeFish;
    case eResourceType::urchin: return eNumbers::sShelfLifeUrchin;
    case eResourceType::meat: return eNumbers::sShelfLifeMeat;
    case eResourceType::grapes: return eNumbers::sShelfLifeGrapes;
    case eResourceType::oranges: return eNumbers::sShelfLifeOranges;
    case eResourceType::carrots: return eNumbers::sShelfLifeCarrots;
    case eResourceType::cheese: return eNumbers::sShelfLifeCheese;
    case eResourceType::olives: return eNumbers::sShelfLifeOlives;
    case eResourceType::onions: return eNumbers::sShelfLifeOnions;
    case eResourceType::wheat: return eNumbers::sShelfLifeWheat;
    case eResourceType::wine: return eNumbers::sShelfLifeWine;
    case eResourceType::oliveOil: return eNumbers::sShelfLifeOliveOil;
    // Old saves only record a combined food count on vendor carts and stalls.
    case eResourceType::saltedFish:
    case eResourceType::saltedMeat:
    case eResourceType::food: return 0;
    default: return -1;
    }
}

bool matches(eResourceType type, eResourceType mask) {
    return type == mask || (type != eResourceType::food && bool(type & mask));
}
}

bool eFoodStock::tracks(eResourceType type) {
    return months(type) >= 0;
}

int eFoodStock::lifetime(eResourceType type) {
    return 30 * std::max(0, months(type));
}

void eFoodStock::add(eResourceType type, int amount, int days) {
    if(amount <= 0 || !tracks(type)) return;
    // Older deliveries may arrive after newer ones. Coalesce same-day lots.
    auto it = lots.begin();
    for(; it != lots.end() && it->days >= days; ++it) {
        if(it->days == days && it->type == type) {
            it->amount += amount;
            return;
        }
    }
    lots.insert(it, {type, amount, days});
}

int eFoodStock::count(eResourceType mask) const {
    int total = 0;
    for(const auto& lot : lots)
        if(matches(lot.type, mask)) total += lot.amount;
    return total;
}

eFoodFreshness eFoodStock::freshness(eResourceType type) const {
    eFoodFreshness result;
    result.paused = !eNumbers::sFoodSpoilageEnabled;
    double remaining = 0;
    for(const auto& lot : lots) {
        if(!matches(lot.type, type)) continue;
        result.amount += lot.amount;
        const int life = lifetime(lot.type);
        if(!life) {
            remaining += 100.0 * lot.amount;
            continue;
        }
        const int days = std::max(0, life - lot.days);
        remaining += 100.0 * lot.amount * days / life;
        if(result.daysLeft < 0 || days < result.daysLeft) result.daysLeft = days;
        if(!result.paused && days <= 30) result.expiring += lot.amount;
    }
    if(result.amount) result.percent = int(std::lround(remaining / result.amount));
    return result;
}

eResourceType eFoodStock::oldest(eResourceType mask) const {
    for(const auto& lot : lots)
        if(matches(lot.type, mask)) return lot.type;
    return eResourceType::none;
}

void eFoodStock::remove(eResourceType mask, int amount, eFoodStock* dest, int scale) {
    for(auto it = lots.begin(); it != lots.end() && amount > 0;) {
        if(!matches(it->type, mask)) { ++it; continue; }
        const int n = std::min(amount, it->amount);
        if(dest) dest->add(it->type, n * scale, it->days);
        amount -= n;
        it->amount -= n;
        if(!it->amount) it = lots.erase(it);
        else ++it;
    }
}

void eFoodStock::replaceDelivery(eResourceType type, int amount, eFoodStock& cargo, int scale) {
    if(!tracks(type) || amount <= 0) return;
    // add()/stash() recorded fresh stock. Substitute the actual cargo, without
    // removing older lots already at the destination.
    for(auto it = lots.begin(); it != lots.end(); ++it) {
        if(it->type != type || it->days != 0) continue;
        it->amount -= amount * scale;
        if(!it->amount) lots.erase(it);
        cargo.remove(type, amount, this, scale);
        return;
    }
}

std::vector<eFoodLot> eFoodStock::advance(int days) {
    std::vector<eFoodLot> expired;
    if(!eNumbers::sFoodSpoilageEnabled || days <= 0) return expired;
    for(auto& lot : lots) {
        const int limit = lifetime(lot.type);
        if(!limit) continue;
        lot.days += days;
        if(lot.days >= limit) expired.push_back(lot);
    }
    // A lifetime can be switched to unlimited mid-game. That pauses its
    // clock while other lots continue aging. Keep FIFO order in that case.
    const auto older = [](const auto& a, const auto& b) { return a.days > b.days; };
    if(!std::is_sorted(lots.begin(), lots.end(), older))
        std::stable_sort(lots.begin(), lots.end(), older);
    // Callers withdraw the expired quantities through their normal stock APIs.
    return expired;
}

void eFoodStock::write(eWriteStream& dst) const {
    dst << int(lots.size());
    for(const auto& lot : lots) dst << lot.type << lot.amount << lot.days;
}

void eFoodStock::read(eReadStream& src) {
    lots.clear();
    if(src.formatVersion() < eFileFormat::foodStock) return;
    int size;
    src >> size;
    for(int i = 0; i < size; ++i) {
        eFoodLot lot;
        src >> lot.type >> lot.amount >> lot.days;
        if(static_cast<int>(lot.type) == 255) lot.type = eResourceType::food;
        add(lot.type, lot.amount, lot.days);
    }
}
