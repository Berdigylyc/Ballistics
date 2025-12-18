//
// gravity_test.cpp
//

#include <gtest/gtest.h>
#include <GeographicLib/GravityModel.hpp>
#include <array>
#include <iostream>

#include "include/GravityModel.h"
#include "include/FrameConvertor.h"
#include "include/TimeConverter.h"

using Interpolator = linear_interpolator<int, double>;
using Container    = DutContainer<Interpolator>;

static constexpr int NUM_POINTS = 100;

// Radii from Earth surface to GEO
static const std::array<double, NUM_POINTS> referenceRadii = []{
    std::array<double, NUM_POINTS> arr{};
    constexpr double r_min = 6378137.0;
    constexpr double r_max = 42164000.0;
    for (int i = 0; i < NUM_POINTS; ++i)
        arr[i] = r_min + i * (r_max - r_min) / (NUM_POINTS - 1);
    return arr;
}();


struct DummySatellite {};

class GravityTest : public ::testing::Test
{
protected:
    Container container;
    TimeConvertor<Container> timeConvertor{container};
    FrameConvertor<Container> frameConvertor{timeConvertor};

    GeographicLib::GravityModel model{
        "egm2008",
        "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",
        64, 64
    };

    // Earth orientation parameters
    const double xp  = 0.0;
    const double yp  = 0.0;
    const double dxp = 0.0;
    const double dyp = 0.0;

    GravityAccel<Container> gravity{
        model, frameConvertor, xp, yp, dxp, dyp
    };

    const Time<Scale::TT> tt{2454195.5, 0.500754444444444};

    const Eigen::Vector3d v_zero = Eigen::Vector3d::Zero();
    DummySatellite sat;

    static constexpr double eps = 1e-12;
};

TEST_F(GravityTest, Compare100PointsVerbose)
{
    for (int i = 0; i < NUM_POINTS; ++i)
    {
        // Position in GCRF (x-axis)
        Eigen::Vector3d r_gcrf{referenceRadii[i], 0.0, 0.0};

        Eigen::Vector3d g_gcrf =
            gravity.acceleration(r_gcrf, v_zero, tt, sat);

        std::cout << "Point " << i
                  << " | r = " << referenceRadii[i]
                  << " | gx = " << g_gcrf.x()
                  << " | gy = " << g_gcrf.y()
                  << " | gz = " << g_gcrf.z()
                  << '\n';
    }
}
TEST_F(GravityTest, GenerateGravityAccelerationTable500Points) {
    const int n_points = 500;
    const double r_earth = 6'371'000.0;       // Earth radius in meters
    const double r_min = r_earth + 100'000.0; // 100 km above surface
    const double r_max = r_earth + 1'000'000.0; // 1000 km above surface
    const double dr = (r_max - r_min) / (n_points - 1);

    std::ofstream file("gravity_table.txt");
    for (int i = 0; i < n_points; ++i) {
        double r_val = r_min + i * dr;
        Eigen::Vector3d r{r_val, 0.0, 0.0};
        Eigen::Vector3d a = gravity.acceleration(r, v_zero, tt, sat);

        file << r_val << "," << a.x() << "," << a.y() << "," << a.z() << "\n";

        EXPECT_TRUE(a.allFinite());  // sanity check
    }

    file.close();
}
