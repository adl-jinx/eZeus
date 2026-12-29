#pragma once
#include "eresourcebuildingbase.h"
#include <array>

class eSaltWorks : public eResourceBuildingBase {
public:
    eSaltWorks(eGameBoard& board, eCityId city);
    void timeChanged(int by) override;
    std::shared_ptr<eTexture> getTexture(eTileSize size) const override;
    static std::shared_ptr<eTexture> resourceIcon(eUIScale scale);
    void read(eReadStream& src) override;
    void write(eWriteStream& dst) const override;
    double progress() const { return mProgress; }
private:
    double mProgress = 0;
    mutable std::array<std::shared_ptr<eTexture>, 4> mTextures;
};
