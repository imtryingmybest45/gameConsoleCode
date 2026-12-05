#include "PaddleClass.h" // Bind the implementation to your header file
#include "MenuClass.h" // Bind the implementation to your header file
#include "TextFunctions.h" // Bind the implementation to your header file
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BallClass.h>

PaddleClass::PaddleClass(Adafruit_SSD1306& display, String paddleType): _display(display){
    _display = display;
    _paddleType = paddleType;
    if (_paddleType == "breakout"){
        _paddleLength = 18;
        if (_paddleLength % 2 != 0){
            _paddleLength = _paddleLength + 1;
        }
        _paddleRangeMin = display.width()/2 - _paddleLength/2;
        _paddleRangeMax = display.width()/2 + _paddleLength/2;
        _boardPos = display.height()-3;
    }
    else{
        _paddleLength = 16;
        if (_paddleLength % 2 != 0){
            _paddleLength = _paddleLength + 1;
        }
        _paddleRangeMin = display.height()/2 - _paddleLength/2;
        _paddleRangeMax = display.height()/2 + _paddleLength/2;
        if (_paddleType == "homePaddle"){
            _boardPos = 5;
        }
        else{
            _boardPos = display.width()-9;
        }
    }
    _activeCols = (_paddleLength > _MAX_COLUMNS) ? _MAX_COLUMNS : _paddleLength;
    _paddlePos[_activeCols];
};

void PaddleClass::movePaddleDown(Adafruit_SSD1306 &display, int increment) {
    if (_paddlePos[_paddleLength-1] <= display.height()-2){
        drawPaddle(display, 0, "BLACK");
        drawPaddle(display, increment, "WHITE");
    }
}

void PaddleClass::movePaddleUp(Adafruit_SSD1306 &display, int increment) {
    if (_paddlePos[0] >= 3){
        drawPaddle(display, 0, "BLACK");
        drawPaddle(display, -increment, "WHITE");
    }
}

void PaddleClass::movePaddleRight(Adafruit_SSD1306 &display, BallClass &breakoutBall, int increment) {
    if (_paddlePos[_paddleLength-1] <= display.width()-2){
        drawPaddle(display, 0, "BLACK");
        drawPaddle(display, increment, "WHITE");
    }
    if (breakoutBall._launchBall == 0){
        breakoutBall.drawBall(display,"BLACK");
        breakoutBall._xPos = _paddlePos[_paddleLength/2];
        breakoutBall.drawBall(display,"WHITE");
        breakoutBall._prevXPos = breakoutBall._xPos;
        breakoutBall._prevYPos = breakoutBall._yPos;  
    }
    if (breakoutBall._launchBall == 0){
        display.display();
    }
}

void PaddleClass::movePaddleLeft(Adafruit_SSD1306 &display, BallClass &breakoutBall, int increment) {
    if (_paddlePos[0] >= 2){
        drawPaddle(display, 0, "BLACK");
        drawPaddle(display, -increment, "WHITE");
    }
    if (breakoutBall._launchBall == 0){
        breakoutBall.drawBall(display, "BLACK");
        breakoutBall._xPos = _paddlePos[_paddleLength/2];
        breakoutBall.drawBall(display, "WHITE"); 
        breakoutBall._prevXPos = breakoutBall._xPos;
        breakoutBall._prevYPos = breakoutBall._yPos;
    }
    if (breakoutBall._launchBall == 0){
        display.display();
    }
}

void PaddleClass::drawPaddle(Adafruit_SSD1306 &display, int increment, String color){
    _paddleRangeMin = _paddleRangeMin + increment;
    _paddleRangeMax = _paddleRangeMax + increment;
    int yInd = 0;

    if (_paddleType == "breakout"){
        for (int y = _boardPos; y <= _boardPos + 1; y++){   
            for (int x = _paddleRangeMin; x < _paddleRangeMax; x++) {
                if (color == "WHITE"){
                    display.drawPixel(x, y, SSD1306_WHITE);
                    _paddlePos[yInd] = x;
                }
                else{
                    display.drawPixel(x, y, SSD1306_BLACK);
                }
                yInd++;
            }
            yInd = 0;
        }
    }
    else{
        for (int x = _boardPos; x <= _boardPos + 1; x++){
            for (int y = _paddleRangeMin; y < _paddleRangeMax; y++) {
                if (color == "WHITE"){
                    display.drawPixel(x, y, SSD1306_WHITE);
                    _paddlePos[yInd] = y;
                }
                else{
                    display.drawPixel(x, y, SSD1306_BLACK);
                }
                yInd++;
            }
            yInd = 0;
        }
    }
}

void PaddleClass::moveAwayPaddle(Adafruit_SSD1306 &display, BallClass &ball){
    int startTracking = display.width()/2 - 25; // was -25
    int endTracking = display.width()/2 + 40; //was +40
    if(ball._xVel > 0 && ball._xPos > startTracking && ball._xPos < endTracking){
        if ((ball._yPos - _paddlePos[_paddleLength/2])>0){
            movePaddleDown(display, 1);
        }
        else if ((ball._yPos - _paddlePos[_paddleLength/2]<0)){
            movePaddleUp(display, 1);
        }
    }
    else if (ball._xVel > 0 && (ball._xPos == endTracking || ball._xPos-1 == endTracking) && _calcFlag){
        _counter = 0;
        _t = 0;
        int t = floor((_boardPos - endTracking)/abs(ball._xVel));
        int y0 = ball._yPos;
        int y;
        int vy = ball._yVel;
        int randInt = random(-2,3);
        for (int ii = 0; ii <= t; ii++){
            y = y0 + vy;
            if (y <= 1 || y >= display.height()-1){
                vy = -vy;
            }
            y0 = y;
        }
        _paddleVel = 2;
        if (_paddlePos[0]-y > 0){
            _delt = _paddlePos[2] - y; //was _delt = _paddlePos[0]-y
            _counter = ceil(abs(_delt/_paddleVel))-randInt;
        }
        else if (_paddlePos[_paddleLength-1]-y < 0){
            _delt = _paddlePos[_paddleLength-2]-y;
            _counter = floor(abs(_delt/_paddleVel))-randInt;
        }
        else{
            _delt = _paddlePos[random(2,_paddleLength-2)] - y;
            _counter = floor(abs(_delt/_paddleVel))-randInt;
        }
        _calcFlag = 0;
    }
    else if (ball._xVel > 0 && ball._xPos >= endTracking){
        _calcFlag = 1;
        if (_t < _counter){
            if (_delt > 0){
                movePaddleUp(display, _paddleVel);
            }
            else if (_delt < 0){
                movePaddleDown(display, _paddleVel);
            }
            _t++;
        }
    }
}