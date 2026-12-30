#pragma once

#include <array>
#include <cmath>

/** 動作確認用の単音の音源。最後に押した鍵盤を優先する。 */
class TestTone
{
public:
    void prepare (double newSampleRate)
    {
        sampleRate = newSampleRate;
        levelStep = static_cast<float> (1.0 / (0.01 * sampleRate)); // 10ms で立ち上がり・消音
        reset();
    }

    void reset()
    {
        order.fill (0);
        counter = 0;
        currentNote = -1;
        phase = 0.0;
        level = 0.0f;
    }

    void noteOn (int note)
    {
        if (! isValid (note))
            return;

        order[static_cast<size_t> (note)] = ++counter;
        currentNote = note;
        updatePitch();
    }

    void noteOff (int note)
    {
        if (! isValid (note))
            return;

        order[static_cast<size_t> (note)] = 0;

        if (note != currentNote)
            return;

        currentNote = -1;
        unsigned newest = 0;

        for (int i = 0; i < 128; ++i)
        {
            if (order[static_cast<size_t> (i)] > newest)
            {
                newest = order[static_cast<size_t> (i)];
                currentNote = i;
            }
        }

        if (currentNote >= 0)
            updatePitch(); // 消音中は音程を保つ
    }

    void allNotesOff()
    {
        order.fill (0);
        currentNote = -1;
    }

    float nextSample()
    {
        const float target = currentNote >= 0 ? 1.0f : 0.0f;

        if (level < target)
            level = std::fmin (target, level + levelStep);
        else if (level > target)
            level = std::fmax (target, level - levelStep);

        if (level <= 0.0f)
            return 0.0f;

        const double tone = std::sin (phase) + 0.25 * std::sin (2.0 * phase);

        phase += phaseStep;
        if (phase >= twoPi)
            phase -= twoPi;

        return static_cast<float> (0.2 * tone) * level;
    }

private:
    static constexpr double twoPi = 6.283185307179586;

    static bool isValid (int note) { return note >= 0 && note < 128; }

    void updatePitch()
    {
        const double frequency = 440.0 * std::pow (2.0, (currentNote - 69) / 12.0);
        phaseStep = twoPi * frequency / sampleRate;
    }

    double sampleRate = 44100.0, phase = 0.0, phaseStep = 0.0;
    float level = 0.0f, levelStep = 0.001f;
    std::array<unsigned, 128> order {};
    unsigned counter = 0;
    int currentNote = -1;
};
