/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
*/
class BasicSynthAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    BasicSynthAudioProcessor();
    ~BasicSynthAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    float squareWave(auto currentAngle);
    

    float frequency = 440.0f; // Default frequency

    void calculateChordDeltas(double f1, double f2, double f3, double& d1, double& d2, double& d3);

    // This is the high-quality filter object
    juce::dsp::StateVariableTPTFilter<float> lowPassFilter;
    // Parameters for out filter
    float cutoffFrequency = 1000.0f;
    float resonance = 0.707f; // Standard "flat" resonance


private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BasicSynthAudioProcessor)
    
    // Oscillator for A Chord
    // Oscillator 1
    double currentAngle1 = 0.0;
    double angleDelta1 = 0.0; // How much the angle changes per sample

    // Oscillator2
    double currentAngle2 = 0.0;
    double angleDelta2 = 0.0;

    // Oscillator3
    double currentAngle3 = 0.0;
    double angleDelta3 = 0.0;

    // Oscillator for C Chord
    double currentAngleC1 = 0.0;
    double angleDeltaC1 = 0.0; // How much the angle changes per sample

    // Oscillator2
    double currentAngleC2 = 0.0;
    double angleDeltaC2 = 0.0;

    // Oscillator3
    double currentAngleC3 = 0.0;
    double angleDeltaC3 = 0.0;

    // UPDATE LATER ----- Oscillator for F Chord
    double currentAngleF1 = 0.0;
    double angleDeltaF1 = 0.0;

    // Osillator2
    double currentAngleF2 = 0.0;
    double angleDeltaF2 = 0.0;

    // Osillator3
    double currentAngleF3 = 0.0;
    double angleDeltaF3 = 0.0;

    // Oscillator for G Chord
    double currentAngleG1 = 0.0;
    double angleDeltaG1 = 0.0;

    // Osillator 2
    double currentAngleG2 = 0.0;
    double angleDeltaG2 = 0.0;

    // Osillator 3
    double currentAngleG3 = 0.0;
    double angleDeltaG3 = 0.0;


    double currentSampleRate = 0.0;

    float softDrive = 1.0f; // 1.0 is clean, 10.0+ is very distorted
    float maxDrive = 50.0f;
    float hardDrive = 7.5f;

    float clipThreshold = 0.5f; // 1.0 is the very top; lower values = more distortion
};
