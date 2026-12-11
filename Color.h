#ifndef COLOR_H
#define COLOR_H

class Color
{
private:
    // Private RGB member variables
    int m_red;
    int m_green;
    int m_blue;

public:
    // Constructors
    Color();
    Color(int red, int green, int blue);

    // Setter and getters
    void setRGB(int red, int green, int blue);

    int getRed() const;
    int getGreen() const;
    int getBlue() const;

    // Calculates estimated brightness
    int calculateBrightness() const;

    // Returns an approximate simulated color
    Color simulateVision(int visionType) const;

    // Displays the RGB values
    void displayColor() const;
};

#endif