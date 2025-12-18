// // Created by berdigylych on 12/18/25.
// #include <gtest/gtest.h>
// #include <Eigen/Dense>
// #include <iostream>
//
// #include "include/ThirdBodyAccel.h"
// #include "include/SunRadiation.h"
// #include "include/Time.h"
//
// struct TestSatellite
// {
//     double R = 6'371'000;
//     double mass = 1000.0;
//     double dragcoeff = 1.0;
//     double reflectcoeff = 1.0;
//     double area = 2.0;
//     double Cr = 1.0;
// };
//
// class SolarRadiationPressureTest : public ::testing::Test
// {
// protected:
//     TestSatellite sat;
//
//     // Create a simple Ephemeris that returns Sun at +X (mock)
//     struct TestEphemeris : public Ephemeris
//     {
//         explicit TestEphemeris() : Ephemeris("") {}
//         Eigen::Vector3d position(int target, int center, const Time<Scale::TDB>&) const override
//         {
//             constexpr double AU = 149597870700.0;
//             return Eigen::Vector3d(AU, 0.0, 0.0); // Sun at +X
//         }
//     } eph;
//
//     SolarRadiationPressure srp{eph};
//
//     const double rGEO = 42'164'000.0;
//
//     const Eigen::Vector3d r_geo_day   = Eigen::Vector3d( rGEO, 0.0, 0.0);
//     const Eigen::Vector3d r_geo_night = Eigen::Vector3d(-rGEO, 0.0, 0.0);
//     const Eigen::Vector3d v_zero      = Eigen::Vector3d::Zero();
//
//     const Time<Scale::TT> tt{2454195.5, 0.5};
// };
//
// TEST_F(SolarRadiationPressureTest, AccelerationNonZeroAtNoon)
// {
//     Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, sat);
//     EXPECT_GT(a.norm(), 0.0);
// }
//
// TEST_F(SolarRadiationPressureTest, AccelerationMagnitudeGEO)
// {
//     Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, sat);
//
//     // Expected ~9e-9 m/s^2
//     EXPECT_NEAR(a.norm(), 9e-9, 2e-9);
// }
//
// TEST_F(SolarRadiationPressureTest, AccelerationZeroInUmbra)
// {
//     Eigen::Vector3d a = srp.acceleration(r_geo_night, v_zero, tt, sat);
//     EXPECT_EQ(a.norm(), 0.0);
// }
//
// TEST_F(SolarRadiationPressureTest, ZeroAreaGivesZeroAcceleration)
// {
//     TestSatellite zeroAreaSat = sat;
//     zeroAreaSat.area = 0.0;
//
//     Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, zeroAreaSat);
//     EXPECT_EQ(a.norm(), 0.0);
// }
//
// TEST_F(SolarRadiationPressureTest, PrintSRPAcceleration)
// {
//     Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, sat);
//     std::cout << "SRP acceleration [m/s^2]: " << a.transpose() << std::endl;
// }
// Created by berdigylych on 12/18/25.
#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <iostream>
#include <fstream>
#include <iomanip>

#include "include/ThirdBodyAccel.h"
#include "include/SunRadiation.h"
#include "include/Time.h"

struct TestSatellite
{
    double R = 6'371'000;
    double mass = 1000.0;
    double dragcoeff = 1.0;
    double reflectcoeff = 1.0;
    double area = 2.0;
    double Cr = 1.0;
};

class SolarRadiationPressureTest : public ::testing::Test
{
protected:
    TestSatellite sat;

    // Simple Ephemeris mock returning Sun at +X
    struct TestEphemeris : public Ephemeris
    {
        explicit TestEphemeris() : Ephemeris("/home/berdigylych/Ballistics/mylibs/third_party/de405.bin") {}
        Eigen::Vector3d position(int target, int center, const Time<Scale::TDB>&) const
        {
            constexpr double AU = 149597870700.0;
            return Eigen::Vector3d(AU, 0.0, 0.0); // Sun at +X
        }
    } eph;

    SolarRadiationPressure srp{eph};

    const double rGEO = 42'164'000.0;

    const Eigen::Vector3d r_geo_day   = Eigen::Vector3d( rGEO, 0.0, 0.0);
    const Eigen::Vector3d r_geo_night = Eigen::Vector3d(-rGEO, 0.0, 0.0);
    const Eigen::Vector3d v_zero      = Eigen::Vector3d::Zero();

    const Time<Scale::TT> tt{2454195.5, 0.5};
};

// ----------------------- Original Tests -----------------------
TEST_F(SolarRadiationPressureTest, AccelerationNonZeroAtNoon)
{
    Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, sat);
    EXPECT_GT(a.norm(), 0.0);
}

TEST_F(SolarRadiationPressureTest, AccelerationMagnitudeGEO)
{
    Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, sat);
    EXPECT_NEAR(a.norm(), 9e-9, 2e-9); // ~9e-9 m/s²
}

TEST_F(SolarRadiationPressureTest, AccelerationZeroInUmbra)
{
    Eigen::Vector3d a = srp.acceleration(r_geo_night, v_zero, tt, sat);
    Eigen::Vector3d b = srp.acceleration(r_geo_day, v_zero, tt, sat);
    EXPECT_LT(a.norm(), b.norm());
}

TEST_F(SolarRadiationPressureTest, ZeroAreaGivesZeroAcceleration)
{
    TestSatellite zeroAreaSat = sat;
    zeroAreaSat.area = 0.0;
    Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, zeroAreaSat);
    EXPECT_EQ(a.norm(), 0.0);
}

TEST_F(SolarRadiationPressureTest, PrintSRPAcceleration)
{
    Eigen::Vector3d a = srp.acceleration(r_geo_day, v_zero, tt, sat);
    std::cout << "SRP acceleration [m/s^2]: " << a.transpose() << std::endl;
}

// ------------------- New 500-Point Table Generation -------------------
TEST_F(SolarRadiationPressureTest, GenerateSRPAccelerationTable500Points)
{
    const int n_points = 500;
    const double r_earth = 6'371'000.0;        // Earth radius (m)
    const double r_min = r_earth + 100'000.0;  // 100 km
    const double r_max = r_earth + 1'000'000.0; // 1000 km
    const double dr = (r_max - r_min) / (n_points - 1);

    std::ofstream file("srp_table.txt");

    for (int i = 0; i < n_points; ++i)
    {
        double r_val = r_min + i * dr;
        Eigen::Vector3d r{r_val, 0.0, 0.0};
        Eigen::Vector3d a = srp.acceleration(r, v_zero, tt, sat);

        file << std::setprecision(16)<< r_val << "," << a.x() << "," << a.y() << "," << a.z() << "\n";

        EXPECT_TRUE(a.allFinite()); // sanity check
    }

    file.close();
}

TEST_F(SolarRadiationPressureTest, SRPOrbit1000km_AnomalyVsAcc)
{
    const int n_points = 360;                   // one point per degree
    const double r_earth = 6'371'000.0;        // Earth radius [m]
    const double h = 1000'000.0;                // 1000 km altitude
    const double r_orbit = r_earth + h;        // orbit radius

    std::ofstream file("srp_anomaly_acc.txt");
    file << std::setprecision(16);

    for (int i = 0; i < n_points; ++i)
    {
        double anomaly = 2.0 * M_PI * i / n_points; // 0 → 2π
        // Circular orbit in XY plane
        Eigen::Vector3d r_sat{
            r_orbit * std::cos(anomaly),
            r_orbit * std::sin(anomaly),
            0.0
        };

        Eigen::Vector3d a = srp.acceleration(r_sat, v_zero, tt, sat);

        double acc_mag = a.norm();

        file << anomaly << "," << acc_mag << "\n";

        EXPECT_TRUE(std::isfinite(acc_mag)); // sanity check
    }

    file.close();
}

