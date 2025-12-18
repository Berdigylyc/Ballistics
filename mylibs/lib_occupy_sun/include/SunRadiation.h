#ifndef SOLAR_RADIATION_PRESSURE_H
#define SOLAR_RADIATION_PRESSURE_H

#include <Eigen/Dense>
#include <cmath>
#include <stdexcept>
#include "Time.h"
#include "ThirdBodyAccel.h" // for Ephemeris class

class SolarRadiationPressure
{
public:
    explicit SolarRadiationPressure(const Ephemeris& ephemeris,
                                    double AU  = 149597870700.0,
                                    double TSI = 1361.0)
        : ephemeris_(ephemeris),
          AU_(AU),
          TSI_(TSI)
    {}

    template<typename Sat>
    Eigen::Vector3d acceleration(const Eigen::Vector3d& r,
                                 const Eigen::Vector3d& /*v*/,
                                 const Time<Scale::TT>& tt,
                                 const Sat& sat) const
    {
        // Convert TT -> TDB
        using Interpolator = linear_interpolator<int, double>;
        using Container = DutContainer<Interpolator>;
        Container cont;                     // create the container
        TimeConvertor<Container> timeConv{cont};   // use the container
        Time<Scale::TDB> tdb = timeConv.convert<Scale::TDB>(tt);  // now call convert

        // Sun position from ephemeris (hardcoded IDs)
        constexpr int SUN_ID   = 11;
        constexpr int EARTH_ID = 3;
        const Eigen::Vector3d rSun = ephemeris_.position(SUN_ID, EARTH_ID, tdb);

        // Sun -> satellite vector
        const Eigen::Vector3d rs = r - rSun;
        const double rs_norm = rs.norm();
        if (rs_norm == 0.0)
            return Eigen::Vector3d::Zero();

        // Earth umbra
        if (inUmbra(r, rSun))
            return Eigen::Vector3d::Zero();

        // Photon propagation direction
        const Eigen::Vector3d n = rs / rs_norm;

        // Solar flux
        const double j0 = TSI_ * (AU_ * AU_) / (rs_norm * rs_norm);

        // SRP acceleration
        constexpr double c = 299792458.0;
        return j0 * sat.Cr * sat.area / (c * sat.mass) * n;
    }

private:
    // Conical shadow model
    static bool inUmbra(const Eigen::Vector3d& r,
                        const Eigen::Vector3d& rSun)
    {
        constexpr double R_E = 6378136.3; // Earth radius [m]

        const Eigen::Vector3d s = -rSun;
        const Eigen::Vector3d x = r - rSun;

        const double s_norm = s.norm();
        const double x_norm = x.norm();
        if (s_norm == 0.0 || x_norm == 0.0)
            return false;

        const double cosTheta = s.dot(x) / (s_norm * x_norm);
        const double theta = std::acos(std::clamp(cosTheta, -1.0, 1.0));
        const double theta0 = std::atan(R_E / s_norm);

        return (theta <= theta0 &&
                x_norm > std::sqrt(s_norm * s_norm - R_E * R_E));
    }

private:
    const Ephemeris& ephemeris_;
    double AU_;
    double TSI_;
};

#endif // SOLAR_RADIATION_PRESSURE_H
