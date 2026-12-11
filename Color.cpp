#include <iostream>
#include "Color.h"
using namespace std;

// Default constructor initializes the color to black
Color::Color()
{
    m_red = 0;
    m_green = 0;
    m_blue = 0;
}

// Parameterized constructor
Color::Color(int red, int green, int blue)
{
    m_red = 0;
    m_green = 0;
    m_blue = 0;

    setRGB(red, green, blue);
}

// Updates the RGB values if they are valid
void Color::setRGB(int red, int green, int blue)
{
    if (red >= 0 && red <= 255 && green >= 0 && green <= 255 && blue >= 0 && blue <= 255)
    {
        m_red = red;
        m_green = green;
        m_blue = blue;
    }
    else
    {
        cout << "Invalid RGB values." << endl;
    }
}

// Returns the red value
int Color::getRed() const
{
    return m_red;
}

// Returns the green value
int Color::getGreen() const
{
    return m_green;
}

// Returns the blue value
int Color::getBlue() const
{
    return m_blue;
}

// Estimates the brightness of the color
int Color::calculateBrightness() const
{
    return (m_red * 30 + m_green * 59 + m_blue * 11) / 100;
}

// Creates a simplified color-vision deficiency approximation
// These experimental weights are not clinically validated.
Color Color::simulateVision(int visionType) const
{
    int red = m_red;
    int green = m_green;
    int blue = m_blue;

    switch (visionType)
    {
        // Protanopia approximation
        case 1:
            red = (m_red * 57 + m_green * 43) / 100;
            green = (m_red * 56 + m_green * 44) / 100;
            blue = (m_green * 24 + m_blue * 76) / 100;
            break;

        // Deuteranopia approximation
        case 2:
            red = (m_red * 63 + m_green * 37) / 100;
            green = (m_red * 70 + m_green * 30) / 100;
            blue = (m_green * 30 + m_blue * 70) / 100;
            break;

        // Tritanopia approximation
        case 3:
            red = (m_red * 95 + m_green * 5) / 100;
            green = (m_green * 43 + m_blue * 57) / 100;
            blue = (m_green * 48 + m_blue * 52) / 100;
            break;

        // Standard RGB comparison
        default:
            break;
    }

    return Color(red, green, blue);
}

// Displays the RGB values
void Color::displayColor() const
{
    cout << "(" << m_red << ", "
                << m_green << ", "
                << m_blue << ")";
}