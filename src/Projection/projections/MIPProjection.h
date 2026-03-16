#pragma once

#include "../Projection.h"

class MIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
