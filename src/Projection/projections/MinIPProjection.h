#pragma once

#include "../Projection.h"

/**
 * @brief Minimum-intensity projection over a volume slab.
 */
class MinIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
