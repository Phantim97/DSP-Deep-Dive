#include <cmath>
#include <omp.h>

double signal_mean(const double* signal, const int len)
{
	double mean = 0.0;

#pragma omp parallel for reduction(mean : +)
	for (int i = 0; i < len; i++)
	{
		mean += signal[i];
	}

	return mean /= len;
}

double signal_variance(const double* signal, const double len)
{
	double variance = 0;
	const double mean = signal_mean(signal, len);

#pragma omp parallel for reduction shared(signal) (variance : +)
	for (int i = 0; i < len; i++)
	{
		variance += std::pow(signal[i] - mean, 2);
	}

	variance /= len - 1.0;
	return variance;
}

double signal_standard_deviation(const double* signal, const double len)
{
	return std::sqrt(signal_variance(signal, len));
}