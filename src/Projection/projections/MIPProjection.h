#pragma once

#include "../Projection.h"

/**
 * @brief Maximum-intensity projection over a volume slab.
 */
class MIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
