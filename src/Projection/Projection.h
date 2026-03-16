#pragma once

#include "../Image/Image.h"
#include "../Volume/Volume.h"

class Projection {
public:
    Projection() = default;
    Projection(int zStart, int zEnd);
    virtual ~Projection() = default;

    virtual Image apply(const Volume& volume) const = 0;

protected:
    int zStart(const Volume& volume) const;
    int zEnd(const Volume& volume) const;

private:
    int zStart_ = -1;
    int zEnd_ = -1;
};
