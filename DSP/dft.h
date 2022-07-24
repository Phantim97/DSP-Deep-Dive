#pragma once
#include <complex>
#include <vector>

void calc_sig_dft(const double* sig_src, double* sig_res_real, double* sig_res_im, const int sig_len);
std::vector<std::complex<double>> dft_calc(const std::vector<std::complex<double>>& x);

void calc_sig_idft(double* sig_re, double* sig_im, double* res, const int idft_len);
std::vector<double> idft_calc(std::vector<std::complex<double>>& in);

std::vector<double> dft_mag(const std::vector<std::complex<double>>& v);

std::vector<std::complex<double>> complex_dft(const std::vector<std::complex<double>>& time_domain);
std::vector<std::complex<double>> complex_dft_euler(const std::vector<std::complex<double>>& time_domain);
std::vector<std::complex<double>> complex_idft_euler(const std::vector<std::complex<double>>& time_domain);