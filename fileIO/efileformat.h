#ifndef EFILEFORMAT_H
#define EFILEFORMAT_H

namespace eFileFormat {
    enum {
        initial,
        settlerEmigrant,
        cartTarget,
        troopsRequestFix,

        foodStock,
        saltWorks,
        saltingHouse,
        nextVersion
    };

    const int version = nextVersion - 1;
}

#endif // EFILEFORMAT_H
