/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

#include <algorithm>

SeafloorSurvey::SeafloorSurvey(int count)
    : robotCount(count), debris(count)
{
}

void SeafloorSurvey::recordDebris(Location location)
{
    if (location.robot < 0 || location.robot >= robotCount)
        return;

    auto &segments = debris[location.robot];

    auto it = std::lower_bound(
        segments.begin(), segments.end(), location.segment);

    if (it == segments.end() || *it != location.segment)
        segments.insert(it, location.segment);
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
    if (robotCount == 0)
        return 0;

    int strength = 0;

    for (int offset = -1; offset <= 1; ++offset)
    {
        int robot = (location.robot + offset + robotCount) % robotCount;

        const auto &segments = debris[robot];

        auto first = std::lower_bound(
            segments.begin(), segments.end(),
            location.segment - SIGNAL_RANGE);

        auto last = std::upper_bound(
            segments.begin(), segments.end(),
            location.segment + SIGNAL_RANGE);

        strength += static_cast<int>(last - first);
    }

    return strength;
}
