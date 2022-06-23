#include <iostream>
#include "waveforms.h"
#include "basics.h"

int main()
{
	std::cout << "Mean: " << signal_mean(sig_1, sig_1_sz) << '\n';
	std::cout << "Variance: " << signal_variance(sig_1, sig_1_sz) << '\n';
	std::cout << "Standard Deviation: " << signal_standard_deviation(sig_1, sig_1_sz) << '\n';
	return 0;
}