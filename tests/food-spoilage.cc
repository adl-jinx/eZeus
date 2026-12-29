// Run in the disposable SDL session created by tests/food-spoilage.sh.
#include "buildings/efoodvendor.h"
#include "buildings/egranary.h"
#include "buildings/ewarehouse.h"
#include "buildings/ewinery.h"
#include "buildings/esaltinghouse.h"
#include "textures/egametextures.h"
#include "engine/egameboard.h"
#include "enumbers.h"
#include "fileIO/estreams.h"

#include <cassert>

void testFoodSpoilage() {
    using R = eResourceType;
    eFoodStock preserved;
    preserved.add(R::saltedFish,4);
    preserved.add(R::saltedMeat,4);
    assert(preserved.advance(100000).empty());
    assert(preserved.freshness(R::saltedFish).daysLeft == -1);
    eWorldBoard world;
    eGameBoard board(world);
    board.initialize(24, 24);
    const auto id = eCityId::city0;
    if(!board.boardCityWithId(id)) board.addCityToBoard(id);
    // The custom sprite is independent of the installed .e texture packs,
    // including the two larger zoom levels absent from the test installation.
    auto renderer = eGameTextures::buildings()[0].fRenderer;
    for(int zoom = 1; zoom <= 4; ++zoom) {
        eBuildingTextures graphics(60*zoom/2, 15*zoom, renderer);
        graphics.loadSaltingHouse();
        auto texture = graphics.fSaltingHouse;
        assert(texture && !texture->isNull());
        assert(texture->width() == 59*zoom);
        assert(texture->height() == 47*zoom);
        assert(texture->offsetX() == 0 && texture->offsetY() == 0);
        graphics.loadSaltingHouse();
        assert(graphics.fSaltingHouse == texture);
    }
    eSaltingHouse saltingHouse(board, id);
    assert(saltingHouse.spanW() == 2 && saltingHouse.spanH() == 2);
    for(auto size : {eTileSize::s15, eTileSize::s30}) {
        const auto texture = saltingHouse.getTexture(size);
        assert(texture && !texture->isNull());
        assert(texture == eGameTextures::buildings()[int(size)].fSaltingHouse);
        assert(texture != eGameTextures::buildings()[int(size)].fOlivePress);
    }
    eGranary granary(board, id), second(board, id);
    eCartTransporter cart(board);
    cart.setBothCityIds(id);
    eFoodVendor vendor(board, id);

    // Freshness describes existing stock without advancing or removing it.
    eFoodStock overview;
    overview.add(R::fish, 2, 50);
    overview.add(R::fish, 2, 10);
    overview.add(R::wheat, 3);
    auto fresh = overview.freshness(R::fish);
    assert(fresh.amount == 4 && fresh.percent == 50 && fresh.daysLeft == 10 && fresh.expiring == 2);
    assert(overview.count(R::fish) == 4);
    fresh = overview.freshness(R::wheat);
    assert(fresh.amount == 3 && fresh.percent == 100 && fresh.daysLeft == -1 && fresh.expiring == 0);
    assert(overview.freshness(R::meat).amount == 0);
    eNumbers::sFoodSpoilageEnabled = 0;
    fresh = overview.freshness(R::fish);
    assert(fresh.paused && fresh.expiring == 0 && fresh.daysLeft == 10);
    eNumbers::sFoodSpoilageEnabled = 1;
    eNumbers::sShelfLifeFish = 1;
    fresh = overview.freshness(R::fish);
    assert(fresh.daysLeft == 0 && fresh.expiring == 4);
    eNumbers::sShelfLifeFish = 2;

    // One "food" cart carries fish of age 50 and freshly produced meat.
    assert(granary.add(R::fish, 3) == 3);
    granary.ageFood(50);
    assert(granary.add(R::meat, 2) == 2);
    assert(granary.add(R::wheat, 1) == 1);
    assert(cart.loadFrom(granary, R::food, 4) == 4);
    assert(cart.foodStock().count(R::fish) == 3);
    assert(cart.deliverTo(vendor, 2) == 2);
    assert(vendor.peddlerResource() == 200);
    eFoodStock pantry;
    assert(vendor.takeForPeddler(50, &pantry) == 50);
    assert(pantry.advance(9).empty());
    assert(pantry.advance(1).front().amount == 50);
    vendor.ageFood(9);
    assert(vendor.peddlerResource() == 150);
    vendor.ageFood(1);
    assert(vendor.peddlerResource() == 0);
    cart.ageFood(10);
    assert(cart.resCount() == 1 && cart.foodStock().count(R::meat) == 1);
    assert(cart.deliverTo(vendor, 1) == 1);
    vendor.ageFood(79);
    assert(vendor.peddlerResource() == 100);
    vendor.ageFood(1);
    assert(vendor.peddlerResource() == 0);
    granary.ageFood(90);
    assert(granary.count(R::food) == 1 && granary.count(R::wheat) == 1);

    // A partial delivery into a newer batch must not refresh either side.
    granary.add(R::fish, 4);
    granary.ageFood(59);
    second.add(R::fish, 2);
    assert(cart.loadFrom(granary, R::fish, 4) == 4);
    assert(cart.deliverTo(second, 3) == 3);
    second.ageFood(1);
    cart.ageFood(1);
    assert(cart.resCount() == 0 && second.count(R::fish) == 2);
    eNumbers::sFoodSpoilageEnabled = 0;
    second.ageFood(500);
    assert(second.count(R::fish) == 2);
    eNumbers::sFoodSpoilageEnabled = 1;
    second.ageFood(58);
    assert(second.count(R::fish) == 2);

    // Save the granary the day before expiry, then load it into a new one.
    char bytes[16384] = {};
    eWriteStream out{eWriteTarget(bytes)};
    out.writeFormat("test");
    second.write(out);
    eReadStream in{eReadSource(bytes)};
    in.readFormat();
    eGranary restored(board, id);
    restored.read(in);
    in.handlePostFuncs();
    assert(restored.count(R::fish) == 2);
    restored.ageFood(1);
    assert(restored.count(R::fish) == 0);

    eWarehouse warehouse(board, id);
    eWinery winery(board, id);
    assert(warehouse.add(R::grapes, 2) == 2);
    warehouse.ageFood(89);
    assert(cart.loadFrom(warehouse, R::grapes, 2) == 2);
    assert(cart.deliverTo(winery, 2) == 2);
    assert(winery.rawCount() == 2);
    winery.ageFood(1);
    assert(winery.rawCount() == 0);
    assert(winery.add(R::wine, 2) == 2);
    winery.ageFood(500);
    assert(winery.count(R::wine) == 2);
    eNumbers::sShelfLifeWine = 1;
    winery.ageFood(30);
    assert(winery.count(R::wine) == 0);
    eNumbers::sShelfLifeWine = 0;
}
