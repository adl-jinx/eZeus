#pragma once
#include "eresourcebuildingbase.h"

class eSaltWorks : public eResourceBuildingBase {
public:
    eSaltWorks(eGameBoard& board, eCityId city);
    void timeChanged(int by) override;
    std::shared_ptr<eTexture> getTexture(eTileSize size) const override;
    std::vector<eOverlay> getOverlays(eTileSize size) const override;
    bool working() const;
    static std::shared_ptr<eTexture> resourceIcon(eUIScale scale);
    void read(eReadStream& src) override;
    void write(eWriteStream& dst) const override;
    double progress() const { return mProgress; }
private:
    double mProgress = 0;
};
