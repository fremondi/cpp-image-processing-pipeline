// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "../Projection.h"

/**
 * @brief Median-intensity projection over a volume slab.
 */
class MedianAIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
