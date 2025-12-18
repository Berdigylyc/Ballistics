
#include <fstream>
#include <gtest/gtest.h>

#include "/home/berdigylych/Ballistics/mylibs/third_party/GOST4401_81Raw.hpp"
#include "include/AirdragModel.h"
#include "include/Time.h"

struct TestSatellite
{
    double R = 6'371'000;
    double mass = 1000;
    double dragcoeff = 1.0;
    double reflectcoeff = 1.0;
    double area = 2.0;
};

class AirDragTest : public ::testing::Test
{
protected:
    TestSatellite sat;
    AirDrag<TestSatellite> airdrag{sat};

    const Eigen::Vector3d v_zero = Eigen::Vector3d::Zero();
    const Eigen::Vector3d r_surface = Eigen::Vector3d(sat.R, 0.0, 0.0);
    const Eigen::Vector3d r_100km   = Eigen::Vector3d(sat.R + 100'000, 0.0, 0.0);


    const Time<Scale::TT> tt{2454195.5, 0.500754444444444};
};

TEST_F(AirDragTest, DensityFunction_OutOfRange_Throws)
{
    EXPECT_THROW(density(70'000), std::runtime_error);
    EXPECT_THROW(density(1'500'000), std::runtime_error);
}

TEST_F(AirDragTest, DensityFunction_Interpolation)
{
    double h1 = GOST4401_81Raw::height[0];
    double h2 = GOST4401_81Raw::height[1];
    double expected = std::lerp(GOST4401_81Raw::density[0], GOST4401_81Raw::density[1], 0.5);
    double actual = density((h1 + h2) / 2.0);
    EXPECT_NEAR(expected, actual, 1e-12);
}

TEST_F(AirDragTest, AccelerationAtRest)
{
    Eigen::Vector3d a = airdrag.acceleration(r_surface, v_zero, tt, sat);
    EXPECT_EQ(a.norm(), 0.0);
}

TEST_F(AirDragTest, AccelerationNonZero)
{
    Eigen::Vector3d v{1000.0, 0.0, 0.0}; // 1 km/s
    Eigen::Vector3d a = airdrag.acceleration(r_100km, v, tt, sat);

    EXPECT_GT(a.norm(), 0.0);
    EXPECT_LT(a.norm(), v.norm()); // drag should be smaller than velocity magnitude
}
TEST_F(AirDragTest, AirDragAccValue)
{
    Eigen::Vector3d v{1000.0, 0.0, 0.0};
    Eigen::Vector3d a = airdrag.acceleration(r_100km, v, tt, sat);
    std::cout << a << std::endl;
}

TEST_F(AirDragTest, NegativeSatelliteParameters_Throws)
{
    TestSatellite badSat{-1.0, -1.0, -1.0, -1.0};
    EXPECT_THROW(AirDrag<TestSatellite> badDrag(badSat), std::invalid_argument);
}
TEST_F(AirDragTest, GenerateDragAccelerationTable) {
    std::ofstream file("airdrag_table.txt");
    const int n_points = 500;
    const double h_min = 100'000.0;  // 100 km
    const double h_max = 1'000'000.0; // 1000 km
    const double dh = (h_max - h_min) / (n_points - 1);

    Eigen::Vector3d v{1000.0, 0.0, 0.0}; // fixed velocity 1 km/s

    for (int i = 0; i < n_points; ++i) {
        double h = h_min + i * dh;
        Eigen::Vector3d r = Eigen::Vector3d(sat.R + h, 0.0, 0.0);

        Eigen::Vector3d a = airdrag.acceleration(r, v, tt, sat);
        file << (sat.R+h) << "," << a.x() << "," << a.y() << "," << a.z() << "\n";

        EXPECT_TRUE(a.allFinite()); // basic sanity check
    }

    file.close();
}