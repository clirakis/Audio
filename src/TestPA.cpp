/*
 * Compile with: g++ -g -O0 TestPA.cpp -o TestPA -lportaudio -lasound -ljack
 */
#include <iostream>
#include <cstdio>
#include <portaudio.h>
#include <alsa/asoundlib.h>
#include <jack/jack.h>

static void JackErrorHandler(const char *msg)
{
    std::cout << "Jack error message: " << msg << std::endl;
}

static void AlsaErrorHandler(
    const char* file,
    int line,
    const char* function,
    int err,
    const char* fmt, ...)
{
    // Suppress ALSA diagnostic messages.
    std::cout <<" My error: " << file << " "
	 << line << ", "
	 << function << ", "
	 << err 
	      << std::endl;
}
int main()
{
    snd_lib_error_set_handler(AlsaErrorHandler);

    jack_set_error_function(JackErrorHandler);
    jack_set_info_function(JackErrorHandler);

    PaError err = Pa_Initialize();

    // Restore default handlers.
    snd_lib_error_set_handler(nullptr);
    jack_set_error_function(nullptr);
    jack_set_info_function(nullptr);

    printf("Pa_Initialize: %d (%s)\n",
           err, Pa_GetErrorText(err));

    if (err != paNoError)
        return 1;

    PaDeviceIndex n = Pa_GetDeviceCount();

    printf("Device count: %d\n", n);
    printf("Default input: %d\n",
           Pa_GetDefaultInputDevice());
    printf("Default output: %d\n",
           Pa_GetDefaultOutputDevice());

    for (PaDeviceIndex i = 0; i < n; i++)
    {
        const PaDeviceInfo* info = Pa_GetDeviceInfo(i);

        if (!info)
            continue;

        const PaHostApiInfo* api =
            Pa_GetHostApiInfo(info->hostApi);

        printf("%2d: %-10s %-40s "
               "In: %3d Out: %3d SR: %.0f\n",
               i,
               api ? api->name : "Unknown",
               info->name,
               info->maxInputChannels,
               info->maxOutputChannels,
               info->defaultSampleRate);
    }

    err = Pa_Terminate();

    printf("Pa_Terminate: %d (%s)\n",
           err, Pa_GetErrorText(err));

    return err != paNoError;
}
