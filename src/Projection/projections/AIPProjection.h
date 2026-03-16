#pragma once

#include "../Projection.h"

class AIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
