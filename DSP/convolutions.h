#pragma once

void convolution(const double* sig_src, double* sig_dst, const double* imp_resp, const int sig_len, const int imp_len);
void calc_running_sum(const double* sig_src, double* sig_dst, const int sig_len);