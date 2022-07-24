#pragma once
#include <vector>

void convolution(const double* sig_src, double* sig_dst, const double* imp_resp, const int sig_len, const int imp_len);
void convolve(const std::vector<double>& sig_src, const std::vector<double>& imp_resp, std::vector<double>& sig_dst);
void calc_running_sum(const double* sig_src, double* sig_dst, const int sig_len);