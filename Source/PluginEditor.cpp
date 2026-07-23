#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
        feedbackAttachment(processorRef.getState(), "feedback", feedbackSlider),
        rateAttachment(processorRef.getState(), "rate", rateSlider),
        wetAttachment(processorRef.getState(), "wet", wetSlider)
{
    juce::ignoreUnused (processorRef);
    setSize (400, 400);

    feedbackSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    feedbackSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 40, 20);

    rateSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    rateSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 55, 20);

    wetSlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    wetSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 40, 20);

    addAndMakeVisible(feedbackSlider);
    addAndMakeVisible(rateSlider);
    addAndMakeVisible(wetSlider);

    addAndMakeVisible(feedbackLabel);
    addAndMakeVisible(rateLabel);
    addAndMakeVisible(wetLabel);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::purple);
}

void AudioPluginAudioProcessorEditor::resized()
{
    feedbackSlider.setBounds(getWidth() / 2 + 100, getHeight() / 2, 100, 100);
    wetSlider.setBounds(getWidth() / 2 + 25, getHeight() / 2, 100, 100);
    rateSlider.setBounds(getWidth() / 2 - 140, getHeight() / 2, 115, 100);

    feedbackLabel.setBounds(getWidth() / 2 + 100, getHeight() / 2 - 40, 100, 20);
    wetLabel.setBounds(getWidth() / 2 + 30, getHeight() / 2 - 40, 100, 20);
    rateLabel.setBounds(getWidth() / 2 - 140, getHeight() / 2 - 40, 100, 20);

}
