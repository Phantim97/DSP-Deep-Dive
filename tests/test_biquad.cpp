#define _USE_MATH_DEFINES
#include <cmath>
#include <random>
#include <vector>

#include "Biqaudratic.h"
#include "test.h"

// Convention used by Biquad: y(n) = a0 x(n) + a1 x(n-1) + a2 x(n-2) - b1 y(n-1) - b2 y(n-2)
struct Coeffs
{
	double a0, a1, a2, b1, b2;
};

// A stable low-pass: the cookbook design at 1 kHz, 48 kHz sample rate, Q = 0.707.
static Coeffs lowpass()
{
	const double w = 2 * M_PI * 1000.0 / 48000.0;
	const double alpha = std::sin(w) / (2 * 0.707);
	const double norm = 1 + alpha;
	return {(1 - std::cos(w)) / 2 / norm, (1 - std::cos(w)) / norm, (1 - std::cos(w)) / 2 / norm,
	        -2 * std::cos(w) / norm, (1 - alpha) / norm};
}

// A resonant peak, so both poles and zeros matter.
static Coeffs resonant()
{
	return {0.8, -0.3, 0.2, -1.2, 0.72};
}

static Biquad make(const Coeffs& c, const BiquadAlgorithm form)
{
	Biquad q;
	double coeffs[num_coeffs] = {};
	coeffs[a0] = c.a0;
	coeffs[a1] = c.a1;
	coeffs[a2] = c.a2;
	coeffs[b1] = c.b1;
	coeffs[b2] = c.b2;
	q.set_coefficients(coeffs);
	BiquadParameters p;
	p.biquad_calc_type = form;
	q.set_parameters(p); // links only now that operator= is defined
	return q;
}

static std::vector<double> random_input(const int n)
{
	std::mt19937 rng(7);
	std::uniform_real_distribution<double> unif(-1, 1);
	std::vector<double> v(n);
	for (double& x : v)
	{
		x = unif(rng);
	}
	return v;
}

// The difference equation written out directly, as the answer every form must give.
static std::vector<double> reference(const Coeffs& c, const std::vector<double>& x)
{
	std::vector<double> y(x.size());
	double x1 = 0, x2 = 0, y1 = 0, y2 = 0;
	for (std::size_t n = 0; n < x.size(); ++n)
	{
		y[n] = c.a0 * x[n] + c.a1 * x1 + c.a2 * x2 - c.b1 * y1 - c.b2 * y2;
		x2 = x1;
		x1 = x[n];
		y2 = y1;
		y1 = y[n];
	}
	return y;
}

static bool form_matches_reference(const Coeffs& c, const BiquadAlgorithm form)
{
	const std::vector<double> x = random_input(2000);
	const std::vector<double> want = reference(c, x);
	Biquad q = make(c, form);
	for (std::size_t n = 0; n < x.size(); ++n)
	{
		if (std::abs(q.process_audio_sample(x[n]) - want[n]) > 1e-12)
		{
			return false;
		}
	}
	return true;
}

TEST(set_coefficients_copies_the_values_in)
{
	// Before the fix, memcpy ran backwards: the filter kept its zeros and wiped the caller's array.
	double coeffs[num_coeffs] = {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7};
	const double original[num_coeffs] = {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7};
	Biquad q;
	q.set_coefficients(coeffs);
	for (int i = 0; i < num_coeffs; ++i)
	{
		CHECK(q.get_coefficients()[i] == original[i]);
		CHECK(coeffs[i] == original[i]); // the caller's array is left alone
	}
}

TEST(direct_form_matches_difference_equation)
{
	CHECK(form_matches_reference(lowpass(), BiquadAlgorithm::kDirect));
	CHECK(form_matches_reference(resonant(), BiquadAlgorithm::kDirect));
}

TEST(canonical_form_matches_difference_equation)
{
	CHECK(form_matches_reference(lowpass(), BiquadAlgorithm::kCanonical));
	CHECK(form_matches_reference(resonant(), BiquadAlgorithm::kCanonical));
}

TEST(transposed_direct_form_matches_difference_equation)
{
	CHECK(form_matches_reference(lowpass(), BiquadAlgorithm::kTransposedDirect));
	CHECK(form_matches_reference(resonant(), BiquadAlgorithm::kTransposedDirect));
}

TEST(transposed_canonical_form_matches_difference_equation)
{
	CHECK(form_matches_reference(lowpass(), BiquadAlgorithm::kTransposeCanonical));
	CHECK(form_matches_reference(resonant(), BiquadAlgorithm::kTransposeCanonical));
}

TEST(one_pole_impulse_response)
{
	// y(n) = x(n) + 0.5 y(n-1): an impulse gives 1, 0.5, 0.25, ... in every form.
	const Coeffs c = {1, 0, 0, -0.5, 0};
	for (const BiquadAlgorithm form : {BiquadAlgorithm::kDirect, BiquadAlgorithm::kCanonical,
	                                   BiquadAlgorithm::kTransposedDirect, BiquadAlgorithm::kTransposeCanonical})
	{
		Biquad q = make(c, form);
		double expected = 1.0;
		for (int n = 0; n < 10; ++n)
		{
			CHECK(near(q.process_audio_sample(n == 0 ? 1.0 : 0.0), expected, 1e-15));
			expected *= 0.5;
		}
	}
}

TEST(lowpass_passes_dc)
{
	// The cookbook low-pass has unity gain at DC: a constant input settles at 1.
	Biquad q = make(lowpass(), BiquadAlgorithm::kDirect);
	double y = 0;
	for (int n = 0; n < 5000; ++n)
	{
		y = q.process_audio_sample(1.0);
	}
	CHECK(near(y, 1.0, 1e-9));
}

int main()
{
	return run_all();
}
