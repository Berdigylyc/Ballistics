//
// Created by berdigylych on 10/9/25.
//


#include "include/TimeConverter.h"
#include "include/DutContainer.h"
#include <gtest/gtest.h>


namespace testTimes {
}



class ConverterTest : public testing::Test {
public:

    using Interpolator = linear_interpolator<int, double>;
    using Container = DutContainer<Interpolator>;

    const Time<Scale::UTC> utcTime{2459215, 0.899199259166127};
    const Time<Scale::TAI> taiTime{2459215, 0.899627499906868};
    const Time<Scale::UT1> ut1Time{2459215, 0.899197231865367};
    const Time<Scale::TT>  ttTime{2459215, 0.899999999906868};
    const Time<Scale::TDB>  tdbTime{2459215, 0.89999999923088};
    // static constexpr auto epsilon = std::numeric_limits<double>::epsilon() * 2459215;
    static constexpr auto epsilon = std::numeric_limits<double>::epsilon() * 24592150;

    std::unique_ptr<TimeConvertor<Container>> convertor_ptr;

    void SetUp() override
    {
        const auto c = Container();
        convertor_ptr = std::make_unique<TimeConvertor<Container>>(c);
    }

};
/******************** UTC to _********************/
TEST_F(ConverterTest, UTC2TAI) {

    auto from = utcTime;
    auto to = taiTime;
    auto result = convertor_ptr->convert<Scale::TAI>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, UTC2UT1) {
    auto from = utcTime;
    auto to = ut1Time;
    auto result = convertor_ptr->convert<Scale::UT1>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, UTC2TT) {
    auto from = utcTime;
    auto to = ttTime;
    auto result = convertor_ptr->convert<Scale::TT>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, UTC2TDB) {
    auto from = utcTime;
    auto to = tdbTime;
    auto result = convertor_ptr->convert<Scale::TDB>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
/****************** TAI to _ ********************/
TEST_F(ConverterTest, TAI2UTC) {
    auto from = taiTime;
    auto to = utcTime;
    auto result = convertor_ptr->convert<Scale::UTC>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TAI2UT1) {
    auto from = taiTime;
    auto to = ut1Time;
    auto result = convertor_ptr->convert<Scale::UT1>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);

    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TAI2TT) {
    auto from = taiTime;
    auto to = ttTime;
    auto result = convertor_ptr->convert<Scale::TT>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TAI2TDB) {
    auto from = taiTime;
    auto to = tdbTime;
    auto result = convertor_ptr->convert<Scale::TDB>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
/******************* UT1 to _ ****************/
TEST_F(ConverterTest, UT12UTC) {
    auto from = ut1Time;
    auto to = utcTime;
    auto result = convertor_ptr->convert<Scale::UTC>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, UT12TAI) {
    auto from = ut1Time;
    auto to = taiTime;
    auto result = convertor_ptr->convert<Scale::TAI>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, UT12TT) {
    auto from = ut1Time;
    auto to = ttTime;
    auto result = convertor_ptr->convert<Scale::TT>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, UT12TDB) {
    auto from = ut1Time;
    auto to = tdbTime;
    auto result = convertor_ptr->convert<Scale::TDB>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
/****************** TT to _******************/
TEST_F(ConverterTest, TT2UTC) {
    auto from = ttTime;
    auto to = utcTime;
    auto result = convertor_ptr->convert<Scale::UTC>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TT2TAI) {
    auto from = ttTime;
    auto to = taiTime;
    auto result = convertor_ptr->convert<Scale::TAI>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TT2UT1) {
    auto from = ttTime;
    auto to = ut1Time;
    auto result = convertor_ptr->convert<Scale::UT1>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);

}
TEST_F(ConverterTest, TT2TDB) {
    auto from = ttTime;
    auto to = tdbTime;
    auto result = convertor_ptr->convert<Scale::TDB>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
/************ TDB to _ *********************/
TEST_F(ConverterTest, TDB2UTC) {
    auto from = tdbTime;
    auto to = utcTime;
    auto result = convertor_ptr->convert<Scale::UTC>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TDB2TAI) {
    auto from = tdbTime;
    auto to = taiTime;
    auto result = convertor_ptr->convert<Scale::TAI>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TDB2UT1) {
    auto from = tdbTime;
    auto to = ut1Time;
    auto result = convertor_ptr->convert<Scale::UT1>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
TEST_F(ConverterTest, TDB2TT) {
    auto from = tdbTime;
    auto to = ttTime;
    auto result = convertor_ptr->convert<Scale::TT>(from);
    EXPECT_NEAR(result.jd_int(), to.jd_int(), epsilon);
    EXPECT_NEAR(result.jd_frac(), to.jd_frac(), epsilon);
}
// TEST_F(ConverterTest, CycleTDBTT) {
//     auto from = tdbTime;
//     auto result = convertor_ptr->convert<Scale::TT>(from);
//     auto final = convertor_ptr->convert<Scale::TDB>(result);
//     EXPECT_NEAR(final.jd_int(), from.jd_int(), epsilon);
//     EXPECT_NEAR(final.jd_frac(), from.jd_frac(), epsilon);
// }
// TEST_F(ConverterTest, CycleUTCUT1) {
//     auto from = utcTime;
//     auto result = convertor_ptr->convert<Scale::UT1>(from);
//     auto final = convertor_ptr->convert<Scale::UTC>(result);
//     EXPECT_NEAR(final.jd_int(), from.jd_int(), epsilon);
//     EXPECT_NEAR(final.jd_frac(), from.jd_frac(), epsilon);
// }