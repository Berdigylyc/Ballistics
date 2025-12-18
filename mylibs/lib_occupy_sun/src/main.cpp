//
// Created by berdigylych on 12/4/25.
//
#include <iostream>
#include "../lib_occupy_sun/include/TimeConverter.h"
#include "../lib_occupy_sun/include/Time.h"
#include <iomanip>
#include <calceph/calceph.h>
#include <fstream>


// int main(void)
// {
//     int res;
//     int j;
//     double jd0=2414992;
//     double dt1=0.5E0;
//     double dt2=0.9E0;
//     double PV[6];
//     std::ofstream output_file("output.txt");
//     /* open the ephemeris file */
//     res = calceph_sopen("/home/berdigylych/Ballistics/mylibs/third_party/de405.bin");
//     if (res)
//     {
//         for (unsigned i = 0; i < 3650; i++) {
//             calceph_scompute(jd0 + 10 * i, dt1, 3, 11, PV);
//
//             for (int j = 0; j < 3; j++) {
//                 output_file << PV[j] << " ";
//             }
//
//             output_file << "\n";
//         }
//
//         calceph_sclose();
//     }
// }


/*
int main()
{


auto UTC =Time<Scale::UTC> (2459215, 0.899199259166127);
auto TAI =Time<Scale::TAI> (2459215 ,0.899627499906868);
auto UT1 = Time<Scale::UT1>(2459215 ,0.899197231865367);
auto TT  = Time<Scale::TT>(2459215 ,0.899999999906868);
auto TDB = Time<Scale::TDB>(2459215, 0.89999999923088);
    TimeConvertor TimCon;
    std::cout << std::setprecision(15);
    auto TEMP_T = TimCon.convert<Scale::TT>(TDB);
    std::cout << TEMP_T.jd_int() << " + " << TEMP_T.jd_frac() << '\n';
    return 0;
}
*/

