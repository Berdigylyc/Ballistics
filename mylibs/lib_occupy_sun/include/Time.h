#pragma once
#include <sofa/sofa.h>
#include <cmath>

enum class Scale { UTC, UT1, TAI, TT, TDB };

template <Scale ScaleValue>
class Time
{
    double jd_int_;
    double jd_frac_;

public:
    explicit Time(const double int_part = 0.0, const double frac_part = 0.0) noexcept
    {
        const double tmp_frac = int_part - static_cast<int>(int_part) + frac_part;
        jd_frac_ = tmp_frac - static_cast<int>(tmp_frac);
        jd_int_  = static_cast<int>(int_part) + static_cast<int>(tmp_frac);
        if (jd_frac_ < 0.0) { jd_frac_ += 1.0; jd_int_ -= 1.0; }

    }

    [[nodiscard]] double jd_int() const noexcept { return jd_int_; }
    [[nodiscard]] double jd_frac() const noexcept { return jd_frac_; }
    [[nodiscard]] double jd_int_plus_frac() const noexcept { return jd_int_ + jd_frac_; }

    static Time fromMJD(double mjd_int, double mjd_frac) noexcept;
    static Time fromCalendar(const char* scale, int iy, int im, int id, int ihr, int imn, double sec, double* d1,
                             double* d2) noexcept;
    static Time fromJdParts(double intpart, double fracpart) noexcept;

    auto operator<=>(const Time& other) const noexcept = default;
};

template <Scale S>
Time<S> Time<S>::fromJdParts(double intpart, double fracpart) noexcept
{
    return Time<S>(intpart, fracpart);
}

template <Scale S>
double operator-(const Time<S>& first, const Time<S>& second) noexcept
{
    double days = (first.jd_int() + first.jd_frac()) - (second.jd_int() + second.jd_frac());
    return days * 86400.0;
}

template <Scale S>
Time<S> operator-(const Time<S>& time, double seconds) noexcept
{
    return Time<S>{time.jd_int(), time.jd_frac() - seconds / 86400};
}

template <Scale S>
Time<S> operator+(const Time<S>& time, double seconds) noexcept
{
    return Time<S>{time.jd_int(), time.jd_frac() + seconds / 86400};
}

template <Scale S>
Time<S> Time<S>::fromMJD(double mjd_int, double mjd_frac) noexcept
{
    return Time<S>{(mjd_int + 2400000), mjd_frac + 0.5};
}


template <Scale S>
Time<S> Time<S>::fromCalendar(const char* scale, int iy, int im, int id, int ihr, int imn, double sec, double* d1,double* d2) noexcept
{
    double jd1 = 0, jd2 = 0;
    int s1 = iauDtf2d(scale, iy, im, id, ihr, imn, sec, &jd1, &jd2);
    return Time<S>(jd1, jd2);
}


