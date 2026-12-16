#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_data_structures/juce_data_structures.h>

// Palette and type from the web version. Dark by default; setLight() switches every colour.
// The choice is a user preference shared by all instances (not saved in the project).
namespace Palette
{
    // panel: the plot window. ctl: buttons, menus and the readout strip.
    inline juce::Colour bg, panel, ctl, edge, edgeHi, fg, muted, trace, hold, warn, ledOff;
    inline bool light = false;
    inline int generation = 0;          // bumped on every switch, so open editors can follow

    void setLight (bool isLight);
    bool loadPreference();              // last saved choice (false = dark)
    void savePreference();
}

struct Fonts
{
    static juce::Font label (float h, bool bold = false);   // Barlow Condensed
    static juce::Font mono  (float h, bool semibold = false); // JetBrains Mono
};

class SpektreLookAndFeel : public juce::LookAndFeel_V4
{
public:
    SpektreLookAndFeel();
    void applyPalette();   // re-read Palette after a theme switch

    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override;
    juce::Font getLabelFont (juce::Label&) override;

    void drawComboBox (juce::Graphics&, int w, int h, bool down, int, int, int, int, juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool over, bool down) override;
    void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float, float,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawPopupMenuBackground (juce::Graphics&, int w, int h) override;
};

// Used only for the standalone app's window: the default title-bar buttons (dark red X,
// dark gold minimise) are hard to see on the dark title bar, so draw them in Spektre yellow.
class WindowButtonsLookAndFeel : public juce::LookAndFeel_V4
{
public:
    juce::Button* createDocumentWindowButton (int buttonType) override;
};

// Header button that switches the theme: shows a moon in the dark theme, a sun in the light one.
class ThemeButton : public juce::Button
{
public:
    ThemeButton() : juce::Button ("Theme") { setTooltip ("Switch light / dark theme"); }
    void paintButton (juce::Graphics&, bool over, bool down) override;
};
