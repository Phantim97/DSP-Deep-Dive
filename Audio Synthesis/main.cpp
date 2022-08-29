#include <iostream>
#include "olcNoiseMaker.h"

double make_noise(const double time)
{
	return 0.5 * sin(440.0 * 2 * olc::pi * time);
}

int main()
{
	std::cout << "Synth\n";

	const std::vector<std::string> devices = olcNoiseMaker<short>::Enumerate();

	//Display audio devices
	for (int i = 0; i < devices.size(); i++)
	{
		std::cout << "Found output device: " << devices[i] << '\n';
	}

	//create sound machine
	olcNoiseMaker<short> sound(devices[0], 44100, 1, 8, 512);

	//link noise function with sound machine
 	sound.SetUserFunction(make_noise); //time variable will always be increasing

	Sleep(5000);

	sound.Stop();

	return 0;
}