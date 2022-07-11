#pragma once
#include <complex>
#include <vector>
void calc_sig_dft(const double* sig_src, double* sig_res_real, double* sig_res_im, const int sig_len);
std::vector<std::complex<double>> dft_calc(const std::vector<std::complex<double>>& x);