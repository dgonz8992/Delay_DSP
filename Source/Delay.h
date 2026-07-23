//
// Created by David Gonzalez on 7/21/26.
//

#ifndef DELAY_DSP_DELAY_H
#define DELAY_DSP_DELAY_H

#include "juce_audio_basics/juce_audio_basics.h"

class Delay
{
public:
    void prepare(double sampleRate, const int numChannels);

    void fillBuffer(juce::AudioBuffer<float>& buffer, int channel, float feedback);
    void readFromBuffer(juce::AudioBuffer<float>& buffer, int channel, double sampleRate, float rate);
    void updateWritePosition(juce::AudioBuffer<float>& buffer);

    void setTargetGain(float newTargetGain) { targetGain = newTargetGain; }
    void setFeedback(float newFeedbackGain) { feedbackGain = newFeedbackGain; }

private:
    juce::AudioBuffer<float> delayBuffer;
    int delayBufferSize = 0;
    int writePosition = 0;

    float targetGain = 1.0f;
    float currentGain = 1.0f;
    float feedbackGain = 0.5;

};


#endif //DELAY_DSP_DELAY_H