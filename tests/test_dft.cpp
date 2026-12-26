#define _USE_MATH_DEFINES
#include <cmath>
#include <complex>
#include <random>
#include <vector>

#include "dft.h"
#include "test.h"

using cvec = std::vector<std::complex<double>>;

static cvec random_complex(const int n, const unsigned seed)
{
	std::mt19937 rng(seed);
	std::uniform_real_distribution<double> unif(-1, 1);
	cvec v(n);
	for (auto& x : v)
	{
		x = {unif(rng), unif(rng)};
	}
	return v;
}

static cvec random_real(const int n, const unsigned seed)
{
	cvec v = random_complex(n, seed);
	for (auto& x : v)
	{
		x.imag(0);
	}
	return v;
}

static bool all_near(const cvec& a, const cvec& b, const double tol = 1e-9)
{
	if (a.size() != b.size())
	{
		return false;
	}
	for (std::size_t i = 0; i < a.size(); ++i)
	{
		if (std::abs(a[i] - b[i]) > tol)
		{
			return false;
		}
	}
	return true;
}

TEST(one_tone_lands_in_one_bin)
{
	// cos(2*pi*2*n/8) puts N/2 = 4 in bins 2 and 6, and nothing anywhere else.
	cvec x(8);
	for (int n = 0; n < 8; ++n)
	{
		x[n] = std::cos(2 * M_PI * 2 * n / 8);
	}
	const cvec X = complex_dft_euler(x);
	for (int k = 0; k < 8; ++k)
	{
		const double expected = (k == 2 || k == 6) ? 4.0 : 0.0;
		CHECK(near(std::abs(X[k]), expected, 1e-9));
	}
}

TEST(dft_calc_agrees_with_euler)
{
	for (const int n : {1, 2, 8, 13})
	{
		const cvec x = random_complex(n, 1);
		CHECK(all_near(dft_calc(x), complex_dft_euler(x)));
	}
}

TEST(complex_dft_agrees_with_euler)
{
	for (const int n : {1, 2, 8, 13})
	{
		const cvec x = random_complex(n, 2);
		CHECK(all_near(complex_dft(x), complex_dft_euler(x)));
	}
}

TEST(complex_round_trip_returns_the_input)
{
	for (const int n : {1, 8, 13})
	{
		const cvec x = random_complex(n, 3);
		CHECK(all_near(complex_idft_euler(complex_dft_euler(x)), x));
	}
}

TEST(real_round_trip_returns_the_input)
{
	// Odd and even lengths: only an even length has a Nyquist bin.
	for (const int n : {8, 9, 16, 17})
	{
		const cvec x = random_real(n, 4);
		cvec X = dft_calc(x);
		const std::vector<double> back = idft_calc(X);
		CHECK(back.size() == x.size());
		for (int i = 0; i < n; ++i)
		{
			CHECK(near(back[i], x[i].real()));
		}
	}
}

TEST(real_round_trip_keeps_nyquist)
{
	// +1, -1, +1, ... is all Nyquist. Dropping that bin returns zeros.
	cvec x(8);
	for (int n = 0; n < 8; ++n)
	{
		x[n] = (n % 2 == 0) ? 1.0 : -1.0;
	}
	cvec X = dft_calc(x);
	const std::vector<double> back = idft_calc(X);
	for (int i = 0; i < 8; ++i)
	{
		CHECK(near(back[i], x[i].real()));
	}
}

TEST(real_round_trip_keeps_dc)
{
	cvec x(8, 3.0);
	cvec X = dft_calc(x);
	const std::vector<double> back = idft_calc(X);
	for (int i = 0; i < 8; ++i)
	{
		CHECK(near(back[i], 3.0));
	}
}

int main()
{
	return run_all();
}
