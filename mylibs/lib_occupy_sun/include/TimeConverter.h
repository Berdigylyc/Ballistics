#pragma once
#include "Time.h"
#include "DutContainer.h"
#include <cmath>
#include "Interpolator.h"


using linear_dut = DutContainer<linear_interpolator<double,double>> ;

// ============================================================================================================
// helper functions for TDB <-> TT
inline Time<Scale::TT> tdb_to_tt(const Time<Scale::TDB>& t) noexcept
{
    double temp_int = t.jd_int();
    double temp_frac = t.jd_frac();

    for (int i = 0; i < 1; ++i)
    {
        const double g     = 6.24 + 0.017202 * (temp_int - 2451545.0 +  temp_frac );
        const double delta = 0.001657 * std::sin(g);
        temp_int           = temp_int - static_cast<int>(delta/86400.0);
        temp_frac          = temp_frac - (delta/86400.0 - static_cast<int>(delta/86400.0));
    }

    return Time<Scale::TT>(temp_int, temp_frac);
}

inline Time<Scale::TDB> tt_to_tdb(const Time<Scale::TT>& t) noexcept
{
    const double g     = 6.24 + 0.017202 * (t.jd_int() - 2451545.0 +  t.jd_frac() );
    const double delta = 0.001657 * std::sin(g);
    double temp_int    = t.jd_int() + static_cast<int>(delta/86400.0);
    double temp_frac   = t.jd_frac() + (delta/86400.0 - static_cast<int>(delta/86400.0));

    return Time<Scale::TDB>(temp_int, temp_frac);
}

// ============================================================================================================
// TimeConvertor

template<typename Container>
class TimeConvertor
{
Container dut;

public:
    explicit TimeConvertor(const Container& container): dut(container){}

    // 1) Конвертация без DUT
    template <Scale To, Scale From>
    Time<To> convert(const Time<From>& t) const noexcept
    {
        // identity
        if constexpr (To == From)
        {
            return Time<To>(t.jd_int(), t.jd_frac());
        }

        // FROM UTC

        else if constexpr (From == Scale::UTC && To == Scale::TAI)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }
        else if constexpr (From == Scale::UTC && To == Scale::TT)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(tai1, tai2, &tt1, &tt2);
            return Time<Scale::TT>(tt1, tt2);
        }
        else if constexpr (From == Scale::UTC && To == Scale::TDB)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(tai1, tai2, &tt1, &tt2);
            return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
        }

        // FROM TAI
        else if constexpr (From == Scale::TAI && To == Scale::UTC)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(t.jd_int(), t.jd_frac(), &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }
        else if constexpr (From == Scale::TAI && To == Scale::TT)
        {
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(t.jd_int(), t.jd_frac(), &tt1, &tt2);
            return Time<Scale::TT>(tt1, tt2);
        }

        else if constexpr (From == Scale::TAI && To == Scale::TDB)
        {
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(t.jd_int(), t.jd_frac(), &tt1, &tt2);
            return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
        }

        // FROM TT
        else if constexpr (From == Scale::TT && To == Scale::TAI)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }
        else if constexpr (From == Scale::TT && To == Scale::TDB)
        {
            return tt_to_tdb(Time<Scale::TT>(t.jd_int(), t.jd_frac()));
        }
        else if constexpr (From == Scale::TT && To == Scale::UTC)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(tai1, tai2, &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }

        // FROM TDB
        else if constexpr (From == Scale::TDB && To == Scale::TT)
        {
            return tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
        }
        else if constexpr (From == Scale::TDB && To == Scale::UTC)
        {
            const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(tai1, tai2, &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }
        else if constexpr (From == Scale::TDB && To == Scale::TAI)
        {
            const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }

         // identity
        if constexpr (To == From)
        {
            return Time<To>(t.jd_int(), t.jd_frac());
        }

        // FROM UTC
        else if constexpr (From == Scale::UTC && To == Scale::UT1)
        {
            double ut1_1 = 0.0, ut1_2 = 0.0;
            iauUtcut1(t.jd_int(), t.jd_frac(),
                      dut.get_dut(t),
                      &ut1_1, &ut1_2);
            return Time<Scale::UT1>(ut1_1, ut1_2);
        }
        else if constexpr (From == Scale::UTC && To == Scale::TAI)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }
        else if constexpr (From == Scale::UTC && To == Scale::TT)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(tai1, tai2, &tt1, &tt2);
            return Time<Scale::TT>(tt1, tt2);
        }
        else if constexpr (From == Scale::UTC && To == Scale::TDB)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(tai1, tai2, &tt1, &tt2);
            return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
        }

        // FROM UT1
        else if constexpr (From == Scale::UT1 && To == Scale::UTC)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauUt1utc(t.jd_int(), t.jd_frac(),
                      dut.get_dut(Time<Scale::UTC>(utc1, utc2) ),
                      &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }
        else if constexpr (From == Scale::UT1 && To == Scale::TAI)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauUt1utc(t.jd_int(), t.jd_frac(),
                      dut.get_dut(Time<Scale::UTC>(utc1, utc2) ),
                      &utc1, &utc2);
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(utc1, utc2, &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }
        else if constexpr (From == Scale::UT1 && To == Scale::TT)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauUt1utc(t.jd_int(), t.jd_frac(),
                      dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
                      &utc1, &utc2);
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(utc1, utc2, &tai1, &tai2);
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(tai1, tai2, &tt1, &tt2);
            return Time<Scale::TT>(tt1, tt2);
        }
        else if constexpr (From == Scale::UT1 && To == Scale::TDB)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauUt1utc(t.jd_int(), t.jd_frac(),
                      dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
                      &utc1, &utc2);
            double tai1 = 0.0, tai2 = 0.0;
            iauUtctai(utc1, utc2, &tai1, &tai2);
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(tai1, tai2, &tt1, &tt2);
            return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
        }

        // FROM TAI
        else if constexpr (From == Scale::TAI && To == Scale::UTC)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(t.jd_int(), t.jd_frac(), &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }
        else if constexpr (From == Scale::TAI && To == Scale::TT)
        {
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(t.jd_int(), t.jd_frac(), &tt1, &tt2);
            return Time<Scale::TT>(tt1, tt2);
        }
        else if constexpr (From == Scale::TAI && To == Scale::UT1)
        {
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(t.jd_int(), t.jd_frac(), &utc1, &utc2);
            double ut1_1 = 0.0, ut1_2 = 0.0;
            iauUtcut1(utc1, utc2,
                      dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
                      &ut1_1, &ut1_2);
            return Time<Scale::UT1>(ut1_1, ut1_2);
        }
        else if constexpr (From == Scale::TAI && To == Scale::TDB)
        {
            double tt1 = 0.0, tt2 = 0.0;
            iauTaitt(t.jd_int(), t.jd_frac(), &tt1, &tt2);
            return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
        }

        // FROM TT
        else if constexpr (From == Scale::TT && To == Scale::TAI)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }
        else if constexpr (From == Scale::TT && To == Scale::TDB)
        {
            return tt_to_tdb(Time<Scale::TT>(t.jd_int(), t.jd_frac()));
        }
        else if constexpr (From == Scale::TT && To == Scale::UTC)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(tai1, tai2, &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }
        else if constexpr (From == Scale::TT && To == Scale::UT1)
        {
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(tai1, tai2, &utc1, &utc2);
            double ut1_1 = 0.0, ut1_2 = 0.0;
            iauUtcut1(utc1, utc2,
                      dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
                      &ut1_1, &ut1_2);
            return Time<Scale::UT1>(ut1_1, ut1_2);
        }

        // FROM TDB
        else if constexpr (From == Scale::TDB && To == Scale::TT)
        {
            return tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
        }
        else if constexpr (From == Scale::TDB && To == Scale::UTC)
        {
            const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(tai1, tai2, &utc1, &utc2);
            return Time<Scale::UTC>(utc1, utc2);
        }
        else if constexpr (From == Scale::TDB && To == Scale::TAI)
        {
            const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
            return Time<Scale::TAI>(tai1, tai2);
        }
        else if constexpr (From == Scale::TDB && To == Scale::UT1)
        {
            const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
            double tai1 = 0.0, tai2 = 0.0;
            iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
            double utc1 = 0.0, utc2 = 0.0;
            iauTaiutc(tai1, tai2, &utc1, &utc2);
            double ut1_1 = 0.0, ut1_2 = 0.0;
            iauUtcut1(utc1, utc2,
                      dut.get_dut(Time<Scale::UTC>(utc1, utc2)),
                      &ut1_1, &ut1_2);
            return Time<Scale::UT1>(ut1_1, ut1_2);
        }

        else
        {
            // static_assert()
            return Time<To>(0.0, 0.0);
        }

        // else
        // {
        //     return Time<To>(0.0, 0.0);
        // }


    }

    // template <Scale To, Scale From>
    // Time<To> convert(const Time<From>& t) const noexcept
    // {
    //     // identity
    //     if constexpr (To == From)
    //     {
    //         return Time<To>(t.jd_int(), t.jd_frac());
    //     }
    //
    //     // FROM UTC
    //     else if constexpr (From == Scale::UTC && To == Scale::UT1)
    //     {
    //         double ut1_1 = 0.0, ut1_2 = 0.0;
    //         iauUtcut1(t.jd_int(), t.jd_frac(),
    //                   dut.get_dut(t),
    //                   &ut1_1, &ut1_2);
    //         return Time<Scale::UT1>(ut1_1, ut1_2);
    //     }
    //     else if constexpr (From == Scale::UTC && To == Scale::TAI)
    //     {
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
    //         return Time<Scale::TAI>(tai1, tai2);
    //     }
    //     else if constexpr (From == Scale::UTC && To == Scale::TT)
    //     {
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
    //         double tt1 = 0.0, tt2 = 0.0;
    //         iauTaitt(tai1, tai2, &tt1, &tt2);
    //         return Time<Scale::TT>(tt1, tt2);
    //     }
    //     else if constexpr (From == Scale::UTC && To == Scale::TDB)
    //     {
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauUtctai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
    //         double tt1 = 0.0, tt2 = 0.0;
    //         iauTaitt(tai1, tai2, &tt1, &tt2);
    //         return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
    //     }
    //
    //     // FROM UT1
    //     else if constexpr (From == Scale::UT1 && To == Scale::UTC)
    //     {
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauUt1utc(t.jd_int(), t.jd_frac(),
    //                   dut.get_dut(Time<Scale::UTC>(utc1, utc2) ),
    //                   &utc1, &utc2);
    //         return Time<Scale::UTC>(utc1, utc2);
    //     }
    //     else if constexpr (From == Scale::UT1 && To == Scale::TAI)
    //     {
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauUt1utc(t.jd_int(), t.jd_frac(),
    //                   dut.get_dut(Time<Scale::UTC>(utc1, utc2) ),
    //                   &utc1, &utc2);
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauUtctai(utc1, utc2, &tai1, &tai2);
    //         return Time<Scale::TAI>(tai1, tai2);
    //     }
    //     else if constexpr (From == Scale::UT1 && To == Scale::TT)
    //     {
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauUt1utc(t.jd_int(), t.jd_frac(),
    //                   dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
    //                   &utc1, &utc2);
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauUtctai(utc1, utc2, &tai1, &tai2);
    //         double tt1 = 0.0, tt2 = 0.0;
    //         iauTaitt(tai1, tai2, &tt1, &tt2);
    //         return Time<Scale::TT>(tt1, tt2);
    //     }
    //     else if constexpr (From == Scale::UT1 && To == Scale::TDB)
    //     {
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauUt1utc(t.jd_int(), t.jd_frac(),
    //                   dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
    //                   &utc1, &utc2);
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauUtctai(utc1, utc2, &tai1, &tai2);
    //         double tt1 = 0.0, tt2 = 0.0;
    //         iauTaitt(tai1, tai2, &tt1, &tt2);
    //         return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
    //     }
    //
    //     // FROM TAI
    //     else if constexpr (From == Scale::TAI && To == Scale::UTC)
    //     {
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauTaiutc(t.jd_int(), t.jd_frac(), &utc1, &utc2);
    //         return Time<Scale::UTC>(utc1, utc2);
    //     }
    //     else if constexpr (From == Scale::TAI && To == Scale::TT)
    //     {
    //         double tt1 = 0.0, tt2 = 0.0;
    //         iauTaitt(t.jd_int(), t.jd_frac(), &tt1, &tt2);
    //         return Time<Scale::TT>(tt1, tt2);
    //     }
    //     else if constexpr (From == Scale::TAI && To == Scale::UT1)
    //     {
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauTaiutc(t.jd_int(), t.jd_frac(), &utc1, &utc2);
    //         double ut1_1 = 0.0, ut1_2 = 0.0;
    //         iauUtcut1(utc1, utc2,
    //                   dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
    //                   &ut1_1, &ut1_2);
    //         return Time<Scale::UT1>(ut1_1, ut1_2);
    //     }
    //     else if constexpr (From == Scale::TAI && To == Scale::TDB)
    //     {
    //         double tt1 = 0.0, tt2 = 0.0;
    //         iauTaitt(t.jd_int(), t.jd_frac(), &tt1, &tt2);
    //         return tt_to_tdb(Time<Scale::TT>(tt1, tt2));
    //     }
    //
    //     // FROM TT
    //     else if constexpr (From == Scale::TT && To == Scale::TAI)
    //     {
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
    //         return Time<Scale::TAI>(tai1, tai2);
    //     }
    //     else if constexpr (From == Scale::TT && To == Scale::TDB)
    //     {
    //         return tt_to_tdb(Time<Scale::TT>(t.jd_int(), t.jd_frac()));
    //     }
    //     else if constexpr (From == Scale::TT && To == Scale::UTC)
    //     {
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauTaiutc(tai1, tai2, &utc1, &utc2);
    //         return Time<Scale::UTC>(utc1, utc2);
    //     }
    //     else if constexpr (From == Scale::TT && To == Scale::UT1)
    //     {
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauTttai(t.jd_int(), t.jd_frac(), &tai1, &tai2);
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauTaiutc(tai1, tai2, &utc1, &utc2);
    //         double ut1_1 = 0.0, ut1_2 = 0.0;
    //         iauUtcut1(utc1, utc2,
    //                   dut.get_dut( Time<Scale::UTC>(utc1, utc2) ),
    //                   &ut1_1, &ut1_2);
    //         return Time<Scale::UT1>(ut1_1, ut1_2);
    //     }
    //
    //     // FROM TDB
    //     else if constexpr (From == Scale::TDB && To == Scale::TT)
    //     {
    //         return tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
    //     }
    //     else if constexpr (From == Scale::TDB && To == Scale::UTC)
    //     {
    //         const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauTaiutc(tai1, tai2, &utc1, &utc2);
    //         return Time<Scale::UTC>(utc1, utc2);
    //     }
    //     else if constexpr (From == Scale::TDB && To == Scale::TAI)
    //     {
    //         const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
    //         return Time<Scale::TAI>(tai1, tai2);
    //     }
    //     else if constexpr (From == Scale::TDB && To == Scale::UT1)
    //     {
    //         const Time<Scale::TT> tt = tdb_to_tt(Time<Scale::TDB>(t.jd_int(), t.jd_frac()));
    //         double tai1 = 0.0, tai2 = 0.0;
    //         iauTttai(tt.jd_int(), tt.jd_frac(), &tai1, &tai2);
    //         double utc1 = 0.0, utc2 = 0.0;
    //         iauTaiutc(tai1, tai2, &utc1, &utc2);
    //         double ut1_1 = 0.0, ut1_2 = 0.0;
    //         iauUtcut1(utc1, utc2,
    //                   dut.get_dut(Time<Scale::UTC>(utc1, utc2)),
    //                   &ut1_1, &ut1_2);
    //         return Time<Scale::UT1>(ut1_1, ut1_2);
    //     }
    //
    //     else
    //     {
    //         return Time<To>(0.0, 0.0);
    //     }
    // }
};
