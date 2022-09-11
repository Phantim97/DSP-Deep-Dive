#include <corecrt_math_defines.h>
#include <iostream>
#include "olcNoiseMaker.h"
typedef double FTYPE;
std::atomic<double> g_freq = 0.0;

namespace synth
{
	double w(const double hz)
	{
		return hz * 2.0 * olc::pi;
	}

	struct Note
	{
		int id = 0; //Position in scale
		FTYPE on = 0.0; //on time
		FTYPE off = 0.0;
		bool active = false;
		int channel = 0;
	};

	constexpr int g_scale_default = 0;

	FTYPE scale(const int note_id, const int scale_id=synth::g_scale_default)
	{
		const double twelfth_root_of_2 = std::pow(2.0, 1.0 / 12.0); //divides up octave

		switch (scale_id)
		{
		case g_scale_default:
			return 256 * std::pow(twelfth_root_of_2, note_id);
		}
	}

	enum class Oscillator
	{
		sine,
		square,
		triangle,
		sawtooth_analog, //warmer, slower
		sawtooth_optimized, //harsher, faster
		noise,
		easy_chord,
		custom
	};

	double osc(const double hz, const double time, const Oscillator osc, const double lfo_hz = 0.0, const double lfo_amplitude = 0.0)
	{
		const double freq_modulation = lfo_amplitude * hz * sin(synth::w(lfo_hz) * time); //Low frequency 1hz modulation wave
		const double frequency = synth::w(hz) * time;

		switch (osc)
		{
		case Oscillator::sine:
			return sin(frequency + freq_modulation);
		case Oscillator::square:
			return sin(frequency + freq_modulation) > 0.0 ? 1.0 : -1.0;
		case Oscillator::triangle:
			return asin(sin(frequency + freq_modulation) * 2.0 / olc::pi);
		case Oscillator::sawtooth_analog:
		{
			double output = 0.0;

			//10 sine waves
			for (double n = 1.0; n < 100.0; n++)
			{
				output += sin(n * (frequency + freq_modulation)) / n;
			}

			return output * (2.0 / olc::pi);
		}
		case Oscillator::sawtooth_optimized:
			return (2.0 / olc::pi) * (hz * olc::pi * fmod(time, 1.0 / hz) - (olc::pi / 2.0));
		case Oscillator::noise:
			return 2.0 * (rand() / RAND_MAX) - 1.0;
		case Oscillator::custom:
			return sin((frequency + freq_modulation) * M_E) + cos(frequency + freq_modulation) * tan(frequency + freq_modulation);
		default:
			return 0.0;
		}
	}

	class Envelope
	{
	public:
		virtual FTYPE amplitude(const FTYPE time, const FTYPE time_on, const FTYPE time_off) = 0;
	};

	//Attack Decay Sustain Release (ADSR)
	class EnvelopeADSR : public Envelope
	{
	private:
		double attack_time_ = 0.10; // 10ms
		double decay_time_ = 0.01;
		double start_amplitude_ = 1.0;
		double sustain_amplitude_ = 0.8;
		double release_time_ = 0.02;
		//double trigger_on_time_ = 0.0;
		//double trigger_off_time_ = 0.0;
		//double note_on_ = false;

	public:
		EnvelopeADSR()
		{
		}

		EnvelopeADSR(const double attack, const double decay, const double st_amp, const double sus_amp, const double rel_time)
		{
			attack_time_ = attack;
			decay_time_ = decay;
			start_amplitude_ = st_amp;
			sustain_amplitude_ = sus_amp;
			release_time_ = rel_time;
		}

		void set_properties(const double attack, const double decay, const double st_amp, const double sus_amp, const double rel_time)
		{
			attack_time_ = attack;
			decay_time_ = decay;
			start_amplitude_ = st_amp;
			sustain_amplitude_ = sus_amp;
			release_time_ = rel_time;
		}

		FTYPE amplitude(const double time, const FTYPE time_on, const FTYPE time_off) override
		{
			FTYPE amplitude = 0.0;

			if (time_on > time_off) //note is on
			{
				FTYPE lifetime = time - time_on;

				if (lifetime <= attack_time_)
				{
					amplitude = (lifetime / attack_time_) * start_amplitude_;
				}

				if (lifetime > attack_time_ && lifetime <= (attack_time_ + decay_time_))
				{
					amplitude = ((lifetime - attack_time_) / decay_time_) * (sustain_amplitude_ - start_amplitude_) + start_amplitude_;
				}

				if (lifetime > (attack_time_ + decay_time_))
				{
					amplitude = sustain_amplitude_;
				}
			}
			else //Note is off
			{
				FTYPE release_amplitude = 0.0;
				const FTYPE lifetime = time_off - time_on;

				if (lifetime <= attack_time_)
				{
					release_amplitude = (lifetime / attack_time_) * start_amplitude_;
				}

				if (lifetime > attack_time_ && lifetime <= (attack_time_ + decay_time_))
				{
					release_amplitude = ((lifetime - attack_time_) / decay_time_) * (sustain_amplitude_ - start_amplitude_) + start_amplitude_;
				}

				if (lifetime > attack_time_ + decay_time_)
				{
					release_amplitude = sustain_amplitude_;
				}

				amplitude = ((time - time_off) / release_time_) * (0.0 - release_amplitude) + release_amplitude;
			}

			//Negative check
			if (amplitude <= 0.00)
			{
				amplitude = 0.0;
			}

			return amplitude;
		}
	};

	FTYPE env(const FTYPE time, Envelope& env, const FTYPE time_on, const FTYPE time_off)
	{
		return env.amplitude(time, time_on, time_off);
	}

	class Instrument
	{
	protected:
		FTYPE volume_ = 1.0;
		EnvelopeADSR env_;
	public:
		virtual double sound(const FTYPE time, const synth::Note n, bool& note_finished) = 0;

		void set_volume(const FTYPE volume)
		{
			if (volume < 0.0)
			{
				volume_ = 0.0;
			}

			volume_ = volume;
		}
	};

	class Harmonica : public Instrument
	{
	public:
		Harmonica()
		{
			volume_ = 1.0;
			env_.set_properties(0.05, 1.0, 1.0, 0.95, 0.1);
		}

		double sound(const FTYPE time, const synth::Note n, bool& note_finished) override
		{
			const FTYPE amplitude = synth::env(time, env_, n.on, n.off);

			if (amplitude <= 0.0)
			{
				note_finished = true;
			}

			const FTYPE sound = 1.00 * synth::osc(n.on - time, synth::scale(n.id), synth::Oscillator::square, 5.0, 0.001)
				+ 0.50 * synth::osc(n.on - time, synth::scale(n.id + 12), synth::Oscillator::square)
				+ 0.05 * synth::osc(n.on - time, synth::scale(n.id + 24), synth::Oscillator::noise);

			return amplitude * sound * volume_;
		}
	};

	class Bell8 : public Instrument
	{
	public:
		Bell8()
		{
			env_.set_properties(0.01, 0.5, 1.0, 0.8, 1.0);
		}

		FTYPE sound(const FTYPE time, const synth::Note n, bool &note_finished) override
		{
			const FTYPE amplitude = synth::env(time, env_, n.on, n.off);

			if (amplitude <= 0.0)
			{
				note_finished = true;
			}

			const FTYPE sound = 1.00 * synth::osc(synth::scale(n.id), n.on - time, synth::Oscillator::square, 5.0, 0.001)
				+ 0.50 * synth::osc(synth::scale(n.id + 12), n.on - time, synth::Oscillator::sine)
				+ 0.25 * synth::osc(synth::scale(n.id + 24), n.on - time, synth::Oscillator::sine);

			return amplitude * sound * volume_;
		}
	};

	class Bell : public Instrument
	{
	public:
		Bell()
		{
			env_.set_properties(0.01, 0.5, 1.0, 0.8, 1.0);
			volume_ = 1.0;
		}

		FTYPE sound(const FTYPE time, const synth::Note n, bool& note_finished) override
		{
			const FTYPE amplitude = synth::env(time, env_, n.on, n.off);
			if (amplitude <= 0.0)
			{
				note_finished = true;
			}

			const FTYPE sound =
				+1.00 * synth::osc(synth::scale(n.id + 12),  n.on - time, Oscillator::sine, 5.0, 0.001)
				+ 0.50 * synth::osc(synth::scale(n.id + 24), n.on - time, Oscillator::sine)
				+ 0.25 * synth::osc(synth::scale(n.id + 36), n.on - time, Oscillator::sine);

			return amplitude * sound * volume_;
		}
	};

	class MyInstrument : public Instrument
	{
	public:
		MyInstrument()
		{
			env_.set_properties(0.1, 1.0, 1.0, 0.8, 0.5);
			volume_ = 1.0;
		}

		FTYPE sound(const FTYPE time, const synth::Note n, bool& note_finished) override
		{
			const FTYPE amplitude = synth::env(time, env_, n.on, n.off);
			if (amplitude <= 0.0)
			{
				note_finished = true;
			}

			const FTYPE sound =
				+1.00 * synth::osc(synth::scale(n.id), n.on - time, Oscillator::triangle)
				+ .75 * synth::osc(synth::scale(n.id + 12), n.on - time, Oscillator::custom)
				+ .5 * synth::osc(synth::scale(n.id + 24), n.on - time, Oscillator::sine);

			return amplitude * sound * volume_;
		}
	};
}

std::vector<synth::Note> note_vec;
std::mutex mux_notes;
synth::Harmonica harmonica;
synth::Bell bell;
synth::Bell8 bell8;
synth::MyInstrument mine;

typedef bool(*lambda)(synth::Note const& item);
template<class T>
void safe_remove(T& v, const lambda f)
{
	auto n = v.begin();
	while (n != v.end())
		if (!f(*n))
		{
			n = v.erase(n);
		}
		else
		{
			++n;
		}
}


double make_square(const double time)
{
	const double out = 1.0 * sin(g_freq * 2 * olc::pi * time);

	if (out > 0.0)
	{
		return 0.05;
	}

	return -0.05;
}

double make_sine(const double time)
{
	//chord
	return 0.05 * (sin(g_freq * 2 * olc::pi * time) + sin((g_freq + 40.0) * 2 * olc::pi * time));
	//single
	//return 0.05 * sin(g_freq * 2 * olc::pi * time);
}

synth::Instrument* voice = nullptr;

double make_noise(const double time)
{
	std::unique_lock<std::mutex> lk(mux_notes);
	FTYPE mixed_output = 0.0;

	for (int i = 0; i < note_vec.size(); i++)
	{
		bool note_finished = false;
		FTYPE sound = 0;
		if (note_vec[i].channel == 2)
		{
			sound = harmonica.sound(time, note_vec[i], note_finished);
		}

		if (note_vec[i].channel == 1)
		{
			sound = harmonica.sound(time, note_vec[i], note_finished) * 0.5;
		}

		mixed_output += sound;

		if (note_finished && note_vec[i].off > note_vec[i].on)
		{
			note_vec[i].active = false;
		}
	}

	safe_remove<std::vector<synth::Note>>(note_vec, [](synth::Note const& item) {return item.active; });

	return mixed_output * 0.2;
}

int main()
{
	std::cout << "Synth\n";

	// Display a keyboard
	std::cout << '\n' <<
		"|   |   |   |   |   | |   |   |   |   | |   | |   |   |   |" << '\n' <<
		"|   | 2 |   |   | 4 | | 5 |   |   | 7 | | 8 | | 9 |   |   |" << '\n' <<
		"|   |___|   |   |___| |___|   |   |___| |___| |___|   |   |__" << '\n' <<
		"|     |     |     |     |     |     |     |     |     |     |" << '\n' <<
		"|  Q  |  W  |  E  |  R  |  T  |  Y  |  U  |  I  |  O  |  P  |" << '\n' <<
		"|_____|_____|_____|_____|_____|_____|_____|_____|_____|_____|" << '\n' << '\n';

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

	////Every double in frequency moves u up one octave
	//constexpr double octave_base_freq = 110.0; //A2
	//const double twelfth_root_of_2 = std::pow(2.0, 1.0 / 12.0); //divides up octave

	char keyboard[129];
	memset(keyboard, ' ', 127);

	std::chrono::time_point<std::chrono::steady_clock> clock_old_time = std::chrono::high_resolution_clock::now();
	std::chrono::time_point<std::chrono::steady_clock> clock_real_time = std::chrono::high_resolution_clock::now();
	double elapsed_time = 0.0;

	while (1)
	{
		for (int k = 0; k < 16; k++)
		{
			short key_state = GetAsyncKeyState((unsigned char)"Q2WE4R5TY7U8I9OP"[k]);

			const double time_now = sound.GetTime();

			//Check if note already exists in currently playing notes
			mux_notes.lock();
			std::vector<synth::Note>::iterator note_found = std::find_if(note_vec.begin(), note_vec.end(),
			[&k](synth::Note const& item)
				{
					return item.id == k;
				});

			if (note_found == note_vec.end())
			{
				//Note not found in vector

				if (key_state & 0x8000)
				{
					//Key pressed, create new note
					synth::Note n;
					n.id = k;
					n.on = time_now;
					n.channel = 1;
					n.active = true;

					//Add note to vector
					note_vec.emplace_back(n);
				}
			}
			else
			{
				//Note exists in vector
				if (key_state & 0x8000)
				{
					//Key is still held
					if (note_found->off > note_found->on)
					{
						//Key has been pressed again during release phase
						note_found->on = time_now;
						note_found->active = true;
					}
				}
				else
				{
					//Key has been released
					if (note_found->off < note_found->on)
					{
						note_found->off = time_now;
					}
				}
			}

			mux_notes.unlock();
		}

		std::cout << "\rNotes: " << note_vec.size() << "   ";
	}

	return 0;
}