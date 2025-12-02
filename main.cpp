/*
 Ethan Biggar
 Computer Science Fall 2025
 Due Date: 12/2
 Lab 6: Binary to Decimal Conversion
 Description: Takes binary numbers and converts them to decimal values
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;
void header();
int binaryConversion(const string& binaryString);
const char charToInt = '0';

// Functions for centering output
int getLength(const string &text);
void printCentered(const string &text, int width);
void printCenteredInt(int value, int width);

/*
 Pre Condition:  Input file must exist and contain lines of text.
 Post Condition: Prints a formatted table showing binary number and decimal value or Bad digit on input for invalid lines
*/
int main() {
    header();

    ifstream inFile("/Users/ethanbiggar/Desktop/Computer Science/Lab6 bianary to decimal conversion/Lab6 bianary to decimal conversion/Bianaryln.dat");
    if (!inFile) {
        cout << "Error: Unable to open input file.\n";
        return 1;
    }

    string line;
    int columnWidth = 25;

    // Reads file line by line
    while (getline(inFile, line)) {
        int decimalValue = binaryConversion(line);

        if (decimalValue != -1) {
            printCentered(line, columnWidth);          // binary centered
            printCenteredInt(decimalValue, columnWidth); // decimal centered
            cout << endl;
        } else {
            printCentered("Bad digit on input", columnWidth); // centered error message
            cout << endl;
        }
    }

    inFile.close();
    return 0;
}

/*
 Pre Condition: Called before printing any results.
 Post Condition: Prints column headers for output table.
*/
void header() {
    int columnWidth = 25;
    printCentered("Binary Number", columnWidth);
    printCentered("Decimal Equivalent", columnWidth);
    cout << endl << endl;
}

/*
 Pre Condition:  binaryString may contain spaces, digits, or junk characters.
 Post Condition: Returns decimal value if string is a valid binary number. Returns -1 if there are internal spaces, invalid characters appear and/or lines containing no digits
*/
int binaryConversion(const string& binaryString) {
    int decimal = 0;
    bool started = false;
    
    for (char bit : binaryString) {
        // Skip leading spaces
        if (!started && bit == ' ')
            continue;

        // Valid digits 0 / 1
        if (bit == '0' || bit == '1') {
            started = true;
            decimal = decimal * 2 + (bit - charToInt);
        }
        // internal spaces or junk is invalid
        else {
            return -1;
        }
    }

    // If we never see a digit it's invalid
    if (!started)
        return -1;

    return decimal;
}

/*
 Calculates the length of string
 Pre condition: The input string 'text' must be valid
 Post Condition: returns the number of characters in 'text'
 */
int getLength(const string &text) {
    int len = 0;
    for(char c : text){  // loop through each character in a string
        len++;  //increment counter for each character
    }
    return len;  //return total number of characters
}

/*
 Prints a string centered in a column of a given width
 Pre condition: 'text' must be a valid string and 'width' must be posotive and greater than 0
 Post Condition: Outputs 'text' centered 'width' characters
 */
void printCentered(const string &text, int width) {
    int len = getLength(text); // gets amount of character in a string
    if (len >= width) {  //if text is longer than column width
        cout << text;
        return;
    }
    int padLeft = (width - len) / 2;  //spaces before text
    int padRight = width - len - padLeft;  //spaces after text
    cout << string(padLeft, ' ') << text << string(padRight, ' ');
}

/*
 Print integer centered in a column of a given width
 Pre Condition: 'value' must be a valid integer and 'width must be an integer greater than 0
 Post Condition: outputs value centered in 'width' characters
 */
void printCenteredInt(int value, int width) {
    int num = value;
    int len = 0;
    if (num == 0) {
        len = 1;
    } else {
        //counts digits by repeatedly dividing by 10
        while (num != 0) {
            num /= 10;  //remove last digit
            len++;  //increment digit count
        }
    }

    // Calculate padding
    int padLeft = (width - len) / 2;
    int padRight = width - len - padLeft;

    // Prints left spaces + number + right spaces
    cout << string(padLeft, ' ') << value << string(padRight, ' ');
}

