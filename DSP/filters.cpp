#include <corecrt_math_defines.h>
#include <vector>

#include "convolutions.h"
/* Cutoff freq normalizedand between 0 and 0.5
 * 0.5 is the nyquist frequency
 * i.e. 24kHz ------------- 0.5
 *		10 kHz ------------ 0.2
 *		(10/24) * 0.5 = 0.2
 */
void lp_windowed_sinc_filter(const std::vector<double>& src, std::vector<double>& dst, std::vector<double>& kernel, const double cutoff=0.2)
{
	const size_t filter_length = kernel.size();

	//Calculate the low pass filter kernel
	for (int i = 0; i < filter_length; i++)
	{
		if (i - filter_length / 2 == 0)
		{
			kernel[i] = 2 * M_PI * cutoff;
		}
		else
		{
			kernel[i] = sin(2 * M_PI * cutoff * (i - filter_length / 2) / (i - filter_length / 2));
			kernel[i] *= (0.54 - 0.46 * cos(2 * M_PI * i / filter_length));
		}
	}

	//Convolve the input signal and filter kernel
	for (int  j = filter_length; j < src.size(); j++)
	{
		dst[j - filter_length] = 0;
		for (int i = 0; i < filter_length; i++)
		{
			dst[j - filter_length] += src[j - i] * kernel[i];
		}
	}
}

void bp_windowed_sinc_filter(const std::vector<double>& src, std::vector<double>& dst, std::vector<double>& kernel, const double cutoff = 0.2)
{
	//Calculate the first low pass filter kernel
	const size_t filter_length = kernel.size();

	for (int i = 0; i < filter_length / 2; i++)
	{
		if (i - filter_length / 2 == 0)
		{
			
		}
	}
}