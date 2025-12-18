#include <gtest/gtest.h>
#include "include/ThirdBodyAccel.h"
#include "include/AccelCalc.h"
#include "include/Time.h"

struct DummySatellite {};

class ThirdBodyAccelerationTest : public ::testing::Test
{
protected:

    Ephemeris eph{
        "/home/berdigylych/Ballistics/mylibs/third_party/de405.bin"
    };

    ThirdBodyGravity<astro::SUN_ID,  astro::MU_SUN>  sun{eph};
    ThirdBodyGravity<astro::MOON_ID, astro::MU_MOON> moon{eph};

    Acceleration<
        ThirdBodyGravity<astro::SUN_ID,  astro::MU_SUN>,
        ThirdBodyGravity<astro::MOON_ID, astro::MU_MOON>
    > accel{sun, moon};

    DummySatellite sat;

    static constexpr double EARTH_RADIUS = 6'371'000.0;

    const Eigen::Vector3d r{
        EARTH_RADIUS + 400e3, 0.0, 0.0
    };

    const Eigen::Vector3d v = Eigen::Vector3d::Zero();

    const Time<Scale::TT> t0{2459215, 0.5};
    const Time<Scale::TT> t_opposite{
        2459215 + 18,
        0.5
    };
};

TEST_F(ThirdBodyAccelerationTest, TotalAccelerationDirectionChanges)
{
    Eigen::Vector3d a1 = accel.acceleration(r, v, t0, sat);
    Eigen::Vector3d a2 = accel.acceleration(r, v, t_opposite, sat);
    std::cout<< a1;
    EXPECT_LT(a1.normalized().dot(a2.normalized()), 0);
}
TEST_F(ThirdBodyAccelerationTest, GenerateThirdBodyAccelerationTable5000Points) {
    const int n_points = 500;
    const double r_min = EARTH_RADIUS + 100'000.0;   // 100 km
    const double r_max = EARTH_RADIUS + 1'000'000.0; // 1000 km
    const double dr = (r_max - r_min) / (n_points - 1);

    std::ofstream file("thirdbody_table.txt");

    // Place Sun and Moon on the same +X direction (mocking ephemeris if needed)
    for (int i = 0; i < n_points; ++i) {
        double r_val = r_min + i * dr;
        Eigen::Vector3d r_pos{r_val, 0.0, 0.0};
        Eigen::Vector3d a = accel.acceleration(r_pos, v, t0, sat);

        file << r_val << "," << a.x() << "," << a.y() << "," << a.z() << "\n";

        EXPECT_TRUE(a.allFinite()); // sanity check
    }

    file.close();
}
