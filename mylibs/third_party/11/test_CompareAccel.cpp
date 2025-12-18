//
// Created by berdigylych on 10/30/25.
//
#include <gtest/gtest.h>
#include <GeographicLib/GravityModel.hpp>
#include <cmath>
#include <Eigen/Eigen>
#include <fstream>
#include <array>
#include <iomanip>

TEST(gravity_model_test, egm2008)
{


    std::array<GeographicLib::GravityModel, 9> models =
    {
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",2 , 2    ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",4 , 4    ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",8 , 8    ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",16 , 16  ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",24 , 24  ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",32 , 32  ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",48 , 48  ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",64 , 64  ),
        GeographicLib::GravityModel ("egm2008", "/home/berdigylych/Ballistics/mylibs/third_party/egm2008/gravity",128 , 128),
    };

    Eigen::Vector3d G1 = Eigen::Vector3d::Zero();
    Eigen::Vector3d G2 = Eigen::Vector3d::Zero();

    constexpr  double r_min = 6400e3 ;
    constexpr double  r_max = 42000e3;
    constexpr double  step  = 100e3 ;
    constexpr double  point = 50     ;


    for(int k = 0; k < 8; ++k)
    {
        std::ofstream output_file("output" + std::to_string(k) + ".txt");
    for (int i = 0; i < static_cast<int>((r_max - r_min)/step) + 1; ++i)
    {
        double M = static_cast<int>((r_max - r_min)/step);
        double r = r_min + i * step;
        output_file << r << " ";
        std::cout << (100 * i/M) << std::endl;
        double delta_g{0};
        for (int j = 0; j < point + 1; ++j)
        {
            double latitude  = M_PI * (-0.5 + j/point);
            double longitude = M_PI * (2*(j/point)   );
            models[k].V(r * std::cos(longitude) * std::cos(latitude), r * std::sin(longitude) * std::cos(latitude), r * std::sin(latitude), G1[0], G1[1], G1[2]);
            models[8].V(r * std::cos(longitude) * std::cos(latitude), r * std::sin(longitude) * std::cos(latitude), r * std::sin(latitude), G2[0], G2[1], G2[2]);
            delta_g += std::sqrt(std::pow((G1[0]-G2[0]),2) + std::pow((G1[1]-G2[1]),2)+ std::pow((G1[2]-G2[2]),2) ) * (std::cos(latitude)/4/M_PI);
        }
        output_file << std::setprecision(15) << std::fixed << delta_g << "\n";
    }
    }
}








