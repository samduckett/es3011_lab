#pragma once
#include <math.h>

class MotionProfile
{
    float dist = 0, vpk = 0, a = 1, tAcc = 0, tCruise = 0, total = 0;

public:
    void plan(float distance, float vmax, float amax)
    {
        dist = fabsf(distance);
        a = amax;
        vpk = vmax;
        total = 0;
        if (dist <= 0)
        {
            vpk = tAcc = tCruise = 0;
            return;
        }

        if (vpk * vpk / a > dist)
            vpk = sqrtf(dist * a);
        tAcc = vpk / a;
        tCruise = (dist - vpk * tAcc) / vpk;
        if (tCruise < 0)
            tCruise = 0;
        total = 2 * tAcc + tCruise;
    }

    float duration() const { return total; }

    float position(float t) const
    {
        if (t <= 0)
            return 0;
        if (t >= total)
            return dist;
        if (t < tAcc)
            return 0.5f * a * t * t;
        if (t < tAcc + tCruise)
            return 0.5f * a * tAcc * tAcc + vpk * (t - tAcc);
        float td = total - t;
        return dist - 0.5f * a * td * td;
    }

    float velocity(float t) const
    {
        if (t <= 0 || t >= total)
            return 0;
        if (t < tAcc)
            return a * t;
        if (t < tAcc + tCruise)
            return vpk;
        return a * (total - t);
    }
};
