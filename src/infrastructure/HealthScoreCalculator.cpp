#include "HealthScoreCalculator.h"
#include <algorithm>

int HealthScoreCalculator::calculate(int streamQuality, bool devicePresent) const
{
    int score = std::clamp(streamQuality, 0, 100);
    if (!devicePresent)
        score -= 25;
    return std::clamp(score, 0, 100);
}
