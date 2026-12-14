#ifndef BEST_FIT_ELLIPSE_H
#define BEST_FIT_ELLIPSE_H

#include "GeometryUtils.h"

#include <string>
#include <vector>

class BestFitEllipse
{
public:
    static bool fit(
        const std::vector<GeometryUtils::Point2D>& points,
        GeometryUtils::Ellipse& ellipse,
        std::string& errorMessage);
};

#endif
