# Color Vision Second Deliverable

## Description

**version 1.0**

For the first deliverable this program compares 2 colors of the users choice using the RGB values. 
It will look at the color channels within the RGB values as well as the brightness the color provides
As a result it will provde the level of concern in terms of accessibility as well as 
providing a suggestion as to what one can do to distinguish the two easier.


**Version 2.0 updates**

The program continues to use RGB values to compare the brightness 
At the same time also compares the values amongst the two colors to 
be more accessible to those with poor color vision.
The updated program provides more useful recommendations for combinations 
that may be a little more difficult to distinguish in regards to comparing the two colors.
The comparison results will then be put into a text file so that the user could review them afterwards.
The program also prevents users from inputting invalid RGB values from being accepted as an input.

**Version 3.0 updates**

This third and final deliverable implented a Color class in which we separaate both Color.h and Color.cpp files.
The class the uses things such as private member variables, constructors, getters, setters, and member functions
in order to organize the data involving RGB abd it would demonstrate the encapsulation

The program now allows users to be able to select between the different types of color vision deficiency such as protanopia, 
deuteranopia, tritanopia, and standard RGB vision. This allows the user to compare RGB colors as well as obtain simplified
approximations of the vision deficiency that was selected to determine what level of concern it would have on the accessibility.

The alternative color recommendations provided to the user was also modified to be improved to consider both the differences in
RGB as well as the Brightness instead of just determining the difference in brightness. The colors Black and White were rmeoved
from the list of alternative colors so that the program can encourage users to pick a more diverse RGB value in terms of recommending
what colors to compare. Users are still allowed to save their comparison that provides both the results and recommendations into a
text file for later reference. 

## Developer

Lucas Riego de Dios

## Example

To compile the program enter the following command:
```
g++ main.cpp Color.cpp
```

To run the program, give the following commands:

```
./a.out
```

Here is an example of the program running:

```
Color Vision Third Deliverable

Select a color vision type:
1. Protanopia
2. Deuteranopia
3. Tritanopia
4. Standard RGB Vision
Enter your choice: 1

Enter the RGB values for your first color.
Enter red value (0-255): 255
Enter green value (0-255): 0
Enter blue value (0-255): 0

Enter the RGB values for your second color.
Enter red value (0-255): 87
Enter green value (0-255): 2
Enter blue value (0-255): 186

----- Comparison Results -----
Vision Type: Protanopia
Original First Color: (255, 0, 0)
Original Second Color: (87, 2, 186)
Simulated First Color: (145, 142, 0)
Simulated Second Color: (50, 49, 141)
Original RGB Difference: 356
Simulated RGB Difference: 329
Simulated Brightness Difference: 68

LOWER CONCERN
These colors have greater separation under the selected vision approximation.
These results are experimental estimates.

Would you like an alternative color suggestion?
y/Y = Yes, n/N = No: y

----- Suggested Alternative -----
Keep your first color: (255, 0, 0)
Suggested second color: (0, 114, 178)
Previous simulated RGB difference: 329
New simulated RGB difference: 350
Previous brightness difference: 68
New brightness difference: 65
New concern level: LOWER CONCERN
The suggestion is not guaranteed to be color-blind-safe.

Would you like to save this comparison? (y/n): n
Comparison not saved.

Would you like to compare another pair?
y/Y = Yes, n/N = No: n
Thanks for using the Color Vision Palette Helper!
```