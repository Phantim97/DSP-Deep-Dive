/*
	OneLoneCoder.com - Simple Audio Noisy Thing
	"Allows you to simply listen to that waveform!" - @Javidx9
	License
	~~~~~~~
	Copyright (C) 2018  Javidx9
	This program comes with ABSOLUTELY NO WARRANTY.
	This is free software, and you are welcome to redistribute it
	under certain conditions; See license for details.
	Original works located at:
	https://www.github.com/onelonecoder
	https://www.onelonecoder.com
	https://www.youtube.com/javidx9
	GNU GPLv3
	https://github.com/OneLoneCoder/videos/blob/master/LICENSE
	From Javidx9 :)
	~~~~~~~~~~~~~~~
	Hello! Ultimately I don't care what you use this for. It's intended to be
	educational, and perhaps to the oddly minded - a little bit of fun.
	Please hack this, change it and use it in any way you see fit. You acknowledge
	that I am not responsible for anything bad that happens as a result of
	your actions. However this code is protected by GNU GPLv3, see the license in the
	github repo. This means you must attribute me if you use it. You can view this
	license here: https://github.com/OneLoneCoder/videos/blob/master/LICENSE
	Cheers!
	Author
	~~~~~~
	Twitter: @javidx9
	Blog: www.onelonecoder.com
	Versions
	~~~~~~~~
	1.0 - 14/01/17
	- Controls audio output hardware behind the scenes so you can just focus
	  on creating and listening to interesting waveforms.
	- Currently MS Windows only
	Documentation
	~~~~~~~~~~~~~
	See video: https://youtu.be/tgamhuQnOkM
	This will improve as it grows!
*/


#pragma once

#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <algorithm>

#pragma comment(lib, "winmm.lib")

#include <Windows.h>

namespace olc
{
	const double pi = 2.0 * acos(0.0);
}

template<class T>
class olcNoiseMaker
{
private:
	double(*user_function_)(double);

	unsigned int n_sample_rate_;
	unsigned int n_channels_;
	unsigned int n_block_count_;
	unsigned int n_block_samples_;
	unsigned int n_block_current_;

	T* ptr_block_memory_;
	WAVEHDR* ptr_wave_headers_;
	HWAVEOUT hw_device_;

	std::thread thread_;
	std::atomic<bool> ready_;
	std::atomic<unsigned int> n_block_free_;
	std::condition_variable cv_block_not_zero_;
	std::mutex mux_block_nz_; //block not zero

	std::atomic<double> global_time_;

	// Handler for soundcard request for more data
	void waveOutProc(HWAVEOUT hWaveOut, UINT uMsg, DWORD dwParam1, DWORD dwParam2)
	{
		if (uMsg != WOM_DONE)
		{
			return;
		}

		n_block_free_++;
		std::unique_lock<std::mutex> lm(mux_block_nz_);
		cv_block_not_zero_.notify_one();
	}

	// Static wrapper for sound card handler
	static void CALLBACK waveOutProcWrap(HWAVEOUT hWaveOut, UINT uMsg, DWORD dwInstance, DWORD dwParam1, DWORD dwParam2)
	{
		((olcNoiseMaker*)dwInstance)->waveOutProc(hWaveOut, uMsg, dwParam1, dwParam2);
	}

	// Main thread. This loop responds to requests from the soundcard to fill 'blocks'
	// with audio data. If no requests are available it goes dormant until the sound
	// card is ready for more data. The block is fille by the "user" in some manner
	// and then issued to the soundcard.
	void MainThread()
	{
		global_time_ = 0.0;
		const double time_step = 1.0 / static_cast<double>(n_sample_rate_);

		// Goofy hack to get maximum integer for a type at run-time
		T max_sample = static_cast<T>(pow(2, (sizeof(T) * 8) - 1)) - 1;
		const double d_max_sample = static_cast<double>(max_sample);

		while (ready_)
		{
			// Wait for block to become available
			if (n_block_free_ == 0)
			{
				std::unique_lock<std::mutex> lm(mux_block_nz_);
				cv_block_not_zero_.wait(lm);
			}

			// Block is here, so use it
			n_block_free_--;
			std::cout << "Block Free: " << n_block_free_ << '\n';

			// Prepare block for processing
			if (ptr_wave_headers_[n_block_current_].dwFlags & WHDR_PREPARED)
			{
				waveOutUnprepareHeader(hw_device_, &ptr_wave_headers_[n_block_current_], sizeof(WAVEHDR));
			}

			T new_sample = 0;
			const int current_block = n_block_current_ * n_block_samples_;

			for (unsigned int n = 0; n < n_block_samples_; n++)
			{
				// User Process
				if (user_function_ == nullptr)
				{
					new_sample = static_cast<T>(clip(UserProcess(global_time_), 1.0) * d_max_sample);
				}
				else
				{
					new_sample = static_cast<T>(clip(user_function_(global_time_), 1.0) * d_max_sample);
				}

				ptr_block_memory_[current_block + n] = new_sample;
				//previous_sample = new_sample;
				global_time_ = global_time_ + time_step;
			}

			// Send block to sound device
			waveOutPrepareHeader(hw_device_, &ptr_wave_headers_[n_block_current_], sizeof(WAVEHDR));
			waveOutWrite(hw_device_, &ptr_wave_headers_[n_block_current_], sizeof(WAVEHDR));
			n_block_current_++;
			n_block_current_ %= n_block_count_;
		}
	}

public:
	olcNoiseMaker(const std::string output_dev, const unsigned int sample_rate = 44100, const unsigned int channels = 1, const unsigned int blocks = 8, const unsigned int block_samples = 512)
	{
		Create(output_dev, sample_rate, channels, blocks, block_samples);
	}

	~olcNoiseMaker()
	{
		Destroy();
	}

	bool Create(const std::string& output_dev, const unsigned int sample_rate = 44100, const unsigned int channels = 1, const unsigned int blocks = 8, const unsigned int block_samples = 512)
	{
		ready_ = false;
		n_sample_rate_ = sample_rate;
		n_channels_ = channels;
		n_block_count_ = blocks;
		n_block_samples_ = block_samples;
		n_block_free_ = n_block_count_;
		n_block_current_ = 0;
		ptr_block_memory_ = nullptr;
		ptr_wave_headers_ = nullptr;

		user_function_ = nullptr;

		// Validate device
		std::vector<std::string> devices = Enumerate();
		const std::vector<std::string>::iterator d = std::find(devices.begin(), devices.end(), output_dev);
		if (d != devices.end())
		{
			// Device is available
			const int device_id = std::distance(devices.begin(), d);
			WAVEFORMATEX wave_format;
			wave_format.wFormatTag = WAVE_FORMAT_PCM;
			wave_format.nSamplesPerSec = n_sample_rate_;
			wave_format.wBitsPerSample = sizeof(T) * 8;
			wave_format.nChannels = n_channels_;
			wave_format.nBlockAlign = (wave_format.wBitsPerSample / 8) * wave_format.nChannels;
			wave_format.nAvgBytesPerSec = wave_format.nSamplesPerSec * wave_format.nBlockAlign;
			wave_format.cbSize = 0;

			// Open Device if valid
			if (waveOutOpen(&hw_device_, device_id, &wave_format, (DWORD_PTR)waveOutProcWrap, (DWORD_PTR)this, CALLBACK_FUNCTION) != S_OK)
			{
				return Destroy();
			}
		}

		// Allocate Wave|Block Memory
		ptr_block_memory_ = new T[n_block_count_ * n_block_samples_];
		if (ptr_block_memory_ == nullptr)
		{
			return Destroy();
		}
		ZeroMemory(ptr_block_memory_, sizeof(T) * n_block_count_ * n_block_samples_);

		ptr_wave_headers_ = new WAVEHDR[n_block_count_];
		if (ptr_wave_headers_ == nullptr)
		{
			return Destroy();
		}
		ZeroMemory(ptr_wave_headers_, sizeof(WAVEHDR) * n_block_count_);

		// Link headers to block memory
		for (unsigned int n = 0; n < n_block_count_; n++)
		{
			ptr_wave_headers_[n].dwBufferLength = n_block_samples_ * sizeof(T);
			ptr_wave_headers_[n].lpData = (LPSTR)(ptr_block_memory_ + (n * n_block_samples_));
		}

		ready_ = true;

		thread_ = std::thread(&olcNoiseMaker::MainThread, this);

		// Start the ball rolling
		std::unique_lock<std::mutex> lm(mux_block_nz_);
		cv_block_not_zero_.notify_one();

		return true;
	}

	bool Destroy()
	{
		return false;
	}

	void Stop()
	{
		ready_ = false;
		thread_.join();
	}

	// Override to process current sample
	virtual double UserProcess(double d_time)
	{
		return 0.0;
	}

	double GetTime()
	{
		return global_time_;
	}

public:
	static std::vector<std::string> Enumerate()
	{
		const int n_device_count = waveOutGetNumDevs();
		std::vector<std::string> s_devices;
		WAVEOUTCAPS woc;
		for (int n = 0; n < n_device_count; n++)
		{
			if (waveOutGetDevCaps(n, &woc, sizeof(WAVEOUTCAPS)) == S_OK)
			{
				s_devices.push_back(woc.szPname);
			}
		}
		return s_devices;
	}

	void SetUserFunction(double(*func)(double))
	{
		user_function_ = func;
	}

	double clip(const double d_sample, const double d_max) const
	{
		if (d_sample >= 0.0)
		{
			return fmin(d_sample, d_max);
		}

		return fmax(d_sample, -d_max);
	}
};