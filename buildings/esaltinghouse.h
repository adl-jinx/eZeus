#pragma once
#include "eemployingbuilding.h"
#include <map>

class eSaltingHouse : public eEmployingBuilding {
public:
    eSaltingHouse(eGameBoard& board, eCityId city);
    ~eSaltingHouse();
    void timeChanged(int by) override;
    int add(eResourceType type, int amount) override;
    int take(eResourceType type, int amount) override;
    int count(eResourceType type) const override;
    eFoodStock exportStock() const override;
    int spaceLeft(eResourceType type) const override;
    std::vector<eCartTask> cartTasks() const override;
    std::shared_ptr<eTexture> getTexture(eTileSize size) const override;
    std::vector<eOverlay> getOverlays(eTileSize size) const override;
    bool working() const;
    void read(eReadStream& src) override;
    void write(eWriteStream& dst) const override;
private:
    eResourceType processingResource() const;
    std::map<eResourceType,int> mStock;
    stdptr<eCartTransporter> mSupply, mDelivery;
    double mProcess = 0;
    bool mPreferMeat = false;
};
