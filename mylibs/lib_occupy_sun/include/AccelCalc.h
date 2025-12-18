#ifndef FORCE_CALCULATOR_H
#define FORCE_CALCULATOR_H

#include <tuple>
#include <Eigen/Dense>
#include "Time.h"

template<typename ... Ts>
class Acceleration
{
    std::tuple<Ts ...> sources_;

public:
    explicit Acceleration(const Ts& ... sources)
        : sources_(sources ...) {}

    template<typename Sat>
    Eigen::Vector3d acceleration(const Eigen::Vector3d& r,
                                 const Eigen::Vector3d& v,
                                 const Time<Scale::TT>& tt,
                                 const Sat& s) const
    {
        return std::apply([&](const Ts& ... ts)
        {
            Eigen::Vector3d result{0.0, 0.0, 0.0};
            ((result += ts.acceleration(r, v, tt, s)), ...);
            return result;
        }, sources_);
    }
};

#endif // FORCE_CALCULATOR_H
