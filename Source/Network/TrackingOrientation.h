#pragma once

#include <JuceHeader.h>
#include <cmath>
#include "../Parameters/WFSParameterDefaults.h"

/** Orientation maths shared by the tracking receivers. inputRotation is one
    bearing in whole degrees: the rotation about the vertical (Z) axis. */
namespace WFSNetwork::TrackingOrientation
{
    /** Yaw in degrees of a unit quaternion. */
    inline float yawFromQuaternion (double qx, double qy, double qz, double qw)
    {
        const double yaw = std::atan2 (2.0 * (qw * qz + qx * qy), 1.0 - 2.0 * (qy * qy + qz * qz));
        return static_cast<float> (juce::radiansToDegrees (yaw));
    }

    /** Yaw in degrees of a rotation vector: its direction is the axis, its length
        the angle in radians (PosiStageNet's PSN_DATA_TRACKER_ORI). */
    inline float yawFromRotationVector (double x, double y, double z)
    {
        const double angle = std::sqrt (x * x + y * y + z * z);
        if (! (angle > 1.0e-9) || ! std::isfinite (angle))
            return 0.0f;

        const double s = std::sin (angle * 0.5) / angle;
        return yawFromQuaternion (x * s, y * s, z * s, std::cos (angle * 0.5));
    }

    /** The nearest value inputRotation can hold. */
    inline int toInputRotation (float degrees)
    {
        return WFSParameterDefaults::wrapAxisDegrees (juce::roundToInt (degrees));
    }
}
