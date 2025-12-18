// #ifndef THIRD_BODY_GRAVITY_H
// #define THIRD_BODY_GRAVITY_H
//
// #include <Eigen/Dense>
// #include <calceph/calceph.h>
// #include <cmath>
// #include "include/TimeConverter.h"
//
// namespace astro
// {
//     constexpr double MU_SUN  = 1.32712440018e20;
//     constexpr double MU_MOON = 4.9048695e12;
//
//     constexpr int EARTH_ID = 3;
//     constexpr int SUN_ID   = 11;  // update if needed
//     constexpr int MOON_ID  = 10;  // update if needed
// }
//
// // ------------------- Ephemeris Class -------------------
// class Ephemeris
// {
// public:
//     explicit Ephemeris(const char* path) {
//         // ASCII CALCEPH: opens globally, ignore return
//         calceph_sopen(path);
//     }
//
//     Eigen::Vector3d position(int target, int center, const Time<Scale::TDB>& t) const
//     {
//         double pv[6];
//         calceph_scompute(t.jd_int(), t.jd_frac(), target, center, pv);
//         return {pv[0], pv[1], pv[2]};
//     }
// };
//
// // ------------------- ThirdBodyGravity Class -------------------
// template<int BODY_ID, double MU>
// class ThirdBodyGravity
// {
// public:
//     explicit ThirdBodyGravity(const Ephemeris& eph) : eph_(eph) {}
//
//     template<typename Sat>
//     Eigen::Vector3d acceleration(const Eigen::Vector3d& r,
//                                  const Eigen::Vector3d& /*v*/,
//                                  const Time<Scale::TT>& tt,
//                                  const Sat& /*sat*/) const
//     {
//         // --- convert TT → TDB ---
//         DutContainer<linear_interpolator<int,double>> dummy_dut; // dummy container for converter
//         TimeConvertor<DutContainer<linear_interpolator<int,double>>> converter(dummy_dut);
//         Time<Scale::TDB> tdb = converter.convert<Scale::TDB>(tt);
//
//         // --- get body position from ephemeris ---
//         Eigen::Vector3d r_body = eph_.position(BODY_ID, astro::EARTH_ID, tdb);
//         Eigen::Vector3d dr = r_body - r;
//
//         double r3  = std::pow(dr.norm(), 3);
//         double rb3 = std::pow(r_body.norm(), 3);
//
//         return MU * (dr / r3 - r_body / rb3);
//     }
//
// private:
//     const Ephemeris& eph_;
// };
//
// #endif // THIRD_BODY_GRAVITY_H
#ifndef THIRD_BODY_GRAVITY_H
#define THIRD_BODY_GRAVITY_H

#include <Eigen/Dense>
#include <calceph/calceph.h>
#include <cmath>
#include "include/TimeConverter.h"

namespace astro
{
    // Standard gravitational parameters (SI)
    constexpr double MU_SUN  = 1.32712440018e20;  // m^3/s^2
    constexpr double MU_MOON = 4.9048695e12;      // m^3/s^2

    // DE405 / NAIF IDs
    constexpr int EARTH_ID = 3;
    constexpr int SUN_ID   = 11;
    constexpr int MOON_ID  = 10;

    constexpr double AU = 1.495978707e11; // meters
}

// ------------------- Ephemeris Class -------------------
class Ephemeris
{
public:
    explicit Ephemeris(const char* path) {
        // Open ephemeris (ASCII CALCEPH)
        calceph_sopen(path);
    }

    Eigen::Vector3d position(int target, int center, const Time<Scale::TDB>& t) const
    {
        double pv[6];
        calceph_scompute(t.jd_int(), t.jd_frac(), target, center, pv);

        // Convert positions from AU → meters, velocities from AU/day → m/s
        Eigen::Vector3d r_m;
        r_m[0] = pv[0] * astro::AU;
        r_m[1] = pv[1] * astro::AU;
        r_m[2] = pv[2] * astro::AU;
        return r_m;
    }
};

// ------------------- ThirdBodyGravity Class -------------------
template<int BODY_ID, double MU>
class ThirdBodyGravity
{
public:
    explicit ThirdBodyGravity(const Ephemeris& eph) : eph_(eph) {}

    template<typename Sat>
    Eigen::Vector3d acceleration(const Eigen::Vector3d& r,
                                 const Eigen::Vector3d& /*v*/,
                                 const Time<Scale::TT>& tt,
                                 const Sat& /*sat*/) const
    {
        // --- convert TT → TDB (minimal: dummy DUT1 table for now) ---
        DutContainer<linear_interpolator<int,double>> dummy_dut;
        TimeConvertor<DutContainer<linear_interpolator<int,double>>> converter(dummy_dut);
        Time<Scale::TDB> tdb = converter.convert<Scale::TDB>(tt);

        // --- get body position relative to Earth in meters ---
        Eigen::Vector3d r_body = eph_.position(BODY_ID, astro::EARTH_ID, tdb);
        Eigen::Vector3d dr = r_body - r;

        double r3  = std::pow(dr.norm(), 3);
        double rb3 = std::pow(r_body.norm(), 3);

        // --- third-body perturbation formula ---
        return MU * (dr / r3 - r_body / rb3);
    }

private:
    const Ephemeris& eph_;
};

#endif // THIRD_BODY_GRAVITY_H
