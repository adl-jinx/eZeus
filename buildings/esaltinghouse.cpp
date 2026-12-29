#include "esaltinghouse.h"
#include "enumbers.h"
#include "textures/egametextures.h"
#include "textures/esalttextures.h"
#include "fileIO/estreams.h"
#include <algorithm>

namespace {
using R = eResourceType;
constexpr R goods[] = {R::salt, R::fish, R::meat, R::saltedFish, R::saltedMeat};
bool input(R type) { return type == R::salt || type == R::fish || type == R::meat; }
bool output(R type) { return type == R::saltedFish || type == R::saltedMeat; }
}

eSaltingHouse::eSaltingHouse(eGameBoard& board, eCityId city) :
    eEmployingBuilding(board, eBuildingType::saltingHouse, 2, 2, eNumbers::sSaltingHouseWorkers, city) {
    eGameTextures::loadSaltingHouse();
    setOverlayEnabledFunc([]() { return true; });
}
eSaltingHouse::~eSaltingHouse() {
    if(mSupply) mSupply->kill();
    if(mDelivery) mDelivery->kill();
}
int eSaltingHouse::count(R type) const {
    int n = 0;
    for(auto& stock : mStock) if(bool(stock.first & type) && (type != R::food || output(stock.first))) n += stock.second;
    return n;
}
int eSaltingHouse::spaceLeft(R type) const {
    if(input(type)) return std::max(0,4-count(type));
    if(output(type)) return std::max(0,8-count(R::saltedFish)-count(R::saltedMeat));
    return 0;
}
int eSaltingHouse::add(R type,int amount) {
    if(!input(type) && !output(type)) return 0;
    const int n = std::clamp(amount,0,spaceLeft(type));
    mStock[type] += n;
    mFood.add(type,n);
    return n;
}
int eSaltingHouse::take(R type,int amount) {
    const int n = std::clamp(amount,0,count(type));
    int left = n;
    // Requests use single ingredients or single preserved outputs.
    for(auto& stock : mStock) if(bool(stock.first & type) && (type != R::food || output(stock.first))) {
        const int use = std::min(stock.second,left);
        stock.second -= use;left -= use;
        mFood.remove(stock.first,use);
    }
    return n;
}
eFoodStock eSaltingHouse::exportStock() const {
    auto ready = mFood;
    ready.remove(R::fish,count(R::fish));
    ready.remove(R::meat,count(R::meat));
    return ready;
}
std::vector<eCartTask> eSaltingHouse::cartTasks() const {
    std::vector<eCartTask> tasks;
    for(auto type : goods) {
        if(input(type) && !eNumbers::sSaltingHouseEnabled) continue;
        const int n = input(type) ? spaceLeft(type) : count(type);
        if(n > 0) tasks.push_back({input(type) ? eCartActionType::take : eCartActionType::give,type,n});
    }
    return tasks;
}
void eSaltingHouse::timeChanged(int by) {
    if(enabled()) {
        if(eNumbers::sSaltingHouseEnabled && !mSupply) mSupply = spawnCart(eCartActionTypeSupport::take);
        if(!mDelivery) mDelivery = spawnCart(eCartActionTypeSupport::give);
    }
    if(working()) {
        const R raw = processingResource();
        const R preserved = raw == R::fish ? R::saltedFish : R::saltedMeat;
        if(count(R::salt)>=1 && count(raw)>=4 && spaceLeft(preserved)>=4) {
            mProcess += by*effectiveness()/std::max(1.0, double(eNumbers::sDayLength)*eNumbers::sSaltingHouseDays);
            if(mProcess>=1) {
                take(raw,4);take(R::salt,1);addProduced(preserved,4);
                mProcess-=1;
                mPreferMeat = raw == R::fish;
            }
        }
    }
    eEmployingBuilding::timeChanged(by);
}
std::shared_ptr<eTexture> eSaltingHouse::getTexture(eTileSize size) const {
    return eGameTextures::buildings()[int(size)].fSaltingHouse;
}
eResourceType eSaltingHouse::processingResource() const {
    const R preferred = mPreferMeat ? R::meat : R::fish;
    return count(preferred)>=4 ? preferred : (mPreferMeat ? R::fish : R::meat);
}
bool eSaltingHouse::working() const {
    const R raw = processingResource();
    const R product = raw==R::fish ? R::saltedFish : R::saltedMeat;
    return enabled() && eNumbers::sSaltingHouseEnabled && effectiveness()>0 &&
           count(R::salt)>=1 && count(raw)>=4 && spaceLeft(product)>=4;
}
std::vector<eOverlay> eSaltingHouse::getOverlays(eTileSize size) const {
    auto& art = eSaltTextures::get(size);
    std::vector<eOverlay> overlays;
    for(auto type : goods) {
        if(type==R::salt) continue;
        const int amount = count(type);
        if(amount>0) overlays.push_back({0,0,art.houseStock(type,amount),true});
    }
    if(working()) overlays.push_back({0,0,art.worker(false,(textureTime()/6)%4),true});
    if(count(R::salt)>0) overlays.push_back({0,0,art.houseStock(R::salt,count(R::salt)),true});
    return overlays;
}
void eSaltingHouse::read(eReadStream& src) {
    eEmployingBuilding::read(src);
    for(auto type : goods) src >> mStock[type];
    src >> mProcess >> mPreferMeat;
    src.readCharacter(&getBoard(),[this](eCharacter* c){mSupply=static_cast<eCartTransporter*>(c);});
    src.readCharacter(&getBoard(),[this](eCharacter* c){mDelivery=static_cast<eCartTransporter*>(c);});
}
void eSaltingHouse::write(eWriteStream& dst) const {
    eEmployingBuilding::write(dst);
    for(auto type : goods) dst << count(type);
    dst << mProcess << mPreferMeat;
    dst.writeCharacter(mSupply);dst.writeCharacter(mDelivery);
}
