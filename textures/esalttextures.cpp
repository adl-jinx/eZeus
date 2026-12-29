#include "esalttextures.h"

#include "egametextures.h"
#include "ebinaryimageloader.h"
#include "engine/etile.h"
#include "spriteData/saltImages.h"
#include <algorithm>
#include <cmath>

namespace {
// Positions follow the front paving's 2:1 isometric edge. Quantities remain
// centred instead of growing outwards from a corner of the building.
constexpr SDL_Point foregroundStock[4][4] = {
    {{38,59}},
    {{30,56},{43,63}},
    {{26,54},{38,60},{50,66}},
    {{22,52},{33,58},{44,64},{55,70}}
};
}

std::shared_ptr<eTexture> eSaltTextures::loadImage(const unsigned char* data, int length) {
    auto rw = SDL_RWFromConstMem(data, length);
    if(!rw) return nullptr;
    auto surface = IMG_Load_RW(rw, 1);
    if(!surface) return nullptr;
    auto pixels = Surface(SDL_ConvertSurfaceFormat(surface,SDL_PIXELFORMAT_RGBA32,0),SDL_FreeSurface);
    SDL_FreeSurface(surface);
    if(!pixels) return nullptr;
    auto copy = SDL_DuplicateSurface(pixels.get());
    if(!copy) return nullptr;
    auto texture = std::make_shared<eTexture>();
    if(!texture->load(mRenderer,copy)) return nullptr;
    mSurfaces.emplace(texture.get(),pixels);
    return texture;
}

eSaltTextures::eSaltTextures(SDL_Renderer* renderer, int zoom) :
    mRenderer(renderer), mZoom(zoom) {
    const int id = zoom-1;
    const auto image = [this](eSaltImages::Image png) { return loadImage(png.data,png.size); };
    works = image(eSaltImages::works[id]);
    sack = image(eSaltImages::sack[id]);
    buildingSack = image(eSaltImages::buildingSack[id]);
    icon = image(eSaltImages::icon[id]);
    mWorkers = {image(eSaltImages::worker0[id]),image(eSaltImages::worker1[id]),
                image(eSaltImages::worker2[id]),image(eSaltImages::worker3[id])};
}

eSaltTextures& eSaltTextures::get(eTileSize size) {
    const auto& graphics = eGameTextures::buildings()[int(size)];
    if(!graphics.fSaltAssets)
        graphics.fSaltAssets = std::make_shared<eSaltTextures>(graphics.fRenderer, int(size)+1);
    return *graphics.fSaltAssets;
}

eSaltTextures::Surface eSaltTextures::atlasRegion(const std::shared_ptr<eTexture>& texture,
                                                 const std::string& path, bool mirrored) {
    if(!texture || texture->isNull()) return {};
    auto existing = mSurfaces.find(texture.get());
    if(existing!=mSurfaces.end()) return existing->second;
    auto& atlas = mAtlases[path];
    if(!atlas) atlas = Surface(eBinaryImageLoader::loadSurface(path),SDL_FreeSurface);
    if(!atlas) return {};
    auto region = Surface(SDL_CreateRGBSurfaceWithFormat(0,texture->width(),texture->height(),32,
                                                        SDL_PIXELFORMAT_RGBA32),SDL_FreeSurface);
    if(!region) return {};
    SDL_BlendMode blend;
    SDL_GetSurfaceBlendMode(atlas.get(),&blend);
    SDL_SetSurfaceBlendMode(atlas.get(),SDL_BLENDMODE_NONE);
    SDL_Rect rect{texture->x(),texture->y(),texture->width(),texture->height()};
    SDL_BlitSurface(atlas.get(),&rect,region.get(),nullptr);
    SDL_SetSurfaceBlendMode(atlas.get(),blend);
    if(mirrored) {
        for(int y=0;y<region->h;++y) {
            auto row = reinterpret_cast<Uint32*>(static_cast<Uint8*>(region->pixels)+y*region->pitch);
            for(int x=0;x<region->w/2;++x) std::swap(row[x],row[region->w-1-x]);
        }
    }
    SDL_SetSurfaceBlendMode(region.get(),SDL_BLENDMODE_BLEND);
    mSurfaces.emplace(texture.get(),region);
    return region;
}

std::shared_ptr<eTexture> eSaltTextures::canvas(int width, int height, const Paint& paint) {
    // SDL2-compat's software render targets make blended edge pixels opaque.
    // Compose on RGBA surfaces instead, then upload the completed layer once.
    auto surface = SDL_CreateRGBSurfaceWithFormat(0,width*mZoom/2,height*mZoom/2,32,SDL_PIXELFORMAT_RGBA32);
    if(!surface) return nullptr;
    SDL_FillRect(surface,nullptr,0);
    auto previous = mCanvas;
    mCanvas = surface;
    paint();
    mCanvas = previous;
    // Surface blits accumulate premultiplied colour. PNG/SDL textures expect
    // straight RGBA, so undo that multiplication on translucent edge pixels.
    for(int y=0;y<surface->h;++y) {
        auto row = static_cast<Uint8*>(surface->pixels)+y*surface->pitch;
        for(int x=0;x<surface->w;++x) {
            auto p = row+4*x;
            if(p[3]>0 && p[3]<255)
                for(int c=0;c<3;++c) p[c]=std::min(255,(int(p[c])*255+p[3]/2)/p[3]);
        }
    }
    auto result = std::make_shared<eTexture>();
    return result->load(mRenderer,surface) ? result : nullptr;
}

void eSaltTextures::blit(SDL_Surface* surface, int x, int y, int width, int height) {
    if(!surface) return;
    SDL_Rect dest{int(std::round(x*mZoom/2.0)), int(std::round(y*mZoom/2.0)),
                  std::max(1,width*mZoom/2),std::max(1,height*mZoom/2)};
    SDL_BlitScaled(surface,nullptr,mCanvas,&dest);
}

void eSaltTextures::draw(const std::shared_ptr<eTexture>& texture,
                          int x, int y, int width, int height) {
    if(!texture) return;
    const auto found = mSurfaces.find(texture.get());
    if(found!=mSurfaces.end()) blit(found->second.get(),x,y,width,height);
}

std::shared_ptr<eTexture> eSaltTextures::warehouse(int count) {
    const int id = std::clamp(count,1,4)-1;
    const auto base = eGameTextures::buildings()[mZoom-1].fWarehouseEmpty;
    atlasRegion(base,std::to_string(15*mZoom)+"/stor_bays_0.png");
    if(!mWarehouse[id]) mWarehouse[id] = canvas(58,50,[&]() {
        // Use the ordinary empty storage bay, never the wool cargo artwork.
        // Keep the floor at its original bottom anchor. The taller canvas lets
        // cargo rise above the bay, as the original wine and wool stacks do.
        draw(base,0,14,58,36);
        constexpr SDL_Point positions[4][4] = {
            {{18,10}},
            {{9,7},{27,16}},
            {{18,2},{7,13},{29,13}},
            {{18,1},{7,8},{29,8},{18,16}}
        };
        for(int i=0;i<=id;++i) draw(sack,positions[id][i].x,positions[id][i].y,22,22);
    });
    return mWarehouse[id];
}

std::shared_ptr<eTexture> eSaltTextures::cart(int orientation, int count) {
    const int oi = std::clamp(orientation,0,7);
    const int tier = count>=4 ? 1 : 0;
    auto& result = mCart[oi][tier];
    if(result) return result;
    const auto base = eGameTextures::characters()[mZoom-1].fEmptyCart.getTexture(oi);
    if(!base || base->isNull()) return nullptr;
    // Reserve room above the bed for cargo, keeping the original wheel/handle
    // sprite and its orientation-specific positioning offsets.
    const int width = int(std::ceil(base->width()*2.0/mZoom));
    const int height = int(std::ceil(base->height()*2.0/mZoom))+8;
    const SDL_Point beds[] = {{12,12},{13,9},{17,10},{13,12},
                              {19,10},{25,9},{24,12},{13,12}};
    const auto original = atlasRegion(base,std::to_string(15*mZoom)+"/cart_0.png",oi>=4 && oi<=6);
    result = canvas(width,height,[&]() {
        blit(original.get(),0,8,width,height-8);
        const auto bed = beds[oi];
        draw(sack,bed.x-5,bed.y,10,10);
        if(tier) draw(sack,bed.x+1,bed.y+3,10,10);
    });
    if(result) result->setOffset(base->offsetX(),base->offsetY()+8);
    return result;
}

std::shared_ptr<eTexture> eSaltTextures::houseStock(eResourceType type, int count) {
    using R = eResourceType;
    const bool preserved = type==R::saltedFish || type==R::saltedMeat;
    const int visible = std::clamp(preserved ? (count+1)/2 : count,1,4);
    const auto key = std::make_tuple(int(type),visible);
    auto found = mHouseStock.find(key);
    if(found!=mHouseStock.end()) return found->second;
    Surface food;
    if(type!=R::salt) {
        const bool fish = type==R::fish || type==R::saltedFish;
        // Reuse the game's individual food units without their warehouse floor.
        for(const auto& ui : eGameTextures::interface()) {
            const auto unit = fish ? ui.fFishUnit : ui.fMeatUnit;
            if(unit) {
                food=atlasRegion(unit,std::to_string(ui.fTileH)+"/interface_stor_bays_0.png");
                break;
            }
        }
    }
    auto result = canvas(118,94,[&]() {
        if(type==R::salt) {
            for(int i=0;i<visible;++i) {
                const auto p = foregroundStock[visible-1][i];
                draw(buildingSack,p.x,p.y,18,18);
            }
        } else {
            const bool meat = type==R::meat || type==R::saltedMeat;
            const SDL_Point raw[] = {{53,59},{60,62},{62,56},{69,59}};
            const SDL_Point ready[] = {{70,46},{77,49},{79,43},{86,46}};
            for(int i=0;i<visible;++i) {
                const auto p = (preserved ? ready : raw)[i];
                if(food && preserved) SDL_SetSurfaceColorMod(food.get(),meat?115:180,meat?65:118,meat?55:65);
                blit(food.get(),p.x+(meat?3:0),p.y+(meat?2:0),11,7);
                if(food) SDL_SetSurfaceColorMod(food.get(),255,255,255);
            }
        }
    });
    mHouseStock.emplace(key,result);
    return result;
}

std::shared_ptr<eTexture> eSaltTextures::worksStock(int count) {
    const int tier = std::clamp((count+1)/2,1,4)-1;
    if(!mWorksStock[tier]) mWorksStock[tier] = canvas(118,100,[&]() {
        for(int i=0;i<=tier;++i) {
            const auto p = foregroundStock[tier][i];
            draw(buildingSack,p.x,p.y+6,18,18);
        }
    });
    return mWorksStock[tier];
}

std::shared_ptr<eTexture> eSaltTextures::worker(bool saltWorks, int frame) {
    const int pose = std::clamp(frame,0,3);
    auto& result = mWorkerLayers[saltWorks ? 1 : 0][pose];
    if(!result) result = canvas(118,saltWorks ? 100 : 94,[&]() {
        draw(mWorkers[pose],38,saltWorks ? 51 : 45,22,26);
    });
    return result;
}
