#ifndef DUTCONTAINER_H
#define DUTCONTAINER_H

#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <stdexcept>

template<typename Interpolator>
class DutContainer
{
private:
    Interpolator interpolator_;

public:

    explicit DutContainer(const std::string& path =
        "/home/berdigylych/Ballistics/mylibs/third_party/dut.txt")
    {
        std::vector<int> data_x;
        std::vector<double> data_y;

        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open DUT file: " + path);
        }

        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty()) continue;

            std::istringstream ss(line);
            std::string token_x, token_y;

            if (!std::getline(ss, token_x, ',')) continue;
            if (!std::getline(ss, token_y)) continue;

            try {
                data_x.push_back(std::stoi(token_x));
                data_y.push_back(std::stod(token_y));
            }
            catch (...) {
                std::cerr << "Error parsing line: " << line << "\n";
                continue;
            }
        }

        if (data_x.size() < 2)
            throw std::runtime_error("DUT file does not contain enough points");

        interpolator_.set_points(data_x, data_y);
    }


    double get_dut(const Time<Scale::UTC> utc) const
    {
        // double sum = utc.jd_int_plus_frac();
        // if ( sum > 2'400'000 )
        // {
        //     sum -= 2'400'000.5;
        // }
        return interpolator_.interpolate(utc.jd_int_plus_frac());
    }
};

#endif // DUTCONTAINER_H
