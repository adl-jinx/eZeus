#include "esaltworks.h"
#include "enumbers.h"
#include "textures/egametextures.h"
#include "fileIO/estreams.h"
#include <algorithm>
#include <cmath>
#include <initializer_list>

namespace {
// Original isometric art rasterised at each zoom level, independent of packs.
struct Canvas {
    SDL_Surface* surface;
    double scale;
    Canvas(int w, int h, double s) : scale(s) {
        surface = SDL_CreateRGBSurfaceWithFormat(0, int(w*s), int(h*s), 32, SDL_PIXELFORMAT_RGBA32);
        SDL_FillRect(surface, nullptr, 0);
    }
    void polygon(std::initializer_list<SDL_Point> points, SDL_Color color) {
        const std::vector<SDL_Point> p(points);
        const Uint32 pixel = SDL_MapRGBA(surface->format, color.r, color.g, color.b, color.a);
        for(int y = 0; y < surface->h; ++y) {
            std::vector<double> xs;
            const double scan = (y+0.5)/scale;
            for(size_t i=0, j=p.size()-1; i<p.size(); j=i++) {
                if((p[i].y > scan) == (p[j].y > scan)) continue;
                xs.push_back(p[i].x+(scan-p[i].y)*(p[j].x-p[i].x)/(p[j].y-p[i].y));
            }
            std::sort(xs.begin(), xs.end());
            for(size_t i=1;i<xs.size();i+=2) {
                SDL_Rect line{int(std::ceil(xs[i-1]*scale)), y, int((xs[i]-xs[i-1])*scale), 1};
                SDL_FillRect(surface, &line, pixel);
            }
        }
    }
};
}

eSaltWorks::eSaltWorks(eGameBoard& board, eCityId city) :
    eResourceBuildingBase(board, eBuildingType::saltWorks, 2, 2,
                         eNumbers::sSaltWorksWorkers, eResourceType::salt, city) {}

void eSaltWorks::timeChanged(int by) {
    if(enabled() && eNumbers::sSaltWorksEnabled && spaceLeft(eResourceType::salt)>0) {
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

std::shared_ptr<eTexture> eSaltWorks::getTexture(eTileSize size) const {
    const int id = int(size);
    if(mTextures[id]) return mTextures[id];
    const auto& graphics = eGameTextures::buildings()[id];
    Canvas c(120,100, graphics.fTileH/30.0);
    c.polygon({{60,39},{120,69},{60,100},{0,69}}, {128,103,67,255});
    c.polygon({{60,42},{115,69},{60,96},{5,69}}, {205,184,139,255});
    c.polygon({{59,47},{82,58},{61,69},{38,58}}, {42,135,150,255});
    c.polygon({{87,61},{109,71},{88,82},{65,71}}, {216,235,222,255});
    c.polygon({{60,74},{82,85},{60,95},{38,84}}, {249,248,225,255});
    c.polygon({{33,61},{55,72},{34,82},{11,71}}, {244,245,219,255});
    c.polygon({{36,45},{58,56},{58,32},{36,21}}, {231,220,174,255});
    c.polygon({{58,56},{75,47},{75,23},{58,32}}, {162,146,103,255});
    c.polygon({{32,22},{52,11},{79,24},{58,36}}, {168,77,43,255});
    c.polygon({{32,22},{50,10},{52,11},{36,23}}, {224,135,72,255});
    c.polygon({{45,49},{51,52},{51,37},{45,34}}, {80,69,46,255});
    c.polygon({{16,73},{23,62},{30,72},{24,76}}, {255,255,242,255});
    c.polygon({{86,76},{93,66},{101,75},{94,80}}, {250,252,239,255});
    c.polygon({{53,87},{60,76},{69,87},{61,92}}, {255,255,246,255});
    c.polygon({{73,48},{78,50},{78,56},{73,54}}, {111,75,42,255});
    c.polygon({{78,50},{83,47},{83,53},{78,56}}, {157,108,58,255});
    auto texture = std::make_shared<eTexture>();
    texture->load(graphics.fRenderer,c.surface);
    mTextures[id]=texture;
    return texture;
}

std::shared_ptr<eTexture> eSaltWorks::resourceIcon(eUIScale scale) {
    const int id=int(scale);
    static std::array<std::shared_ptr<eTexture>,4> icons;
    if(icons[id]) return icons[id];
    Canvas c(26,24,(id+1)/2.0);
    c.polygon({{3,22},{4,7},{10,3},{20,5},{23,21}}, {142,103,66,255});
    c.polygon({{5,21},{6,8},{11,6},{19,7},{21,20}}, {224,209,171,255});
    c.polygon({{3,9},{9,2},{13,5},{17,1},{23,10},{17,13},{8,12}}, {250,252,241,255});
    c.polygon({{9,9},{13,5},{17,10},{14,12}}, {195,222,225,255});
    auto texture=std::make_shared<eTexture>();
    texture->load(eGameTextures::buildings()[id].fRenderer,c.surface);
    icons[id]=texture;
    return texture;
}

void eSaltWorks::read(eReadStream& src) {
    eResourceBuildingBase::read(src);
    src >> mProgress;
}
void eSaltWorks::write(eWriteStream& dst) const {
    eResourceBuildingBase::write(dst);
    dst << mProgress;
}
