#include <array>

#include "frequency_test.h"

int main()
{
	std::array<FrequencyTest, 5> fta = 
	{
		FrequencyTest("DC", freq::dc),
		FrequencyTest("1/4 Nyquist", freq::quarter_nyquist),
		FrequencyTest("1/2 Nyquist", freq::half_nyquist),
		FrequencyTest("3/4 Nyquist", freq::three_quarter_nyquist),
		FrequencyTest("Nyquist", freq::nyquist)
	};

	for (size_t i = 0; i < fta.size(); i++)
	{
		fta[i].run_test(0.5, 0.5);
	}

	return 0;
}