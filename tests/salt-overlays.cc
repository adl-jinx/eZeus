// Run inside the initialized SDL session used by food-spoilage.sh.
#include "buildings/esaltinghouse.h"
#include "buildings/esaltworks.h"
#include "buildings/ewarehouse.h"
#include "characters/ecarttransporter.h"
#include "engine/egameboard.h"
#include "textures/egametextures.h"
#include "textures/esalttextures.h"
#include "enumbers.h"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <set>

namespace {
using R = eResourceType;
constexpr auto size = eTileSize::s30;
void snapshot(const std::string& name, SDL_Renderer* renderer, int w, int h,
              const std::function<void()>& paint) {
    const auto folder = std::getenv("EZEUS_SPRITE_REVIEW_DIR");
    if(!folder) return;
    std::filesystem::create_directories(folder);
    auto target = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,w,h);
    assert(target);
    auto previous = SDL_GetRenderTarget(renderer);
    assert(SDL_SetRenderTarget(renderer,target)==0);
    SDL_SetRenderDrawColor(renderer,0,0,0,0);
    SDL_RenderClear(renderer);
    paint();
    auto surface = SDL_CreateRGBSurfaceWithFormat(0,w,h,32,SDL_PIXELFORMAT_RGBA32);
    assert(surface);
    assert(SDL_RenderReadPixels(renderer,nullptr,surface->format->format,surface->pixels,surface->pitch)==0);
    const auto path = std::filesystem::path(folder)/(name+".png");
    assert(IMG_SavePNG(surface,path.string().c_str())==0);
    SDL_FreeSurface(surface);
    SDL_SetRenderTarget(renderer,previous);
    SDL_DestroyTexture(target);
}
void buildingSnapshot(const std::string& name, eBuilding& building) {
    auto renderer = eGameTextures::buildings()[1].fRenderer;
    auto base = building.getTexture(size);
    snapshot(name,renderer,base->width(),base->height(),[&]() {
        base->render(renderer,0,0);
        for(const auto& overlay : building.getOverlays(size)) {
            assert(overlay.fAlignTop && overlay.fX==0 && overlay.fY==0);
            assert(overlay.fTex && !overlay.fTex->isNull());
            overlay.fTex->render(renderer,0,0);
        }
    });
}
}

void testSaltOverlays() {
    eWorldBoard world;
    eGameBoard board(world);
    board.initialize(24,24);
    const auto city = eCityId::city0;
    if(!board.boardCityWithId(city)) board.addCityToBoard(city);
    const int saltingEnabled = eNumbers::sSaltingHouseEnabled;
    const int saltEnabled = eNumbers::sSaltWorksEnabled;
    eNumbers::sSaltingHouseEnabled = eNumbers::sSaltWorksEnabled = 1;
    auto renderer = eGameTextures::buildings()[1].fRenderer;

    // Decoding all zooms does not depend on original game texture packs.
    for(int z=1;z<=4;++z) {
        eSaltTextures art(renderer,z);
        assert(art.works && art.sack && art.icon);
        assert(art.works->width()==59*z && art.works->height()==50*z);
        assert(art.sack->width()==11*z && art.sack->height()==11*z);
        assert(art.buildingSack->width()==9*z && art.buildingSack->height()==9*z);
        for(int pose=0;pose<4;++pose) assert(art.worker(true,pose));
    }

    eSaltingHouse house(board,city);
    assert(house.overlayEnabled() && house.getOverlays(size).empty());
    assert(!house.working());
    buildingSnapshot("house-empty",house);
    house.add(R::fish,4);
    assert(!house.working() && house.getOverlays(size).size()==1);
    house.add(R::salt,2);
    assert(!house.working() && house.getOverlays(size).size()==2);
    buildingSnapshot("house-stocked-idle",house);
    house.setEmployed(12);
    assert(house.working() && house.getOverlays(size).size()==3);
    std::set<const eTexture*> poses;
    for(int frame=0;frame<4;++frame) {
        const auto layers = house.getOverlays(size);
        poses.insert(layers[layers.size()-2].fTex.get());
        buildingSnapshot("house-working-"+std::to_string(frame),house);
        for(int i=0;i<6;++i) board.incFrame();
    }
    assert(poses.size()==4);
    house.add(R::saltedFish,8);
    assert(!house.working()); // Output full: keep inventory, stop worker.
    assert(house.getOverlays(size).size()==3);
    buildingSnapshot("house-output-full",house);
    house.take(R::saltedFish,4);
    assert(house.working());
    eNumbers::sSaltingHouseEnabled=0;
    assert(!house.working() && house.getOverlays(size).size()==3);
    eNumbers::sSaltingHouseEnabled=1;
    house.setShutDown(true);
    assert(!house.working() && house.getOverlays(size).size()==3);
    buildingSnapshot("house-shut-down-stock",house);
    house.take(R::salt,4); house.take(R::fish,4); house.take(R::saltedFish,8);
    assert(house.getOverlays(size).empty());
    house.add(R::meat,4); house.add(R::salt,1);
    house.setShutDown(false); house.setEmployed(12);
    assert(house.working());
    buildingSnapshot("house-meat",house);
    house.add(R::saltedMeat,4);
    buildingSnapshot("house-preserved-meat",house);

    eSaltWorks works(board,city);
    assert(works.overlayEnabled() && !works.working() && works.getOverlays(size).empty());
    buildingSnapshot("works-empty",works);
    works.setEmployed(12);
    assert(works.working() && works.getOverlays(size).size()==1);
    buildingSnapshot("works-working",works);
    works.add(R::salt,2);
    assert(works.getOverlays(size).size()==2);
    buildingSnapshot("works-stock",works);
    works.add(R::salt,6);
    assert(!works.working() && works.getOverlays(size).size()==1);
    buildingSnapshot("works-full",works);
    works.take(R::salt,8);
    assert(works.working() && works.getOverlays(size).size()==1);
    eNumbers::sSaltWorksEnabled=0;
    assert(!works.working() && works.getOverlays(size).empty());
    works.add(R::salt,2);
    assert(works.getOverlays(size).size()==1);
    works.setShutDown(true);
    assert(works.getOverlays(size).size()==1);

    eWarehouse warehouse(board,city);
    warehouse.add(R::salt,4);
    const auto overlays = warehouse.getOverlays(size);
    assert(!overlays.empty());
    auto& art = eSaltTextures::get(size);
    bool foundSalt=false;
    for(const auto& overlay : overlays)
        if(overlay.fTex==art.warehouse(4)) foundSalt=true;
    assert(foundSalt);
    assert(art.warehouse(4)!=eGameTextures::buildings()[1].fWarehouseFleece.getTexture(3));
    for(int count=1;count<=4;++count) {
        auto texture = art.warehouse(count);
        assert(texture && !texture->isNull());
        if(count>1) assert(texture!=art.warehouse(count-1));
        assert(texture->width()==58 && texture->height()==50);
        snapshot("warehouse-"+std::to_string(count),renderer,58,50,[&](){texture->render(renderer,0,0);});
    }
    assert(eResourceTypeHelpers::icon(eUIScale::small,R::salt)==art.icon);
    snapshot("salt-icon",renderer,26,24,[&](){art.icon->render(renderer,0,0);});

    eCartTransporter cart(board);
    cart.setBothCityIds(city);
    cart.setResourceValue(R::salt,4);
    cart.setActionType(eCharacterActionType::walk);
    for(int orientation=0;orientation<8;++orientation) {
        cart.setOrientation(eOrientation(orientation));
        auto texture=cart.getSecondaryTexture(size).fTex;
        assert(texture && !texture->isNull());
        assert(texture==art.cart(int(cart.rotatedOrientation()),4));
        assert(texture!=eGameTextures::characters()[1].fFleeceCart[int(cart.rotatedOrientation())].getTexture(1));
        snapshot("cart-"+std::to_string(orientation),renderer,texture->width(),texture->height(),[&](){texture->render(renderer,0,0);});
    }
    assert(art.cart(0,1)!=art.cart(0,4));

    // A cached transparent overlay must blend exactly like the original sack.
    // This catches opaque black fringes on SDL2-compat's software backend.
    const auto renderSack = [&](bool cached) {
        auto target = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,118,94);
        assert(target);
        auto previous = SDL_GetRenderTarget(renderer);
        assert(SDL_SetRenderTarget(renderer,target)==0);
        SDL_SetRenderDrawColor(renderer,197,159,102,255);
        SDL_RenderClear(renderer);
        if(cached) art.houseStock(R::salt,1)->render(renderer,0,0);
        else art.buildingSack->render(renderer,38,59);
        std::vector<Uint8> pixels(118*94*4);
        assert(SDL_RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_RGBA32,pixels.data(),118*4)==0);
        SDL_SetRenderTarget(renderer,previous);
        SDL_DestroyTexture(target);
        return pixels;
    };
    const auto directSack = renderSack(false), cachedSack = renderSack(true);
    for(size_t i=0;i<directSack.size();++i)
        assert(std::abs(int(directSack[i])-int(cachedSack[i]))<=5);

    // New layer creation must preserve the caller's render state.
    SDL_Rect originalViewport; SDL_RenderGetViewport(renderer,&originalViewport);
    SDL_Rect viewport{5,7,200,150},clip{3,4,50,40};
    SDL_RenderSetScale(renderer,1.25f,1.25f);
    SDL_RenderSetViewport(renderer,&viewport); SDL_RenderSetClipRect(renderer,&clip);
    SDL_SetRenderDrawColor(renderer,31,42,53,64);
    assert(art.houseStock(R::saltedMeat,8));
    SDL_Rect restored; SDL_RenderGetViewport(renderer,&restored);
    assert(restored.x==viewport.x && restored.y==viewport.y && restored.w==viewport.w && restored.h==viewport.h);
    SDL_RenderGetClipRect(renderer,&restored);
    assert(SDL_RenderIsClipEnabled(renderer) && restored.x==clip.x && restored.y==clip.y && restored.w==clip.w && restored.h==clip.h);
    float sx,sy; SDL_RenderGetScale(renderer,&sx,&sy); assert(sx==1.25f && sy==1.25f);
    Uint8 r,g,b,a; SDL_GetRenderDrawColor(renderer,&r,&g,&b,&a); assert(r==31 && g==42 && b==53 && a==64);
    SDL_RenderSetScale(renderer,1,1); SDL_RenderSetViewport(renderer,&originalViewport); SDL_RenderSetClipRect(renderer,nullptr);
    eNumbers::sSaltingHouseEnabled = saltingEnabled;
    eNumbers::sSaltWorksEnabled = saltEnabled;
}
