#include <iostream>
#include <fstream>
#include "waveforms.h"
#include "basics.h"
#include "convolutions.h"
#include "matplotlibcpp.h"
#include "dft.h"
#include "vec_util.h"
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
			if (file[i] == ' ')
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

void dft_ex()
{
	double sig_dst_real[sig_1_sz / 2] = {};
	double sig_dst_im[sig_1_sz / 2] = {};

	calc_sig_dft(sig_1, sig_dst_real, sig_dst_im, sig_1_sz);

	graph_signal(std::vector<double>(sig_1, sig_1 + sig_1_sz), "Input Signal", "c-");
	graph_signal(std::vector<double>(sig_dst_real, sig_dst_real + sig_1_sz / 2), "Real Signal", "c-");
	graph_signal(std::vector<double>(sig_dst_im, sig_dst_im + sig_1_sz / 2), "Imaginary Signal", "c-");
}

//#include "vec_util.h" //alternative to vector conversion found here

void dft_using_std_complex()
{
	const std::vector<double> vectorized_sig(sig_1, sig_1 + sig_1_sz);
	std::vector<std::complex<double>> input;
	convert_double_to_complex(vectorized_sig, input, NumberType::REAL);

	const std::vector<std::complex<double>> output = dft_calc(input);
	//Without this we get the same pattern reversed for the remaining sinusoids (we only need N/2)
	std::vector<double> res_real(output.size() / 2);
	std::vector<double> res_im(output.size() / 2);

	for (int i = 0; i < output.size() / 2; i++)
	{
		res_real[i] = output[i].real();
		res_im[i] = output[i].imag();
	}

	graph_signal(vectorized_sig , "Input Signal", "c-");
	graph_signal(res_real, "Real Signal", "c-");
	graph_signal(res_im, "Imaginary Signal", "c-");

	//Need full components to generate the original signal
	std::vector<double> res_real_full(output.size());
	std::vector<double> res_imag_full(output.size());
	for (int i = 0; i < output.size(); i++)
	{
		res_real_full[i] = output[i].real();
		res_imag_full[i] = output[i].imag();
	}

	//Convert back using idft
	std::vector<std::complex<double>> combined = merge_to_complex(res_real_full, res_imag_full);
	const std::vector<double> original_signal = idft_calc(combined);
	graph_signal(original_signal, "Inverse DFT (Size N Components)", "r-");

	//It is worth noting that the N/2 version produces a cleaned version of the original signal
	std::vector<std::complex<double>> half_combined = merge_to_complex(res_real, res_im);
	const std::vector<double> cleaned_signal = idft_calc(half_combined);
	graph_signal(cleaned_signal, "Inverse DFT (Size Half N Components)", "r-");

	const std::vector<double> mag = dft_mag(half_combined);
	graph_signal(mag, "DFT Magnitudes", "g-");
}

//Echocardiogram
void ekg_example()
{
	const std::vector<double> ekg(ekg_signal, ekg_signal + ekg_size);
	graph_signal(ekg, "EKG", "r-");

	std::vector<std::complex<double>> input;
	convert_double_to_complex(ekg, input, NumberType::REAL);

	dft_calc(input);

	const std::vector<std::complex<double>> output = dft_calc(input);

	//Without this we get the same pattern reversed for the remaining sinusoids (we only need N/2)
	std::vector<double> res_real(output.size() / 2);
	std::vector<double> res_im(output.size() / 2);

	for (int i = 0; i < output.size() / 2; i++)
	{
		res_real[i] = output[i].real();
		res_im[i] = output[i].imag();
	}

	graph_signal(res_real, "EKG Real", "c-");
	graph_signal(res_im, "EKG Imaginary", "c-");

	//Need full components to generate the original signal
	std::vector<double> res_real_full(output.size());
	std::vector<double> res_imag_full(output.size());
	for (int i = 0; i < output.size(); i++)
	{
		res_real_full[i] = output[i].real();
		res_imag_full[i] = output[i].imag();
	}

	//Convert back using idft
	std::vector<std::complex<double>> combined = merge_to_complex(res_real_full, res_imag_full);
	const std::vector<double> original_signal = idft_calc(combined);
	graph_signal(original_signal, "EKG Inverse DFT (Size N Components)", "r-");

	std::vector<std::complex<double>> half_combined = merge_to_complex(res_real, res_im);
	const std::vector<double> cleaned_signal = idft_calc(half_combined);
	graph_signal(cleaned_signal, "EKG Inverse DFT (Size Half N Components)", "r-");

	const std::vector<double> mag = dft_mag(half_combined);
	graph_signal(mag, "EKG DFT Magnitudes", "g-");
}

int main()
{
	dft_using_std_complex();

	return 0;
}