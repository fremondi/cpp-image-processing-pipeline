#pragma once

#include "../Projection.h"

/**
 * @brief Average-intensity projection over a volume slab.
 */
class AIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
