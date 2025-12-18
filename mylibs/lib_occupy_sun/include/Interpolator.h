// Interpolator.h
#ifndef INTERPOLATOR_H
#define INTERPOLATOR_H

#include <vector>
#include <algorithm>
#include <cmath>
#include <stdexcept>

template<class T1, class T2>
class linear_interpolator
{
    std::vector<T1> data_x;
    std::vector<T2> data_y;

public:
    linear_interpolator() = default;

    linear_interpolator(const std::vector<T1>& a, const std::vector<T2>& b)
        : data_x(a), data_y(b){}

    void set_points(const std::vector<T1>& a, const std::vector<T2>& b)
    {
        data_x = a;
        data_y = b;
    }

    double interpolate(double x) const
    {
        if (data_x.size() < 2)
            throw std::runtime_error("linear_interpolator::interpolate: not enough points");

        // If outside range, return endpoint (clamp)
        if (x <= static_cast<double>(data_x.front()))
            return static_cast<double>(data_y.front());
        if (x >= static_cast<double>(data_x.back()))
            return static_cast<double>(data_y.back());

        // find first element >= x
        auto it = std::lower_bound(data_x.begin(), data_x.end(), static_cast<T1>(x));
        std::size_t idx1 = static_cast<std::size_t>(std::distance(data_x.begin(), it));
        std::size_t idx0 = idx1 - 1;

        double x0 = static_cast<double>(data_x[idx0]);
        double x1 = static_cast<double>(data_x[idx1]);
        double y0 = static_cast<double>(data_y[idx0]);
        double y1 = static_cast<double>(data_y[idx1]);

        double t = (x - x0) / (x1 - x0);
        return std::lerp(y0, y1, t);
    }
};

#endif // INTERPOLATOR_H




