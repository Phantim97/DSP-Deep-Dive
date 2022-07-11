#define _USE_MATH_DEFINES
#include <cmath>

void calc_sig_dft(const double* sig_src, double* sig_res_real, double* sig_res_im, const int sig_len)
{
	for (int k = 0; k < sig_len / 2; k++)
	{
		for (int i = 0; i < sig_len; i++)
		{
			sig_res_real[k] += sig_src[i] * cos(2 * M_PI * k * i/ sig_len);
			sig_res_im[k] -= sig_src[i] * sin(2 * M_PI * k * i / sig_len);
		}
	}
}

//Alternative approach to above
#include <vector>
#include <complex>
#include <omp.h>

std::vector<std::complex<double>> dft_calc(const std::vector<std::complex<double>>& x)
{
	constexpr double two_pi = 2 * M_PI;
	const int N = x.size();
	const int K = N;

	std::vector<std::complex<double>> X; //output
	X.reserve(K);

	for (int k = 0; k < K; k++)
	{
		std::complex<double> int_sum = std::complex<double>(0, 0);

		#pragma omp parallel for shared(x) reduction(+ : int_sum)
		for (int n = 0; n < N; n++)
		{
			const double real_part = std::cos((two_pi / N) * k * n);
			const double imag_part = std::sin((two_pi / N) * k * n);
			const std::complex<double> val(real_part, -imag_part);
			int_sum += x[n] * val;
		}

		X.push_back(int_sum);
	}

	return X;
}