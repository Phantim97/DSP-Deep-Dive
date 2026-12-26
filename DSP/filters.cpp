#define _USE_MATH_DEFINES
#include <cmath>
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
	if (filter_length == 1)
	{
		kernel[0] = 1.0; //A single weight passes the signal unchanged
	}
	else
	{
		const int middle = static_cast<int>(filter_length / 2);
		//The window spans 0 to length - 1, so with an odd length it peaks at the center and is symmetric
		const double window_span = static_cast<double>(filter_length - 1);
		double sum = 0.0;
		for (int i = 0; i < filter_length; i++)
		{
			//Signed distance from the center: with size_t, i - middle wraps around below the center
			const int n = i - middle;
			if (n == 0)
			{
				kernel[i] = 2 * M_PI * cutoff;
			}
			else
			{
				//sinc: divide after the sin(), or n cancels and every weight is the same
				kernel[i] = sin(2 * M_PI * cutoff * n) / n;
			}
			kernel[i] *= (0.54 - 0.46 * cos(2 * M_PI * i / window_span));
			sum += kernel[i];
		}

		//Weights summing to 1 give a gain of 1 at DC: a constant input comes out unchanged
		for (int i = 0; i < filter_length; i++)
		{
			kernel[i] /= sum;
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