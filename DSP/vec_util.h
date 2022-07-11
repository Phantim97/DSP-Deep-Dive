#pragma once
#include <vector>
#include <complex>

enum class NumberType
{
	REAL,
	IMAG
};

void convert_double_to_complex(const std::vector<double>& input, std::vector<std::complex<double>>& output, const NumberType nt)
{
	output.reserve(input.size());

	if (nt == NumberType::REAL)
	{
		std::ranges::transform(input, output.begin(), [](const double da)
			{
				return std::complex<double>(da, 0);
			});
	}
	else
	{
		std::ranges::transform(input, output.begin(), [](const double da)
			{
				return std::complex<double>(0, da);
			});
	}
}

void merge_to_complex(const std::vector<double>& r_in, const std::vector<double>& i_in, std::vector<std::complex<double>>& out)
{
	out.reserve(r_in.size());
	std::transform(r_in.begin(), r_in.end(), i_in.begin(), out.begin(), [](const double da, const double db)
		{
			return std::complex<double>(da, db);
		});
}