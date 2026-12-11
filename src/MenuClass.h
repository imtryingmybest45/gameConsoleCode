#ifndef MENUCLASS_H    // Include guard: Prevents duplicate compilation errors
#define MENUCLASS_H

#include <Arduino.h> // Allows the use of built-in Arduino functions like digitalWrite()
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class MenuClass {
  private:
    int _maxBuffSize;        // Private variable accessible only within this class
    int _maxRowSize;
    int _maxLineSize;
    Adafruit_SSD1306& _display;

  public:
    // Constructor: Runs automatically when a class instance is created
    int _widths[5];
    int _heights[5];
    int _menuInd = 0;
    int _menuMode = 1; //1 for main menu, 2 for game options menu, 3 for play again menu
    int _gameMode = 0;
    int _gameMenuOption = 0;
    int _endGameOption = 0;
    char _initialsString[3];
    int _totLength = 0;
    int _startY = 28;
    int _space = 4;
    int _enterX = 35;
    int _enterY = 52;
    const static int _bufferLen = 50;


    MenuClass(int maxBuffSize, int maxRowSize, int maxLineSize, Adafruit_SSD1306& display); 

    void displayMenu(Adafruit_SSD1306& display);
    void displayGameMenu(Adafruit_SSD1306& display);
    void displayEndMenu(Adafruit_SSD1306& display);
    void displayPauseMenu(Adafruit_SSD1306& display);
    void menuDown(Adafruit_SSD1306& display);
    void menuUp(Adafruit_SSD1306& display);
    void dispMenuOptions(Adafruit_SSD1306& display, char (&messageList)[5][_bufferLen], char (*dispMessage));
    void dispHighScores(Adafruit_SSD1306& display, char (&initials)[5][4][3], int (&highScores)[5][3]);
    void dispSetInitials(Adafruit_SSD1306& display);
    void menuRight(Adafruit_SSD1306& display);
    void menuLeft(Adafruit_SSD1306& display);
    void menuDownLetter(Adafruit_SSD1306& display);
    void menuUpLetter(Adafruit_SSD1306& display);
};

#endif