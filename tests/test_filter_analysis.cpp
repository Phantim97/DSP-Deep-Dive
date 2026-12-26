#include <cmath>

#include "frequency_test.h"
#include "test.h"

// H(w) = 0.5 + 0.5 e^(-iw) has magnitude |cos(w / 2)|: 1 at DC, 0 at Nyquist.
static double magnitude_at(const double w)
{
	FrequencyTest t("test", w);
	t.run_test(0.5, 0.5);
	return t.magnitude();
}

TEST(matches_cos_half_w_at_every_test_frequency)
{
	for (const double w : freq::freq_arr)
	{
		CHECK(near(magnitude_at(w), std::abs(std::cos(w / 2)), 1e-12));
	}
}

TEST(nyquist_cancels)
{
	// Two samples of +1 and -1 average to 0.
	CHECK(near(magnitude_at(freq::nyquist), 0.0, 1e-12));
}

TEST(dc_passes)
{
	CHECK(near(magnitude_at(freq::dc), 1.0, 1e-12));
}

int main()
{
	return run_all();
}
