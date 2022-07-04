#include <iostream>
#include <fstream>
#include "waveforms.h"
#include "basics.h"
#include "convolutions.h"
#include "matplotlibcpp.h"
namespace plt = matplotlibcpp;

void signal_basics()
{
	std::cout << "Mean: " << signal_mean(sig_1, sig_1_sz) << '\n';
	std::cout << "Variance: " << signal_variance(sig_1, sig_1_sz) << '\n';
	std::cout << "Standard Deviation: " << signal_standard_deviation(sig_1, sig_1_sz) << '\n';
}

//For use with gnuplot if need be
void generate_dat_files()
{
	std::ofstream input_signal_file;
	std::ofstream impulse_response_file;

	input_signal_file.open("input_signal.dat", std::ofstream::out | std::ofstream::app);
	impulse_response_file.open("impulse_resp.dat", std::ofstream::out | std::ofstream::app);

	if (input_signal_file.is_open())
	{
		for (int i = 0; i < sig_1_sz; i++)
		{
			input_signal_file << sig_1[i] << '\n';
		}

		input_signal_file.close();
		std::cout << "Generated Input Signal Dat\n";
	}

	if (impulse_response_file.is_open())
	{
		for (int i = 0; i < impulse_sz; i++)
		{
			impulse_response_file << Impulse_response[i] << '\n';
		}

		impulse_response_file.close();
		std::cout << "Generated Impulse Response Dat\n";
	}
}

void graph_signal(const std::vector<double>& signal, const std::string& title, const std::string& format, bool grid_plot=true, bool save_file=true)
{
	plt::figure_size(1200, 700);
	plt::plot(signal, format);
	plt::title(title);
	plt::grid(grid_plot);

	if (save_file)
	{
		std::string file = title;

		for (int i = 0; i < file.size(); i++)
		{
			if (file[i] = ' ')
			{
				file[i] = '_';
			}
		}

		file = "./" + file + ".png";
		plt::save(title);
	}

	plt::show();
}

void convolution_ex()
{
	//destination array size = input_size + impulse_size
	constexpr int convolve_size = sig_1_sz + impulse_sz;
	double sig_dst[convolve_size] = {};
	convolution(sig_1, sig_dst, Impulse_response, sig_1_sz, impulse_sz);

	const std::vector<double> convolved(sig_dst, sig_dst + convolve_size);
	graph_signal(convolved, "Convolved Signal", "r-");
}

void graph_signals()
{
	const std::vector<double> input_sig_vec(sig_1, sig_1 + sig_1_sz);
	const std::vector<double> impulse_resp(Impulse_response, Impulse_response + impulse_sz);

	graph_signal(input_sig_vec, "Input Signal", "r-");
	graph_signal(impulse_resp, "Impulse Response", "b-");
	convolution_ex();
}

void running_sum_ex()
{
	double sig_dst[sig_1_sz];
	calc_running_sum(sig_1, sig_dst, sig_1_sz);
	const std::vector<double> dst(sig_dst, sig_dst + sig_1_sz);
	graph_signal(dst, "Running Sum", "c-");
}

int main()
{
	running_sum_ex();

	return 0;
}