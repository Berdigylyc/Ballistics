//
// Created by berdigylych on 12/16/25
//

#ifndef GRAVITYMODEL_H
#define GRAVITYMODEL_H

#include <GeographicLib/GravityModel.hpp>
#include "FrameConvertor.h"
#include "Time.h"

template<typename Container>
class GravityAccel
{
public:
    using Converter = FrameConvertor<Container>;

    GravityAccel(const GeographicLib::GravityModel& model,
                 const Converter& frameConvertor,
                 double xp, double yp,
                 double dxp, double dyp)
        : gravityModel_(model),
          frameConvertor_(frameConvertor),
          xp_(xp), yp_(yp),
          dxp_(dxp), dyp_(dyp)
    {}

    template<typename Sat>
    Eigen::Vector3d acceleration(const Eigen::Vector3d& r_gcrf,
                                 const Eigen::Vector3d& /*v*/,
                                 const Time<Scale::TT>& tt,
                                 const Sat& /*sat*/) const
    {
        const Eigen::Quaterniond q_itrf_gcrf = frameConvertor_.gcrf2itrf(xp_, yp_, dxp_, dyp_, tt);

        const Eigen::Vector3d r_itrf = q_itrf_gcrf * r_gcrf;

        double gx, gy, gz;
        gravityModel_.V(r_itrf.x(), r_itrf.y(), r_itrf.z(),gx, gy, gz);

        const Eigen::Vector3d g_itrf(gx, gy, gz);
        return q_itrf_gcrf.conjugate() * g_itrf;
    }

private:
    const GeographicLib::GravityModel& gravityModel_;
    const Converter& frameConvertor_;
    double xp_, yp_;
    double dxp_, dyp_;
};

#endif // GRAVITYMODEL_H
