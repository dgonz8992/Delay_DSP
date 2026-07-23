//
// Created by David Gonzalez on 7/21/26.
//

#include "Delay.h"

void Delay::prepare(double sampleRate, const int numChannels)
{
    auto totalDelaySamples = sampleRate * 2.0;
    delayBuffer.setSize(numChannels, static_cast<int>(totalDelaySamples));
    delayBuffer.clear();

    delayBufferSize = delayBuffer.getNumSamples();
}

void Delay::fillBuffer(juce::AudioBuffer<float>& buffer, int channel, float feedbackAmount)
{
    if (channel >= delayBuffer.getNumChannels())
        return;

    auto bufferSize = buffer.getNumSamples();

    if (delayBufferSize > bufferSize + writePosition)
    {
        delayBuffer.copyFromWithRamp(channel, writePosition, buffer.getWritePointer(channel),
                            bufferSize, feedbackAmount, feedbackAmount);
    }
    else
    {
        auto numSamplesToEnd = delayBufferSize - writePosition;
        delayBuffer.copyFromWithRamp(channel, writePosition, buffer.getWritePointer(channel),
                                        numSamplesToEnd, feedbackAmount, feedbackAmount);

        auto numSamplesAtStart = bufferSize - numSamplesToEnd;
        delayBuffer.copyFromWithRamp(channel, 0, buffer.getWritePointer(channel),
                                        numSamplesAtStart, feedbackAmount, feedbackAmount);
    }
}

void Delay::readFromBuffer(juce::AudioBuffer<float> &buffer, int channel, double sampleRate, float rate)
{

    auto bufferSize = buffer.getNumSamples();
    auto readPosition = static_cast<int>(writePosition - sampleRate * (rate/1000.0f));

    if (readPosition < 0)
        readPosition += delayBufferSize;

    if (readPosition + bufferSize < delayBufferSize)
    {
        buffer.addFromWithRamp(channel, 0, delayBuffer.getReadPointer(channel, readPosition),
                    bufferSize, currentGain, targetGain);
    }
    else
    {
        auto numSamplesToEnd = delayBufferSize - readPosition;
        auto numSamplesAtStart = bufferSize - numSamplesToEnd;

        float progress = static_cast<float>(numSamplesToEnd) / static_cast<float>(bufferSize);
        auto midGain = currentGain + (targetGain - currentGain) * progress;

        buffer.addFromWithRamp(channel, 0, delayBuffer.getReadPointer(channel, readPosition),
                                numSamplesToEnd, currentGain, midGain);

        buffer.addFromWithRamp(channel, numSamplesToEnd , delayBuffer.getReadPointer(channel, 0),
                                numSamplesAtStart, midGain, targetGain);

    }

   currentGain = targetGain;
}

void Delay::updateWritePosition(juce::AudioBuffer<float>& buffer)
{
        auto bufferSize = buffer.getNumSamples();

        writePosition += bufferSize;
        writePosition %= delayBufferSize;
}