#include "MenuClass.h" // Bind the implementation to your header file
#include "TextFunctions.h" // Bind the implementation to your header file
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Constructor implementation
MenuClass::MenuClass(int maxBuffSize, int maxRowSize, int maxLineSize, Adafruit_SSD1306& display): _display(display) {
  _maxBuffSize = maxBuffSize;        // Store the provided pin number in the private variable
  _maxRowSize = maxRowSize;
  _maxLineSize = maxLineSize;
  _display = display;
  for (int i = 0; i < 3; i++){
    _initialsString[i] = 'A';
  }
}


void MenuClass::displayMenu(Adafruit_SSD1306& display) {

    char messageList[5][_bufferLen];
    _menuInd = 0;
    _menuMode = 1;
    _gameMode = 0;

    strcpy(messageList[0],"Pong");
    strcpy(messageList[1], "Snake");
    strcpy(messageList[2], "Breakout");
    strcpy(messageList[3], "\0");
    strcpy(messageList[4], "\0");

    dispMenuOptions(display,messageList,"Select which game you would like to play: ");

}

void MenuClass::displayGameMenu(Adafruit_SSD1306& display) {

    char messageList[5][_bufferLen];
    TextFunctions textFunc(100, 5, 32, display);
    _menuInd = 0;
    _menuMode = 2;
    _gameMenuOption = 0;

    strcpy(messageList[0],"Start New Game");
    strcpy(messageList[1], "High Scores");
    strcpy(messageList[2], "Go Back");
    strcpy(messageList[3], "\0");
    strcpy(messageList[4], "\0");

    dispMenuOptions(display,messageList,"What do you want to do?");

}

void MenuClass::displayEndMenu(Adafruit_SSD1306& display) {

    char messageList[5][_bufferLen];
    TextFunctions textFunc(100, 5, 32, display);
    _menuInd = 0;
    _endGameOption = 0;
    _menuMode = 3;

    strcpy(messageList[0],"Play Again");
    strcpy(messageList[1], "Go Home");
    strcpy(messageList[2], "\0");
    strcpy(messageList[3], "\0");
    strcpy(messageList[4], "\0");

    dispMenuOptions(display,messageList,"What do you want to do?");

}

void MenuClass::displayPauseMenu(Adafruit_SSD1306& display) {

    char messageList[5][_bufferLen];
    TextFunctions textFunc(100, 5, 32, display);
    _menuInd = 0;
    _endGameOption = 0;
    _menuMode = 4;

    strcpy(messageList[0],"Continue");
    strcpy(messageList[1], "Go Home");
    strcpy(messageList[2], "\0");
    strcpy(messageList[3], "\0");
    strcpy(messageList[4], "\0");

    dispMenuOptions(display,messageList,"What do you want to do?");

}

void MenuClass::menuDown(Adafruit_SSD1306& display) {

    int startwidths[3];
    int SCREEN_WIDTH = display.width();
    int SCREEN_HEIGHT = display.height();
    int totalSum = 0;
    int menuSize = 3;
    TextFunctions textFunc(100, 5, 32, display);

    if (_menuMode == 3 || _menuMode == 4){
        menuSize = 2;
    }

    for (int i = 0; i < menuSize; i++){
        startwidths[i] = (SCREEN_WIDTH - _widths[i])/2;
        totalSum += _heights[i];
    }

    int startH = (SCREEN_HEIGHT - totalSum) / 2;
    for (int i = 0; i < _menuInd+1; i++){
        startH += _heights[i];
    }

    textFunc.invertPixelRange(display, startwidths[_menuInd], startH, _widths[_menuInd], _heights[_menuInd]);

    _menuInd = _menuInd + 1;
    if (_menuInd>menuSize-1){
        _menuInd = 0;
    }

    startH = startH = (SCREEN_HEIGHT - totalSum) / 2;
    for (int i = 0; i < _menuInd+1; i++){
        startH += _heights[i];
    }

    textFunc.invertPixelRange(display, startwidths[_menuInd], startH, _widths[_menuInd], _heights[_menuInd]);

    display.display();

    if (_menuMode == 1){
        _gameMode = _menuInd;
    }
    else if (_menuMode == 2){
        _gameMenuOption = _menuInd;
    }
    else{
        _endGameOption = _menuInd;
    }

}

void MenuClass::menuUp(Adafruit_SSD1306& display) {

    int startwidths[3];
    int SCREEN_WIDTH = display.width();
    int SCREEN_HEIGHT = display.height();
    int totalSum = 0;
    int menuSize = 3;
    TextFunctions textFunc(100, 5, 32, display);

    if (_menuMode == 3 || _menuMode == 4){
        menuSize = 2;
    }

    for (int i = 0; i < menuSize; i++){
        startwidths[i] = (SCREEN_WIDTH - _widths[i])/2;
        totalSum += _heights[i];
    }

    int startH = (SCREEN_HEIGHT - totalSum) / 2;
    for (int i = 0; i < _menuInd+1; i++){
        startH += _heights[i];
    }

    textFunc.invertPixelRange(display, startwidths[_menuInd], startH, _widths[_menuInd], _heights[_menuInd]);

    _menuInd = _menuInd - 1;
    if (_menuInd<0){
        _menuInd = menuSize-1;
    }

    startH = startH = (SCREEN_HEIGHT - totalSum) / 2;
    for (int i = 0; i < _menuInd+1; i++){
        startH += _heights[i];
    }

    textFunc.invertPixelRange(display, startwidths[_menuInd], startH, _widths[_menuInd], _heights[_menuInd]);

    display.display();

    if (_menuMode == 1){
        _gameMode = _menuInd;
    }
    else if (_menuMode == 2){
        _gameMenuOption = _menuInd;
    }
    else{
        _endGameOption = _menuInd;
    }

}

void MenuClass::menuLeft(Adafruit_SSD1306& display){
    int menuSize = 4;
    int startwidths[3];
    TextFunctions textFunc(100, 5, 32, display);

    int startX = (display.width()-_totLength)/2;
    for (int i = 0; i < 3; i++){
        startwidths[i] = startX;
        startX = startX+_space+_widths[i];
    }

    if (_menuInd < 3){
        textFunc.invertPixelRange(display, startwidths[_menuInd], _startY, _widths[_menuInd], _heights[_menuInd]);
    }
    else{
        textFunc.invertPixelRange(display, display.width()-_enterX, _enterY, _widths[_menuInd], _heights[_menuInd]);
    }

    _menuInd = _menuInd - 1;
    if (_menuInd<0){
        _menuInd = menuSize-1;
    }

    if (_menuInd < 3){
        textFunc.invertPixelRange(display, startwidths[_menuInd], _startY, _widths[_menuInd], _heights[_menuInd]);
    }
    else{
        textFunc.invertPixelRange(display, display.width()-_enterX, _enterY, _widths[_menuInd], _heights[_menuInd]);
    }

    display.display();
}

void MenuClass::menuRight(Adafruit_SSD1306& display){
    int menuSize = 4;
    int startwidths[3];
    TextFunctions textFunc(100, 5, 32, display);

    int startX = (display.width()-_totLength)/2;
    for (int i = 0; i < 3; i++){
        startwidths[i] = startX;
        startX = startX+_space+_widths[i];
    }

    if (_menuInd < 3){
        textFunc.invertPixelRange(display, startwidths[_menuInd], _startY, _widths[_menuInd], _heights[_menuInd]);
    }
    else{
        textFunc.invertPixelRange(display, display.width()-_enterX, _enterY, _widths[_menuInd], _heights[_menuInd]);
    }

    _menuInd = _menuInd + 1;
    if (_menuInd>menuSize-1){
        _menuInd = 0;
    }

    if (_menuInd < 3){
        textFunc.invertPixelRange(display, startwidths[_menuInd], _startY, _widths[_menuInd], _heights[_menuInd]);
    }
    else{
        textFunc.invertPixelRange(display, display.width()-_enterX, _enterY, _widths[_menuInd], _heights[_menuInd]);
    }

    display.display();
}

void MenuClass::dispMenuOptions(Adafruit_SSD1306& display, char (&messageList)[5][_bufferLen], char (*dispMessage)){
    int16_t x1, y1;
    uint16_t w, h;
    int startwidths[5];
    int totalSum = 0;
    int SCREEN_WIDTH = display.width();
    int SCREEN_HEIGHT = display.height();
    int menuSize = 5;
    int startH;
    TextFunctions textFunc(100, 5, 32, display);

    for (int i = 0; i < 5; i++){
        if(messageList[i][0]=='\0'){
            menuSize = i;
            break;
        }
    }

    for (int i = 0; i < menuSize; i++){
        display.getTextBounds(messageList[i], 0, 0, &x1, &y1, &w, &h);
        startwidths[i] = (SCREEN_WIDTH - w)/2;
        _widths[i] = w;
        _heights[i] = h;
    }

    for (int i = 0; i < menuSize; i++){
        totalSum += _heights[i];
    }

    if ((menuSize == 2) || (menuSize == 3)){
        startH = (SCREEN_HEIGHT - totalSum) / 2 + _heights[0];
    }
    else{
        startH = 15;
    }
    for (int i = 0; i < menuSize; i++){
        display.setCursor(startwidths[i], startH);
        display.print(messageList[i]);
        startH = startH + _heights[i];
    }

    display.setCursor(0,0);
    textFunc.drawAlignedText(dispMessage,display);
    startH = (SCREEN_HEIGHT - totalSum) / 2;
    int indx = 0;
    for (int i = 0; i < indx+1; i++){
        startH += _heights[i];
    }

    if ((menuSize == 2) || (menuSize == 3)){
        textFunc.invertPixelRange(display, startwidths[indx], startH, _widths[indx], _heights[indx]);
    }
    display.display();
}

void MenuClass::dispHighScores(Adafruit_SSD1306& display, char (&initials)[5][4][3], int (&highScores)[5][3]) {
    _menuMode = 1;
    int backButtonX = 3;
    int backButtonY = 55;
    char messageList[5][_bufferLen];
    char arr1[15];
    char buffer[7];
    char newChar[_bufferLen];
    char destination[4];
    int row = 0;

    if (_gameMode == 0){
        row = 0;
    }
    else if (_gameMode == 1){
        row = 1;
    }
    else{
        row = 2;
    }

    for (int i = 0; i < _bufferLen; i++){
        newChar[i] = '\0';
    }

    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 3; j++) {
            destination[j] = initials[i][j][row];
        }
        destination[3] = '\0'; // Required null terminator for C-strings
        strcpy(newChar,destination);
        strcpy(newChar, strcat(newChar,"...."));
        strcpy(messageList[i], strcat(newChar,itoa(highScores[i][row],buffer,10)));
        for (int i = 0; i < _bufferLen; i++){
            newChar[i] = '\0';
        }
    }

    if (_gameMode == 0){
        strcpy(arr1,"Pong ");
    }
    else if (_gameMode == 1){
        strcpy(arr1,"Snake ");
    }
    else{
        strcpy(arr1,"Breakout ");
    }

    char result[40];
    char arr2[] = "Highscores";
    strcpy(result,arr1);
    strcat(result,arr2);

    int16_t x1, y1;
    uint16_t w, h;
    TextFunctions textFunc(100, 5, 32, display);
    display.getTextBounds(result, 0, 0, &x1, &y1, &w, &h);
    int textStart = (display.width()-w)/2;
    display.clearDisplay();
    display.setCursor(textStart, 0);
    display.print(result);
    dispMenuOptions(display, messageList, " ");
    display.setCursor(backButtonX,backButtonY);
    display.getTextBounds("Back", backButtonX, backButtonY, &x1, &y1, &w, &h);
    display.print("Back");
    textFunc.invertPixelRange(display, x1, y1, w, h);
    display.display();

}

void MenuClass::dispSetInitials(Adafruit_SSD1306& display){
    _menuMode = 5;
    TextFunctions textFunc(100, 5, 32, display);
    int16_t x1, y1;
    uint16_t w, h;
    textFunc.drawAlignedText("Enter your initials:", display);
    _totLength = 0;

    for (int i = 0; i < 3; i++){
        display.getTextBounds(String(_initialsString[i]), 0, 0, &x1, &y1, &w, &h);
        _totLength = _totLength + w + _space;
        _widths[i] = w;
        _heights[i] = h;
    }
    _totLength = _totLength-_space;

    int startX = (display.width()-_totLength)/2;

    for (int i = 0; i < 3; i++){
        display.setCursor(startX,_startY);
        display.print(_initialsString[i]);
        if (i == _menuInd){
            textFunc.invertPixelRange(display, startX, _startY, w, h);
        }
        startX = startX+_space+_widths[i];
    }
    display.setCursor(display.width()-_enterX,_enterY);
    display.getTextBounds("Enter", 0, 0, &x1, &y1, &w, &h);
    _widths[3] = w;
    _heights[3] = h;
    display.print("Enter");
    display.display();
}

void MenuClass::menuDownLetter(Adafruit_SSD1306 &display){
    if (_menuInd < 3){
        display.clearDisplay();
        _initialsString[_menuInd]++;
        if (_initialsString[_menuInd] == 91){
            _initialsString[_menuInd] = 65;
        }
        dispSetInitials(display);
    }
}

void MenuClass::menuUpLetter(Adafruit_SSD1306 &display){
    if (_menuInd < 3){
        display.clearDisplay();
        _initialsString[_menuInd]--;
        if (_initialsString[_menuInd] == 64){
            _initialsString[_menuInd] = 90;
        }
        dispSetInitials(display);
    }
}