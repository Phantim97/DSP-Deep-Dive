#include <vector>

void convolution(const double* sig_src, double* sig_dst, const double* imp_resp, const int sig_len, const int imp_len)
{
	for (int i = 0; i < sig_len; i++)
	{
		for (int j = 0; j < imp_len; j++)
		{
			sig_dst[i + j] +=  sig_src[i] * imp_resp[j];
		}
	}
}

void convolve(const std::vector<double>& sig_src, const std::vector<double>& imp_resp, std::vector<double>& sig_dst)
{
	for (int i = 0; i < sig_src.size(); i++)
	{
		for (int j = 0; j < imp_resp.size(); j++)
		{
			sig_dst[i + j] += sig_src[i] * imp_resp[j];
		}
	}
}

void calc_running_sum(const double* sig_src, double* sig_dst, const int sig_len)
{
	for (int i = 0; i < sig_len; i++)
	{
		sig_dst[i] = sig_dst[i - 1] + sig_src[i];
	}
}