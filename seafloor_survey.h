/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>
#include "mothership.h"

class SeafloorSurvey
{
public:
    explicit SeafloorSurvey(int robotCount = 0);

    void recordDebris(Location location);
    int getSignalStrength(Location location) const;

private:
    int robotCount;
    std::vector<std::vector<int>> debris;
};
