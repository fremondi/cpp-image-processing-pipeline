#ifndef EMBOSS_FILTER_H
#define EMBOSS_FILTER_H

#include "../Filter.h"
#include "../../Image/Image.h"
#include <string>

class EmbossFilter : public Filter
{
public:

    EmbossFilter(float strength,
                 const std::string& direction,
                 const std::string& colourspace = "HSV");

    void apply(Image& image) override;

    std::string name() const override
    {
        return "Emboss";
    }

private:

    float       strength_;
    std::string direction_;
    std::string colourspace_;

};

#endif