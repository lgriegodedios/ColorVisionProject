#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include "Color.h"
using namespace std;

// Function prototypes
int getValidNumber(int minimum, int maximum);
void getColor(Color& color);
int calculateDifference(int firstValue, int secondValue);
int compareColors(Color firstColor, Color secondColor);
string getVisionName(int visionType);
string getConcern(int difference, int brightnessDifference);
void recommendColor(Color firstColor, Color secondColor,
                    Color& suggestedColor, int visionType);
void saveResults(Color firstColor, Color secondColor,
                 Color suggestedColor, string visionName,
                 string concern, bool hasSuggestion);

int main()
{
    // Objects created using the Color class
    Color firstColor;
    Color secondColor;
    Color suggestedColor;

    char userInput = 'y';
    char saveChoice = 'n';
    char suggestionChoice = 'n';

    cout << "Color Vision Third Deliverable" << endl;

    while (userInput == 'y' || userInput == 'Y')
    {
        // ---------------- VISION SELECTION ----------------

        cout << endl;
        cout << "Select a color vision type:" << endl;
        cout << "1. Protanopia" << endl;
        cout << "2. Deuteranopia" << endl;
        cout << "3. Tritanopia" << endl;
        cout << "4. Standard RGB Vision" << endl;
        cout << "Enter your choice: ";

        int visionType = getValidNumber(1, 4);

        if (!cin)
        {
            break;
        }

        string visionName = getVisionName(visionType);

        // ---------------- FIRST COLOR ----------------

        cout << endl;
        cout << "Enter the RGB values for your first color."
             << endl;

        getColor(firstColor);

        if (!cin)
        {
            break;
        }

        // ---------------- SECOND COLOR ----------------

        cout << endl;
        cout << "Enter the RGB values for your second color."
             << endl;

        getColor(secondColor);

        if (!cin)
        {
            break;
        }

        // ---------------- VISION SIMULATION ----------------

        // Create simulated versions of both colors
        Color simulatedFirst =
            firstColor.simulateVision(visionType);

        Color simulatedSecond =
            secondColor.simulateVision(visionType);

        // Compare the original colors
        int originalDifference =
            compareColors(firstColor, secondColor);

        // Compare the simulated colors
        int simulatedDifference =
            compareColors(simulatedFirst, simulatedSecond);

        int brightnessDifference = calculateDifference(
            simulatedFirst.calculateBrightness(),
            simulatedSecond.calculateBrightness());

        // ---------------- COMPARISON RESULTS ----------------

        cout << endl;
        cout << "----- Comparison Results -----" << endl;
        cout << "Vision Type: " << visionName << endl;

        cout << "Original First Color: ";
        firstColor.displayColor();
        cout << endl;

        cout << "Original Second Color: ";
        secondColor.displayColor();
        cout << endl;

        cout << "Simulated First Color: ";
        simulatedFirst.displayColor();
        cout << endl;

        cout << "Simulated Second Color: ";
        simulatedSecond.displayColor();
        cout << endl;

        cout << "Original RGB Difference: "
             << originalDifference << endl;

        cout << "Simulated RGB Difference: "
             << simulatedDifference << endl;

        cout << "Simulated Brightness Difference: "
             << brightnessDifference << endl;

        // ---------------- ACCESSIBILITY FEEDBACK ----------------

        string concern = getConcern(simulatedDifference,
                                    brightnessDifference);

        cout << endl;
        cout << concern << endl;

        if (concern == "HIGH CONCERN")
        {
            cout << "These colors may be difficult to distinguish "
                    "under the selected vision approximation."
                 << endl;
        }
        else if (concern == "MODERATE CONCERN")
        {
            cout << "These colors have some differences, but "
                    "additional separation may be helpful."
                 << endl;
        }
        else
        {
            cout << "These colors have greater separation "
                    "under the selected vision approximation."
                 << endl;
        }

        cout << "These results are experimental estimates."
             << endl;

        // ---------------- COLOR RECOMMENDATION ----------------

        bool hasSuggestion = false;

        cout << endl;
        cout << "Would you like an alternative color suggestion?"
             << endl;
        cout << "y/Y = Yes, n/N = No: ";
        cin >> suggestionChoice;

        if (!cin)
        {
            break;
        }

        if (suggestionChoice == 'y' || suggestionChoice == 'Y')
        {
            recommendColor(firstColor, secondColor,
                           suggestedColor, visionType);

            hasSuggestion = true;

            Color simulatedSuggestion =
                suggestedColor.simulateVision(visionType);

            int newDifference =
                compareColors(simulatedFirst, simulatedSuggestion);

            int newBrightnessDifference = calculateDifference(
                simulatedFirst.calculateBrightness(),
                simulatedSuggestion.calculateBrightness());

            cout << endl;
            cout << "----- Suggested Alternative -----" << endl;

            cout << "Keep your first color: ";
            firstColor.displayColor();
            cout << endl;

            cout << "Suggested second color: ";
            suggestedColor.displayColor();
            cout << endl;

            cout << "Previous simulated RGB difference: "
                 << simulatedDifference << endl;

            cout << "New simulated RGB difference: "
                 << newDifference << endl;

            cout << "Previous brightness difference: "
                 << brightnessDifference << endl;

            cout << "New brightness difference: "
                 << newBrightnessDifference << endl;

            cout << "New concern level: "
                 << getConcern(newDifference,
                               newBrightnessDifference)
                 << endl;

            cout << "The suggestion is not guaranteed "
                    "to be color-blind-safe." << endl;
        }

        // ---------------- SAVE RESULTS ----------------

        cout << endl;
        cout << "Would you like to save this comparison? (y/n): ";
        cin >> saveChoice;

        if (!cin)
        {
            break;
        }

        if (saveChoice == 'y' || saveChoice == 'Y')
        {
            saveResults(firstColor, secondColor, suggestedColor,
                        visionName, concern, hasSuggestion);
        }
        else
        {
            cout << "Comparison not saved." << endl;
        }

        // ---------------- RUN AGAIN ----------------

        cout << endl;
        cout << "Would you like to compare another pair?" << endl;
        cout << "y/Y = Yes, n/N = No: ";
        cin >> userInput;

        if (!cin)
        {
            break;
        }

        switch (userInput)
        {
            case 'y':
            case 'Y':
                cout << "Starting a new comparison..." << endl;
                break;

            case 'n':
            case 'N':
                cout << "Thanks for using the Color Vision "
                        "Palette Helper!" << endl;
                break;

            default:
                cout << "Invalid choice. Ending program." << endl;
                userInput = 'n';
                break;
        }
    }

    return 0;
}

// ---------------- FUNCTION DEFINITIONS ----------------

// Gets a valid integer within a specified range
int getValidNumber(int minimum, int maximum)
{
    int number;

    while (true)
    {
        if (cin >> number)
        {
            if (number >= minimum && number <= maximum)
            {
                return number;
            }
        }

        // Stop if the input stream has ended
        if (cin.eof())
        {
            return minimum;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Enter a number between "
             << minimum << " and " << maximum << ": ";
    }
}

// Uses pass-by-reference to modify the original Color object
void getColor(Color& color)
{
    cout << "Enter red value (0-255): ";
    int red = getValidNumber(0, 255);

    cout << "Enter green value (0-255): ";
    int green = getValidNumber(0, 255);

    cout << "Enter blue value (0-255): ";
    int blue = getValidNumber(0, 255);

    if (cin)
    {
        color.setRGB(red, green, blue);
    }
}

// Uses pass-by-value to calculate a nonnegative difference
int calculateDifference(int firstValue, int secondValue)
{
    if (firstValue > secondValue)
    {
        return firstValue - secondValue;
    }
    else
    {
        return secondValue - firstValue;
    }
}

// Compares the individual RGB channels of two Color objects
int compareColors(Color firstColor, Color secondColor)
{
    int redDifference = calculateDifference(
        firstColor.getRed(), secondColor.getRed());

    int greenDifference = calculateDifference(
        firstColor.getGreen(), secondColor.getGreen());

    int blueDifference = calculateDifference(
        firstColor.getBlue(), secondColor.getBlue());

    return redDifference + greenDifference + blueDifference;
}

// Returns the name of the selected vision type
string getVisionName(int visionType)
{
    switch (visionType)
    {
        case 1:
            return "Protanopia";

        case 2:
            return "Deuteranopia";

        case 3:
            return "Tritanopia";

        default:
            return "Standard RGB Vision";
    }
}

// Determines an experimental accessibility concern level
string getConcern(int difference, int brightnessDifference)
{
    if (difference < 120 && brightnessDifference < 40)
    {
        return "HIGH CONCERN";
    }
    else if (difference < 300 || brightnessDifference < 50)
    {
        return "MODERATE CONCERN";
    }
    else
    {
        return "LOWER CONCERN";
    }
}

// Finds an alternative based on the selected vision type
void recommendColor(Color firstColor, Color secondColor,
                    Color& suggestedColor, int visionType)
{
    // Vector containing alternative Color objects
    vector<Color> alternatives =
    {
        Color(0, 114, 178),
        Color(230, 159, 0),
        Color(0, 158, 115),
        Color(204, 121, 167),
        Color(240, 228, 66),
        Color(86, 180, 233)
    };

    Color simulatedFirst =
        firstColor.simulateVision(visionType);

    Color simulatedSecond =
        secondColor.simulateVision(visionType);

    // Keep the original second color unless a better one is found
    suggestedColor = secondColor;

    int bestScore =
        compareColors(simulatedFirst, simulatedSecond) +
        calculateDifference(
            simulatedFirst.calculateBrightness(),
            simulatedSecond.calculateBrightness());

    // Test every alternative color
    for (int i = 0; i < static_cast<int>(alternatives.size()); i++)
    {
        Color simulatedAlternative =
            alternatives[i].simulateVision(visionType);

        int colorDifference =
            compareColors(simulatedFirst, simulatedAlternative);

        int brightnessDifference = calculateDifference(
            simulatedFirst.calculateBrightness(),
            simulatedAlternative.calculateBrightness());

        // Combine color and brightness differences
        int score = colorDifference + brightnessDifference;

        if (score > bestScore)
        {
            bestScore = score;
            suggestedColor = alternatives[i];
        }
    }
}

// Saves the comparison and recommendation to a text file
void saveResults(Color firstColor, Color secondColor,
                 Color suggestedColor, string visionName,
                 string concern, bool hasSuggestion)
{
    ofstream outputFile("colorResults.txt", ios::app);

    if (outputFile.is_open())
    {
        outputFile << "----- Version 3.0 Comparison -----" << endl;

        outputFile << "Vision Type: "
                   << visionName << endl;

        outputFile << "First Color: ("
                   << firstColor.getRed() << ", "
                   << firstColor.getGreen() << ", "
                   << firstColor.getBlue() << ")" << endl;

        outputFile << "Second Color: ("
                   << secondColor.getRed() << ", "
                   << secondColor.getGreen() << ", "
                   << secondColor.getBlue() << ")" << endl;

        outputFile << "Accessibility Concern: "
                   << concern << endl;

        if (hasSuggestion)
        {
            outputFile << "Suggested Color: ("
                       << suggestedColor.getRed() << ", "
                       << suggestedColor.getGreen() << ", "
                       << suggestedColor.getBlue() << ")" << endl;
        }
        else
        {
            outputFile << "No suggestion requested." << endl;
        }

        outputFile << "Results are experimental estimates."
                   << endl;

        outputFile << endl;
        outputFile.close();

        if (outputFile)
        {
            cout << "Results saved to colorResults.txt!" << endl;
        }
        else
        {
            cout << "Error saving results." << endl;
        }
    }
    else
    {
        cout << "Error opening results file." << endl;
    }
}