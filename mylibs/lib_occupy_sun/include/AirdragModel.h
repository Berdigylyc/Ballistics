// atmosphere.h
#ifndef ATMOSPHERE_H
#define ATMOSPHERE_H

#include <array>
#include <cmath>
#include <stdexcept>
#include <Eigen/Dense>
#include "Time.h"
#include "/home/berdigylych/Ballistics/mylibs/third_party/GOST4401_81Raw.hpp"

inline double density(const double H)
{
    const auto& height = GOST4401_81Raw::height;
    const auto& dens   = GOST4401_81Raw::density;
    constexpr int N     = GOST4401_81Raw::N;

    if (H < height[0] || H > height[N - 1])
        throw std::runtime_error("Height out of range (80 km – 1200 km)");

    for (int i = 0; i < N - 1; ++i)
    {
        if (H >= height[i] && H <= height[i + 1])
        {
            double t = (H - height[i]) / (height[i + 1] - height[i]);
            return std::lerp(dens[i], dens[i + 1], t);
        }
    }

    return dens[N - 1];
}

template<typename SatT>
class AirDrag
{
public:
    explicit AirDrag(const SatT& satellite)
        : mass_(satellite.mass),
          area_(satellite.area),
          dragcoeff_(satellite.dragcoeff),
          EarthRadius_(satellite.R)
    {
        if (mass_ < 0 || area_ < 0 || dragcoeff_ < 0)
            throw std::invalid_argument("Satellite parameters must be non-negative");
    }

    Eigen::Vector3d acceleration(const Eigen::Vector3d& r,
                                 const Eigen::Vector3d& v,
                                 const Time<Scale::TT>& /*tt*/,
                                 const SatT& /*sat*/) const
    {
        const double speed = v.norm();
        if (speed == 0.0) return Eigen::Vector3d::Zero();

        const double h = r.norm() - EarthRadius_;
        const double rho = density(h);

        const double factor = -0.5 * rho * dragcoeff_ * area_ / mass_;
        return factor * speed * v;
    }

private:
    double mass_{0};
    double area_{0};
    double dragcoeff_{0};
    double EarthRadius_{6'371'000};
};

#endif // ATMOSPHERE_H
