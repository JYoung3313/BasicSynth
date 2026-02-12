// Copyright 2026 <Justin Young>
// Software useage is from JUCE
// Some of the code is writen by gemini but changed as personalization for better code.

/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "JuceHeader.h"
#include <juce_dsp/juce_dsp.h>

//==============================================================================
BasicSynthAudioProcessor::BasicSynthAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

BasicSynthAudioProcessor::~BasicSynthAudioProcessor()
{
}

//==============================================================================
const juce::String BasicSynthAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool BasicSynthAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool BasicSynthAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool BasicSynthAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double BasicSynthAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int BasicSynthAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int BasicSynthAudioProcessor::getCurrentProgram()
{
    return 0;
}

void BasicSynthAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String BasicSynthAudioProcessor::getProgramName (int index)
{
    return {};
}

void BasicSynthAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void BasicSynthAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    //// updates the angleDelta for a specific frequency (e.g. 440Hz = A4)
    //auto cyclesPerSample = 440.0 / currentSampleRate;
    //angleDelta1 = cyclesPerSample * 2.0 * juce::MathConstants<double>::pi;


    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    // 1. Prepare the filter
    lowPassFilter.prepare(spec);

    // 2. Set the Type (Note the new Enum location)
    lowPassFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);

    // 3. Set the parameters DIRECTLY on the filter
    lowPassFilter.setCutoffFrequency(cutoffFrequency);
    lowPassFilter.setResonance(resonance);
}

void BasicSynthAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool BasicSynthAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

// Delta for A Chord
void BasicSynthAudioProcessor::calculateChordDeltas(double f1, double f2, double f3, double& d1, double& d2, double& d3) {
    double factor = 2.0 * juce::MathConstants<double>::pi / currentSampleRate;
    d1 = f1 * factor;
    d2 = f2 * factor;
    d3 = f3 * factor;
}



float BasicSynthAudioProcessor::squareWave(auto currentAngle) {

    float squareSample = (currentAngle < juce::MathConstants<double>::pi) ? 1.0f : -1.0f;

    return squareSample;
}

void BasicSynthAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{


    // 1. Get the pointers to the audio arrays for left (0) and right (1) speakers
    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getWritePointer(1);

    // Calculate Deltas
    
    calculateChordDeltas(frequency, 277.18, 329.63, angleDelta1, angleDelta2, angleDelta3);

    //angleDelta1 = ((frequency)  / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi;  // A
    ////angleDelta2 = ((frequency * 0.629954545) / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi;
    //angleDelta2 = ((277.18) / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // c#
    //angleDelta3 = ((329.63) / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // E

    // Calculate Deltas for C Chord
    calculateChordDeltas(261.60, 329.63, 391.995, angleDeltaC1, angleDeltaC2, angleDeltaC3);

    
    //angleDeltaC1 = (261.60 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi;  // C
    //angleDeltaC2 = ((329.63) / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // E
    //angleDeltaC3 = ((391.995) / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // G

    // Deltas for F
    calculateChordDeltas(349.228, 440.00, 261.60, angleDeltaF1, angleDeltaF2, angleDeltaF2);


    //angleDeltaF1 = (349.228 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi;  // F4
    //angleDeltaF2 = (440 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // A4
    //angleDeltaF2 = (261.6 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // C3

    // Deltas for G
    calculateChordDeltas(391.995, 493.88, 293.665, angleDeltaG1, angleDeltaG2, angleDeltaG3);



    //angleDeltaG1 = (391.995 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi;  // G4
    //angleDeltaG2 = (493.88 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // B4
    //angleDeltaG2 = (293.665 / currentSampleRate) * 2.0 * juce::MathConstants<double>::pi; // D4



    // 2. Loop through every sample in this block
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        // Calculate the sine value for the current angle
        // We use 0.125f to lower the volume so it doesn't blow your ears out!
       /* auto sample1 = std::sin(currentAngle1);
        auto sample2 = std::sin(currentAngle2);
        auto sample3 = std::sin(currentAngle3);*/

        // Samples for C Chord
        /*auto sampleC1 = std::sin(currentAngleC1);
        auto sampleC2 = std::sin(currentAngleC2);
        auto sampleC3 = std::sin(currentAngleC3);*/

        // Samples for F Chord
        //auto sampleF1 = std::sin(currentAngleF1);


        // Squared Sin Samples A Chord
        auto squaredSinA = squareWave(currentAngle1);
        auto squaredSinCsh = squareWave(currentAngle2);
        auto squaredSinE = squareWave(currentAngle3);

        // Squared Sin Samples C Chord
        auto squaredSinC1 = squareWave(currentAngleC1);
        auto squaredSinC2 = squareWave(currentAngleC2);
        auto squaredSinC3 = squareWave(currentAngleC3);

        // Squared Sin Samples F Chord
        auto squaredSinF1 = squareWave(currentAngleF1);
        auto squaredSinF2 = squareWave(currentAngleF2);
        auto squaredSinF3 = squareWave(currentAngleF3);

        // Squared Sin Sampels G Chord
        auto squaredSinG1 = squareWave(currentAngleG1);
        auto squaredSinG2 = squareWave(currentAngleG2);
        auto squaredSinG3 = squareWave(currentAngleG3);



        // Mixing the samples together (summing)
        // We multiply by a small gain to keep it from clipping
        //auto mixedSample = (sample1 + sample2 + sample3 + sampleC1 + sampleC2 + sampleC3 + sampleF1) * 0.05f;
        //auto mixedSample = (squaredSinA + squaredSinCsh + squaredSinE + squaredSinC1 + squaredSinC2 + squaredSinC3 + squaredSinF1 + squaredSinF2 + squaredSinF3) * 0.5f;

        auto mixedSample = (squaredSinA + squaredSinCsh + squaredSinE) * 0.5f;
        //auto mixedSample = (squaredSinC1 + squaredSinC2 + squaredSinC3) * 0.5f;
        //auto mixedSample = (squaredSinC1 + squaredSinC2 + squaredSinC3 + squaredSinF1 + squaredSinF2 + squaredSinF3) * 0.5f;

        //auto mixedSample = (squaredSinG1 + squaredSinG2 + squaredSinG3) * 0.5f;

        // Driver pedal. (Pre-Gain) Can Use: softDrive, maxDrive, hardDrive
        float drivenSample = mixedSample * softDrive;

        //  APPLY HARD CLIPPING
        //  This chops the signal at -clipThreshold and +clipThreshold
        float clippedSample = std::clamp(drivenSample, -clipThreshold, clipThreshold);

        //  Apply Soft Clipping(The "Saturator")
        //  Using std::tanh is a classic trick for warm, analog-style distortion
        //  It smoothly curves any value to stay between -1.0 and 1.0
        // ________softClipping______________ 
        // float distortedSample = std::tanh(drivenSample);

        //  Normalized Output(Optional but recommended)
        //  Because we chopped the signal, it might be quieter. 
        //  We can "make up" the volume so it hits 1.0 again.
        float finalOutput = clippedSample / clipThreshold;

        leftChannel[sample] = finalOutput;
        rightChannel[sample] = finalOutput;
        
        // 4. Update all angles
        currentAngle1 += angleDelta1;
        currentAngle2 += angleDelta2;
        currentAngle3 += angleDelta3;

        currentAngleC1 += angleDeltaC1;
        currentAngleC2 += angleDeltaC2;
        currentAngleC3 += angleDeltaC3;

        currentAngleF1 += angleDeltaF1;
        currentAngleF2 += angleDeltaF2;
        currentAngleF3 += angleDeltaF3;

        currentAngleG1 += angleDeltaG1;
        currentAngleG2 += angleDeltaG2;
        currentAngleG3 += angleDeltaG3;

        // Wrap the angle around 2*PI to keep numbers steady
        // Reset angles if they exceed 2PI
        if (currentAngle1 >= 2.0 * juce::MathConstants<double>::pi) currentAngle1 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngle2 >= 2.0 * juce::MathConstants<double>::pi) currentAngle2 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngle3 >= 2.0 * juce::MathConstants<double>::pi) currentAngle3 -= 2.0 * juce::MathConstants<double>::pi;

        if (currentAngleC1 >= 2.0 * juce::MathConstants<double>::pi) currentAngleC1 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngleC2 >= 2.0 * juce::MathConstants<double>::pi) currentAngleC2 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngleC3 >= 2.0 * juce::MathConstants<double>::pi) currentAngleC3 -= 2.0 * juce::MathConstants<double>::pi;

        if (currentAngleF1 >= 2.0 * juce::MathConstants<double>::pi) currentAngleF1 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngleF2 >= 2.0 * juce::MathConstants<double>::pi) currentAngleF2 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngleF3 >= 2.0 * juce::MathConstants<double>::pi) currentAngleF3 -= 2.0 * juce::MathConstants<double>::pi;

        if (currentAngleG1 >= 2.0 * juce::MathConstants<double>::pi) currentAngleG1 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngleG2 >= 2.0 * juce::MathConstants<double>::pi) currentAngleG2 -= 2.0 * juce::MathConstants<double>::pi;
        if (currentAngleG3 >= 2.0 * juce::MathConstants<double>::pi) currentAngleG3 -= 2.0 * juce::MathConstants<double>::pi;
    }

    // 1. Update filter with current slider values
    lowPassFilter.setCutoffFrequency(cutoffFrequency);
    lowPassFilter.setResonance(resonance);

    // 2. Wrap the buffer we just filled into a DSP block
    juce::dsp::AudioBlock<float> block(buffer);

    // 3. Process the entire block through the filter
    juce::dsp::ProcessContextReplacing<float> context(block);
    lowPassFilter.process(context);
}

//==============================================================================
bool BasicSynthAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* BasicSynthAudioProcessor::createEditor()
{
    return new BasicSynthAudioProcessorEditor (*this);
}

//==============================================================================
void BasicSynthAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void BasicSynthAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BasicSynthAudioProcessor();
}
