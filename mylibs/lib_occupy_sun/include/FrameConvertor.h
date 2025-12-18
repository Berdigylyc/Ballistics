#ifndef FRAMECONVERTOR_H
#define FRAMECONVERTOR_H

#include <sofa/sofa.h>
#include <Eigen/Eigen>
#include "TimeConverter.h"

template<typename Container>
class FrameConvertor
{
public:
    explicit FrameConvertor(TimeConvertor<Container>& timeConvertor)
        : timeConvertor_{timeConvertor}{}

    Eigen::Quaterniond gcrf2cirf(const Time<Scale::TT>& tt) const
    {
        double x{}, y{};
        double temp[3][3]{};

        iauXy06(tt.jd_int(), tt.jd_frac(), &x, &y);
        const double s = iauS06(tt.jd_int(), tt.jd_frac(), x, y);
        iauC2ixys(x, y, s, temp);

        return quaternion(temp);
    }

    Eigen::Quaterniond cirf2tirf(const Time<Scale::TT>& tt) const
    {
        const auto ut1 = timeConvertor_.template convert<Scale::UT1>(tt);
        const double era = iauEra00(ut1.jd_int(), ut1.jd_frac());

        double temp[3][3] = {
            {1, 0, 0},
            {0, 1, 0},
            {0, 0, 1}
        };

        iauRz(era, temp);
        return quaternion(temp);
    }

    Eigen::Quaterniond pom00(double xp, double yp,
                             double dxp, double dyp,
                             const Time<Scale::TT>& tt) const
    {
        double temp[3][3]{};
        const double sp = iauSp00(tt.jd_int(), tt.jd_frac());

        iauPom00(xp + dxp, yp + dyp, sp, temp);
        return quaternion(temp);
    }

    Eigen::Quaterniond gcrf2itrf(double xp, double yp,
                                 double dxp, double dyp,
                                 const Time<Scale::TT>& tt) const
    {
        const auto q_c2i = gcrf2cirf(tt);
        const auto q_era = cirf2tirf(tt);
        const auto q_pm  = pom00(xp, yp, dxp, dyp, tt);

        Eigen::Quaterniond q = q_pm * q_era * q_c2i;
        q.normalize();
        return q;
    }

private:
    static Eigen::Quaterniond quaternion(const double m[3][3])
    {
        Eigen::Matrix3d R;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                R(i, j) = m[i][j];

        Eigen::Quaterniond q(R);
        q.normalize();
        return q;
    }
    TimeConvertor<Container>& timeConvertor_;
};

#endif
