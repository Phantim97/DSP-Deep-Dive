#pragma once
#include <cstring>

enum FilterCoeffs {a0 ,a1 , a2, b1, b2, c0, d0, num_coeffs};

enum StateArrayIndices {x_z1, x_z2, y_z1, y_z2, num_states};

enum class BiquadAlgorithm {kDirect, kCanonical, kTransposedDirect, kTransposeCanonical};

class BiquadParameters
{
public:
	BiquadParameters() = default;
	BiquadParameters& operator=(const BiquadParameters& params) = default; //Was declared but never defined, so it would not link

	BiquadAlgorithm biquad_calc_type = BiquadAlgorithm::kDirect;
};

class Biquad
{
private:
	double coeff_array_[static_cast<int>(num_coeffs)] = {};
	double state_array_[static_cast<int>(num_coeffs)] = {};
	BiquadParameters parameters_;

public:
	Biquad() = default;

	BiquadParameters get_params() const
	{
		return parameters_;
	}

	void set_parameters(const BiquadParameters parameters)
	{
		parameters_ = parameters;
	}

	bool reset(const double sample_rate)
	{
		return true;
	}

	double process_audio_sample(const double xn)
	{
		if (parameters_.biquad_calc_type == BiquadAlgorithm::kDirect)
		{
			//y(n) = a0 * x(n) + a1 * x(n-1) + a2 * x(n-2) - b1 * y(n-1) - b2 * y(n-2)
			double yn = coeff_array_[a0] * xn +
				coeff_array_[a1] * state_array_[x_z1] +
				coeff_array_[a2] * state_array_[x_z2] -
				coeff_array_[b1] * state_array_[y_z1] -
				coeff_array_[b2] * state_array_[y_z2];

			//underflow check

			//State update
			state_array_[x_z2] = state_array_[x_z1];
			state_array_[x_z1] = xn;

			state_array_[y_z2] = state_array_[y_z1];
			state_array_[y_z1] = yn;

			return yn;
		}
		if (parameters_.biquad_calc_type == BiquadAlgorithm::kCanonical)
		{
			const double wn = xn - (coeff_array_[b1] * state_array_[x_z1]) - (coeff_array_[b2] * state_array_[x_z2]);

			const double yn = coeff_array_[a0] * wn + coeff_array_[a1] * state_array_[x_z1] + coeff_array_[a2] * state_array_[x_z2]; //a1 pairs with w(n-1), a2 with w(n-2)

			//Update states
			state_array_[x_z2] = state_array_[x_z1];
			state_array_[x_z1] = wn;

			return yn;
		}
		if (parameters_.biquad_calc_type == BiquadAlgorithm::kTransposedDirect)
		{
			const double wn = xn + state_array_[y_z1];

			const double yn = coeff_array_[a0] * wn + state_array_[x_z1];

			//Perform underflow check

			//Update states
			state_array_[y_z1] = state_array_[y_z2] - coeff_array_[b1] * wn;
			state_array_[y_z2] = -coeff_array_[b2] * wn;

			state_array_[x_z1] = state_array_[x_z2] + coeff_array_[a1] * wn;
			state_array_[x_z2] = coeff_array_[a2] * wn;

			return yn;
		}
		if (parameters_.biquad_calc_type == BiquadAlgorithm::kTransposeCanonical)
		{
			double yn = coeff_array_[a0] * xn + state_array_[x_z1];

			//underflow check

			//Update states: z1 uses the old z2, so it goes first
			state_array_[x_z1] = coeff_array_[a1] * xn - coeff_array_[b1] * yn + state_array_[x_z2];
			state_array_[x_z2] = coeff_array_[a2] * xn - coeff_array_[b2] * yn;

			return yn;
		}

		return xn; //Unknown form: pass the sample through rather than return nothing
	}

	void set_coefficients(double* coeffs)
	{
		memcpy(coeff_array_, coeffs, FilterCoeffs::num_coeffs * sizeof(double)); //Destination first: copy the caller's values in
	}

	double* get_coefficients()
	{
		return coeff_array_;
	}

 	double* get_state_array()
	{
		return state_array_;
	}
};