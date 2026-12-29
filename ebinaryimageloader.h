#ifndef EBINARYIMAGELOADER_H
#define EBINARYIMAGELOADER_H

#include "etexture.h"

class eBinaryImageLoader {
public:
    // Caller owns the decoded surface. Used for alpha-correct CPU composition.
    static SDL_Surface* loadSurface(const std::string& path);
    static std::shared_ptr<eTexture> load(SDL_Renderer* const r,
                                          const std::string& path);
};

#endif // EBINARYIMAGELOADER_H
