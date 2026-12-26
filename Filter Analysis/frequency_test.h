#pragma once
#define _USE_MATH_DEFINES
#include <array>
#include <cmath>
#include <iostream>
#include <string>

namespace freq
{
	constexpr double dc = 0.0;
	constexpr double quarter_nyquist = M_PI / 4;
	constexpr double half_nyquist = M_PI / 2;
	constexpr double three_quarter_nyquist = (3 * M_PI) / 4;
	constexpr double nyquist = M_PI;

	constexpr std::array<double, 5> freq_arr = { dc, quarter_nyquist, half_nyquist, three_quarter_nyquist, nyquist };
}

//Generate the filter for the transfer function H(w) = a0 + a1 * e^(-iw1)
class FrequencyTest
{
private:
	std::string name_;
	double real_part_ = 0.0;
	double im_part_ = 0.0;
	double angle_ = 0.0;
	double magnitude_ = 0.0;
	double w_; //Frequency
public:
	explicit FrequencyTest(const std::string name, const double freq)
	{
		name_ = name;
		w_ = freq;
	}

	void run_test(const double a0, const double a1)
	{
		std::cout << "Frequency: " << name_ << '\n';

		real_part_ = cos(w_);
		real_part_ *= (std::abs(real_part_) >= 1e-15); //Zero only tiny rounding errors, keep negatives

		im_part_ = sin(w_);
		im_part_ *= (std::abs(im_part_) >= 1e-15);

		std::cout << "||Freq: " << w_ << " || cos(w): " << real_part_ << " || sin(w): " << im_part_ << "||\n";

		const double a = a0 + a1 * real_part_;
		const double b = a1 * -im_part_;

		magnitude_ = sqrt((a * a) + (b * b));
		angle_ = atan2(b, a) * (180 / M_PI);
		std::cout << "||Mag: " << magnitude_ << " || Arg: " << angle_ << " degrees ||\n\n";
	}

	double magnitude() const { return magnitude_; }
	double angle() const { return angle_; }
};
