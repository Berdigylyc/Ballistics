//
// Created by berdigylych on 11/13/25
//

#include <gtest/gtest.h>
#include <Eigen/Eigen>
#include "include/FrameConvertor.h"
#include "include/TimeConverter.h"
#include "sofa/sofam.h"

using Interpolator = linear_interpolator<int, double>;
using Container    = DutContainer<Interpolator>;

class TransformationTest : public ::testing::Test
{
protected:
    Container container;
    TimeConvertor<Container> timeConvertor{container};
    FrameConvertor<Container> frameConvertor{timeConvertor};

    const Time<Scale::TT> ttTime{2454195.5, 0.500754444444444};
    static constexpr double epsilon = 1e-5;
};

TEST_F(TransformationTest, GCRF2CIRF)
{
    const auto q = frameConvertor.gcrf2cirf(ttTime);

    Eigen::Matrix3d ref{
        {+0.999999746339445, -0.000000005138822, -0.000712264730072},
        {-0.000000026475227, +0.999999999014975, -0.000044385242827},
        {+0.000712264729599, +0.000044385250426, +0.999999745354420}
    };

    Eigen::Quaterniond rq(ref);
    rq.normalize();

    EXPECT_NEAR(q.x(), rq.x(), epsilon);
    EXPECT_NEAR(q.y(), rq.y(), epsilon);
    EXPECT_NEAR(q.z(), rq.z(), epsilon);
    EXPECT_NEAR(q.w(), rq.w(), epsilon);
}

TEST_F(TransformationTest, CIRF2TIRF)
{
    const auto q =
        frameConvertor.cirf2tirf(ttTime) *
        frameConvertor.gcrf2cirf(ttTime);

    Eigen::Matrix3d ref{
        {+0.973104317573127, +0.230363826247709, -0.000703332818845},
        {-0.230363798804182, +0.973104570735574, +0.000120888549586},
        {+0.000712264729599, +0.000044385250426, +0.999999745354420}
    };

    Eigen::Quaterniond rq(ref);
    rq.normalize();

    EXPECT_NEAR(q.x(), rq.x(), epsilon);
    EXPECT_NEAR(q.y(), rq.y(), epsilon);
    EXPECT_NEAR(q.z(), rq.z(), epsilon);
    EXPECT_NEAR(q.w(), rq.w(), epsilon);
}

TEST_F(TransformationTest, GCRF2ITRF)
{
    const double xp = 0.0349282 * DAS2R;
    const double yp = 0.4833163 * DAS2R;

    const auto q = frameConvertor.gcrf2itrf(xp, yp, 0.0, 0.0, ttTime);

    Eigen::Matrix3d ref{
        {+0.973104317697535, +0.230363826239128, -0.000703163482198},
        {-0.230363800456037, +0.973104570632801, +0.000118545366625},
        {+0.000711560162668, +0.000046626403995, +0.999999745754024}
    };

    Eigen::Quaterniond rq(ref);
    rq.normalize();

    EXPECT_NEAR(q.x(), rq.x(), epsilon);
    EXPECT_NEAR(q.y(), rq.y(), epsilon);
    EXPECT_NEAR(q.z(), rq.z(), epsilon);
    EXPECT_NEAR(q.w(), rq.w(), epsilon);
}
