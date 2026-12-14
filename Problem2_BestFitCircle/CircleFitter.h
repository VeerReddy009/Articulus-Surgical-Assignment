#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include "GeometryUtils.h"

#include <string>
#include <vector>

class CircleFitter
{
public:
    static bool fit(
        const std::vector<GeometryUtils::Point2D>& points,
        GeometryUtils::Circle& circle,
        std::string& errorMessage);
};

#endif
