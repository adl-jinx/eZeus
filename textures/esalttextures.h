#pragma once

#include "etexture.h"
#include "engine/eresourcetype.h"
#include <array>
#include <functional>
#include <map>
#include <tuple>

enum class eTileSize : int;

// Custom salt artwork and cached inventory layers. Coordinates in the overlay
// canvases are pixels at tile height 30; the renderer applies the zoom scale.
class eSaltTextures {
public:
    eSaltTextures(SDL_Renderer* renderer, int zoom);
    static eSaltTextures& get(eTileSize size);

    std::shared_ptr<eTexture> works, sack, buildingSack, icon;
    std::shared_ptr<eTexture> warehouse(int count);
    std::shared_ptr<eTexture> cart(int orientation, int count);
    std::shared_ptr<eTexture> houseStock(eResourceType type, int count);
    std::shared_ptr<eTexture> worksStock(int count);
    std::shared_ptr<eTexture> worker(bool saltWorks, int frame);

private:
    using Paint = std::function<void()>;
    std::shared_ptr<eTexture> canvas(int width, int height, const Paint& paint);
    void draw(const std::shared_ptr<eTexture>& texture, int x, int y, int w, int h);
    using Surface = std::shared_ptr<SDL_Surface>;
    std::shared_ptr<eTexture> loadImage(const unsigned char* data, int length);
    Surface atlasRegion(const std::shared_ptr<eTexture>& texture,
                        const std::string& atlas, bool mirrored = false);
    void blit(SDL_Surface* surface, int x, int y, int w, int h);
    SDL_Renderer* mRenderer;
    int mZoom;
    SDL_Surface* mCanvas = nullptr;
    std::map<const eTexture*, Surface> mSurfaces;
    std::map<std::string, Surface> mAtlases;
    std::array<std::shared_ptr<eTexture>, 4> mWorkers;
    std::map<std::tuple<int, int>, std::shared_ptr<eTexture>> mHouseStock;
    std::array<std::shared_ptr<eTexture>, 4> mWarehouse;
    std::array<std::shared_ptr<eTexture>, 4> mWorksStock;
    std::array<std::array<std::shared_ptr<eTexture>, 2>, 8> mCart;
    std::array<std::array<std::shared_ptr<eTexture>, 4>, 2> mWorkerLayers;
};
