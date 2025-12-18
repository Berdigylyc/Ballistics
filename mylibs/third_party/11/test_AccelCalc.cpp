//
// Created by berdigylych on 12/17/25.
//

#include <gtest/gtest.h>
#include <GeographicLib/GravityModel.hpp>
#include "include/AccelCalc.h"
#include "include/GravityModel.h"
#include "include/AirdragModel.h"
#include "include/FrameConvertor.h"
#include "include/TimeConverter.h"

using Interpolator = linear_interpolator<int, double>;
using Container    = DutContainer<Interpolator>;

class TotalForceTest : public ::testing::Test
{
public:
    static constexpr double eps = 1e-10;

    Container container;
    TimeConvertor<Container> timeConvertor;
    FrameConvertor<Container> frameConvertor;
    Time<Scale::TT> tt;

    struct Sat
    {
        double R = 6'371'000;
        double mass = 1000;
        double dragcoeff = 1;
        double area = 2;
    } sat;

    AirDrag<Sat> airdrag;
    GeographicLib::GravityModel gravityModel;
    GravityAccel<Container> gravity;
    Acceleration<GravityAccel<Container>, AirDrag<Sat>> totalAccel;

    TotalForceTest()
        : timeConvertor(container),
          frameConvertor(timeConvertor),
          tt(2454195.5, 0.500754444444444),
          airdrag(sat),
          gravityModel("egm2008",
                       "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity", 64, 64),
          gravity(gravityModel, frameConvertor,0,0,0,0),
          totalAccel(gravity, airdrag)
    {}
};


TEST_F(TotalForceTest, GravityAndDragSum)
{

    Eigen::Vector3d r{7000e3, 0.0, 0.0};
    Eigen::Vector3d v{0.0, 0.0, 0.0};

    Eigen::Vector3d a_total = totalAccel.acceleration(r, v, tt, sat);
    EXPECT_LT(a_total.x(), 0.0);
    EXPECT_GT(a_total.norm(), 0.0);
    Eigen::Vector3d a_gravity_only = gravity.acceleration(r, v, tt, sat);
    EXPECT_NEAR(a_total.norm(), a_gravity_only.norm(), eps);
}

TEST_F(TotalForceTest, DragContributes)
{
    Eigen::Vector3d r{7000e3, 0.0, 0.0};
    Eigen::Vector3d v{7500.0, 0.0, 0.0};

    Eigen::Vector3d a_total = totalAccel.acceleration(r, v, tt, sat);
    EXPECT_LT(a_total.x(), 0.0);

    EXPECT_LT(a_total.x(), 0.0); // combination of gravity + drag

    Eigen::Vector3d a_gravity_only = gravity.acceleration(r, v, tt, sat);
    EXPECT_GT(a_total.norm(), a_gravity_only.norm());
}

