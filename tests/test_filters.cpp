#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>

#include "filters.h"
#include "test.h"

constexpr int signal_length = 4000;
constexpr int kernel_length = 101;

// Runs the low-pass filter on a signal and returns the RMS of the part the convolution fills in.
static double filtered_rms(const std::vector<double>& src, const double cutoff)
{
	std::vector<double> dst(src.size(), 0.0);
	std::vector<double> kernel(kernel_length);
	lp_windowed_sinc_filter(src, dst, kernel, cutoff);

	double sum = 0;
	const int valid = signal_length - kernel_length;
	for (int i = 0; i < valid; ++i)
	{
		sum += dst[i] * dst[i];
	}
	return std::sqrt(sum / valid);
}

// Gain at a frequency (cycles per sample, 0 to 0.5), relative to the gain at DC.
static double relative_gain(const double freq, const double cutoff)
{
	std::vector<double> sine(signal_length);
	std::vector<double> ones(signal_length, 1.0);
	for (int i = 0; i < signal_length; ++i)
	{
		sine[i] = std::sin(2 * M_PI * freq * i);
	}
	const double sine_rms_in = 1 / std::sqrt(2.0);
	return (filtered_rms(sine, cutoff) / sine_rms_in) / filtered_rms(ones, cutoff);
}

TEST(passes_below_cutoff)
{
	CHECK(relative_gain(0.05, 0.2) > 0.95);
	CHECK(relative_gain(0.15, 0.2) > 0.95);
}

TEST(blocks_above_cutoff)
{
	CHECK(relative_gain(0.25, 0.2) < 0.01);
	CHECK(relative_gain(0.40, 0.2) < 0.01);
}

TEST(half_gain_near_cutoff)
{
	// A windowed sinc is at about half its gain at the cutoff itself.
	const double g = relative_gain(0.2, 0.2);
	CHECK(g > 0.4 && g < 0.6);
}

TEST(kernel_is_symmetric)
{
	std::vector<double> src(signal_length, 0.0);
	std::vector<double> dst(signal_length, 0.0);
	std::vector<double> kernel(kernel_length);
	lp_windowed_sinc_filter(src, dst, kernel, 0.2);
	const int middle = kernel_length / 2;
	for (int n = 1; n < middle; ++n)
	{
		// The Hamming window is not quite symmetric with i / length, so allow a little.
		CHECK(near(kernel[middle - n], kernel[middle + n], 0.02));
	}
}

int main()
{
	return run_all();
}
