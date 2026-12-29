#include "ebinaryimageloader.h"

#include <fstream>
#include <vector>

#include "esplitbinary.h"
#include "egamedir.h"

std::shared_ptr<eTexture> eBinaryImageLoader::load(SDL_Renderer* const r,
                                                   const std::string& path) {
    const auto surf = loadSurface(path);
    if(!surf) return nullptr;
    const auto tex = std::make_shared<eTexture>();
    return tex->load(r, surf) ? tex : nullptr;
}

SDL_Surface* eBinaryImageLoader::loadSurface(const std::string& path) {
    const auto it = eBinaryDataMap.find(path);
    if(it == eBinaryDataMap.end()) {
        printf("Could not find '%s' image\n", path.c_str());
        return nullptr;
    }
    const auto& bd = it->second;
    std::string epath;
    switch(bd.fFileId) {
    case eFileId::i:
        epath = eGameDir::iBinaryPath();
        break;
    case eFileId::i15:
        epath = eGameDir::i15BinaryPath();
        break;
    case eFileId::i30:
        epath = eGameDir::i30BinaryPath();
        break;
    case eFileId::i45:
        epath = eGameDir::i45BinaryPath();
        break;
    case eFileId::i60:
        epath = eGameDir::i60BinaryPath();
        break;
    }

    std::ifstream file(epath, std::ios::in | std::ios::binary);
    if(!file) {
        printf("Could not open '%s'\n", epath.c_str());
        return nullptr;
    }

    std::vector<char> data(bd.fSize);
    file.seekg(bd.fPos);
    if(!file.read(data.data(), bd.fSize)) return nullptr;
    file.close();
    const auto rw = SDL_RWFromMem(data.data(), bd.fSize);
    if(!rw) return nullptr;
    const auto surf = IMG_Load_RW(rw, SDL_TRUE);
    if(!surf) {
        printf("Unable to load image %s! SDL_image Error: %s\n",
               path.c_str(), IMG_GetError());
        return nullptr;
    }
    return surf;
}
