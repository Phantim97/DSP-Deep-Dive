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

//OpenMP only knows + for built-in types; GCC needs this to reduce std::complex
#pragma omp declare reduction(+ : std::complex<double> : omp_out += omp_in) initializer(omp_priv = std::complex<double>(0, 0))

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

//Assuming length passed in was already N / 2 for size
std::vector<double> dft_mag(const std::vector<std::complex<double>>& v)
{
	std::vector<double> x(v.size());

	for (int k = 0; k < v.size(); k++)
	{
		x[k] = sqrt(pow(v[k].real(), 2) + pow(v[k].imag(), 2));
	}

	return x;
}

void calc_sig_idft(double* sig_re, double* sig_im, double* res, const int idft_len)
{
	for (int k = 0; k < idft_len / 2; k++)
	{
		sig_re[k] /= (idft_len / 2);
		sig_im[k] /= -(idft_len / 2);
	}

	sig_re[0] /= 2;
	sig_im[0] /= -2;

	for (int k = 0; k < idft_len / 2; k++)
	{
		for (int i = 0; i < idft_len; i++)
		{
			res[i] += sig_re[k] * cos(2 * M_PI * k * i / idft_len);
			res[i] += sig_im[k] * sin(2 * M_PI * k * i / idft_len);
		}
	}
}

std::vector<double> idft_calc(std::vector<std::complex<double>>& in)
{
	//Real inverse DFT from bins 0 to N/2 (the rest mirror them for a real signal)
	const int n = static_cast<int>(in.size());
	const int half = n / 2;
	std::vector<double> res(n, 0.0);

	//Bin 0 (DC), and Nyquist when N is even, have no mirror partner: divide by N, not N/2
	#pragma omp parallel for
	for (int k = 0; k <= half; k++)
	{
		const bool unpaired = (k == 0) || (n % 2 == 0 && k == half);
		const double scale = unpaired ? n : n / 2.0;
		in[k].real(in[k].real() / scale);
		in[k].imag(-in[k].imag() / scale);
	}

	//This algorithm is iteration dependent and cannot be parallelized
	for (int k = 0; k <= half; k++)
	{
		for (int i = 0; i < n; i++)
		{
			res[i] += in[k].real() * cos((2 * M_PI * k * i) / static_cast<double>(n));
			res[i] += in[k].imag() * sin((2 * M_PI * k * i) / static_cast<double>(n));
		}
	}

	return res;
}

std::vector<std::complex<double>> complex_dft(const std::vector<std::complex<double>>& time_domain)
{
	constexpr double two_pi = 2 * M_PI;
    std::vector<std::complex<double>> freq_domain(time_domain.size());
    const size_t sz = time_domain.size();

    for (int k = 0; k < sz; k++)
    {
        for (int i = 0; i < sz; i++)
        {
			const double eval = 2 * M_PI * k * i / sz;
            //x[i] * e^(-j*eval) = (re + j*im)(cos - j*sin) = (re*cos + im*sin) + j(im*cos - re*sin)
            freq_domain[k].real(freq_domain[k].real() + time_domain[i].real() * cos(eval) + time_domain[i].imag() * sin(eval));
            freq_domain[k].imag(freq_domain[k].imag() + time_domain[i].imag() * cos(eval) - time_domain[i].real() * sin(eval));
        }
    }

    return freq_domain;
}

std::vector<std::complex<double>> complex_dft_euler(const std::vector<std::complex<double>>& time_domain)
{
	using namespace std::complex_literals;
	constexpr double two_pi = 2 * M_PI;
	std::vector<std::complex<double>> freq_domain(time_domain.size());
	const size_t sz = time_domain.size();

	for (int k = 0; k < sz; k++)
	{
		for (int n = 0; n < sz; n++)
		{
			const double eval = two_pi * k * n / sz;
			freq_domain[k] += time_domain[n] * exp(-1i * eval);
		}
	}

	return freq_domain;
}

std::vector<std::complex<double>> complex_idft_euler(const std::vector<std::complex<double>>& time_domain)
{
	using namespace std::complex_literals;
	constexpr double two_pi = 2 * M_PI;
	std::vector<std::complex<double>> freq_domain(time_domain.size());
	const size_t sz = time_domain.size();

	for (int k = 0; k < sz; k++)
	{
		for (int n = 0; n < sz; n++)
		{
			const double eval = two_pi * k * n / sz;
			freq_domain[k] += time_domain[n] * exp(1i * eval);
		}

		freq_domain[k] /= static_cast<double>(sz); //The inverse divides by N
	}

	return freq_domain;
}