#include "TestTone.h"

#include <cstdio>
#include <vector>

static int failures = 0;

static void check (bool ok, const char* name)
{
    std::printf ("%s: %s\n", ok ? "OK" : "FAIL", name);
    failures += ok ? 0 : 1;
}

static std::vector<float> render (TestTone& tone, int n)
{
    std::vector<float> out (static_cast<size_t> (n));
    for (auto& s : out)
        s = tone.nextSample();
    return out;
}

static double frequencyOf (const std::vector<float>& x, double sampleRate)
{
    int crossings = 0;
    for (size_t i = 1; i < x.size(); ++i)
        crossings += (x[i - 1] < 0.0f && x[i] >= 0.0f) ? 1 : 0;
    return crossings * sampleRate / static_cast<double> (x.size());
}

static float peakOf (const std::vector<float>& x)
{
    float peak = 0.0f;
    for (auto s : x)
        peak = std::fmax (peak, std::fabs (s));
    return peak;
}

int main()
{
    for (double sr : { 44100.0, 48000.0, 96000.0 })
    {
        const int second = static_cast<int> (sr);
        TestTone t;
        t.prepare (sr);

        check (peakOf (render (t, 1000)) == 0.0f, "silent before any note");

        t.noteOn (69);
        auto a = render (t, second);
        check (std::fabs (frequencyOf (a, sr) - 440.0) < 2.0, "A = 440 Hz");
        check (peakOf (a) > 0.1f && peakOf (a) < 0.5f, "sensible level");

        t.noteOn (81);
        check (std::fabs (frequencyOf (render (t, second), sr) - 880.0) < 2.0, "last note wins");
        t.noteOff (81);
        check (std::fabs (frequencyOf (render (t, second), sr) - 440.0) < 2.0, "returns to held note");

        t.noteOff (69);
        render (t, second / 50);
        check (peakOf (render (t, 1000)) == 0.0f, "silent after release");

        t.noteOn (-1);
        t.noteOn (128);
        check (peakOf (render (t, 1000)) == 0.0f, "ignores invalid notes");
    }

    return failures == 0 ? 0 : 1;
}
