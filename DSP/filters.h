#pragma once
#include <vector>

//Low Pass
void lp_windowed_sinc_filter(const std::vector<double>& src, std::vector<double>& dst, std::vector<double>& kernel, const double cutoff = 0.2);