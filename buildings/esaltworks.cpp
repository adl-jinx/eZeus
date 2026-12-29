#include "esaltworks.h"
#include "enumbers.h"
#include "textures/egametextures.h"
#include "fileIO/estreams.h"
#include <algorithm>
#include "textures/esalttextures.h"

eSaltWorks::eSaltWorks(eGameBoard& board, eCityId city) :
    eResourceBuildingBase(board, eBuildingType::saltWorks, 2, 2,
                         eNumbers::sSaltWorksWorkers, eResourceType::salt, city) {
    setOverlayEnabledFunc([]() { return true; });
}

void eSaltWorks::timeChanged(int by) {
    if(working()) {
        const double month = 30.0*std::max(1, eNumbers::sDayLength);
        mProgress += by*effectiveness()*eNumbers::sSaltWorksUnitsPerMonth/month;
        while(mProgress >= 1 && spaceLeft(eResourceType::salt)>0) {
            addProduced(eResourceType::salt, 1);
            mProgress -= 1;
        }
        if(spaceLeft(eResourceType::salt)==0) mProgress=0;
    }
    eResourceBuildingBase::timeChanged(by);
}

bool eSaltWorks::working() const {
    return enabled() && eNumbers::sSaltWorksEnabled && effectiveness()>0 &&
           spaceLeft(eResourceType::salt)>0;
}

std::shared_ptr<eTexture> eSaltWorks::getTexture(eTileSize size) const {
    return eSaltTextures::get(size).works;
}

std::vector<eOverlay> eSaltWorks::getOverlays(eTileSize size) const {
    auto& art = eSaltTextures::get(size);
    std::vector<eOverlay> overlays;
    const int amount = count(eResourceType::salt);
    if(working()) overlays.push_back({0,0,art.worker(true,(textureTime()/6)%4),true});
    if(amount>0) overlays.push_back({0,0,art.worksStock(amount),true});
    return overlays;
}

std::shared_ptr<eTexture> eSaltWorks::resourceIcon(eUIScale scale) {
    return eSaltTextures::get(eTileSize(int(scale))).icon;
}

void eSaltWorks::read(eReadStream& src) {
    eResourceBuildingBase::read(src);
    src >> mProgress;
}
void eSaltWorks::write(eWriteStream& dst) const {
    eResourceBuildingBase::write(dst);
    dst << mProgress;
}
