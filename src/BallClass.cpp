#include "BallClass.h" // Bind the implementation to your header file
#include "MenuClass.h" // Bind the implementation to your header file
#include "TextFunctions.h" // Bind the implementation to your header file
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PaddleClass.h>
#include <GameHarness.h>

// Constructor implementation
BallClass::BallClass(Adafruit_SSD1306& display, int xVel): _display(display) {
  _xVel = xVel;
  _display = display;
  _xPos = display.width()/2;
  _yPos = display.height()/2;
  _prevXPos = _xPos;
  _prevYPos = _yPos;
}

void BallClass::drawBall(Adafruit_SSD1306 &display, String color){
    if (color == "WHITE"){
        for (int x = _xPos-1; x <= _xPos; x++){
            for (int y = _yPos-1; y <= _yPos; y++){
                display.drawPixel(x, y, SSD1306_WHITE);
            }
        }
    }
    else{
       for (int x = _xPos-1; x <= _xPos; x++){
            for (int y = _yPos-1; y <= _yPos; y++){
                display.drawPixel(x, y, SSD1306_BLACK);
            }
        }
    }
}

void BallClass::createBall(Adafruit_SSD1306 &display) {
    for (int x = _xPos-1; x <= _xPos; x++){
        for (int y = _yPos-1; y <= _yPos; y++){
            display.drawPixel(x, y, SSD1306_WHITE);
        }
    }
}

void BallClass::moveBall(Adafruit_SSD1306 &display, PaddleClass &breakoutPaddle, GameHarness &gameHarness){

    drawBall(display, "BLACK");
    _xPos = _prevXPos + _xVel;
    _yPos = _prevYPos + _yVel;
    _prevXPos = _xPos;
    _prevYPos = _yPos;

    if (_yPos <= breakoutPaddle._boardPos+1){
        drawBall(display, "WHITE");
    }

    if (_yPos > display.height()/2+5){
        redrawPaddle(display, breakoutPaddle);
    }
    for (int j = 0; j < gameHarness._numLives-1; j++){
        for (int x = gameHarness._livesArr[j][0]-1; x <= gameHarness._livesArr[j][0]; x++){
            for (int y = gameHarness._livesArr[j][1]-1; y <= gameHarness._livesArr[j][1]; y++){
                if (display.getPixel(x,y) == 0){
                    display.drawPixel(x,y,SSD1306_WHITE);
                }
            }
        }
    }
    if (_xPos <= 3){
        _xVel = 1;
    }

    else if (_xPos >= display.width()-2){
        _xVel = -1;
    }

    if (_yPos <= 3){
        _yVel = 2;
    }
    if (_yPos >= breakoutPaddle._boardPos && _yPos <= breakoutPaddle._boardPos+1){
        checkPaddleCollision(breakoutPaddle);
    }
    checkBlockCollision(display, gameHarness);
    display.display();

}

void BallClass::moveBall(Adafruit_SSD1306 &display, PaddleClass &homePaddle, PaddleClass &awayPaddle){

    drawBall(display, "BLACK");
    _xPos = _prevXPos + _xVel;
    _yPos = _prevYPos + _yVel;
    _prevXPos = _xPos;
    _prevYPos = _yPos;

    if (_xPos >= homePaddle._boardPos+1 && _xPos <= awayPaddle._boardPos){
        drawBall(display, "WHITE");
    }

    if (_xPos-1 >= homePaddle._boardPos+1 && _xPos-1 <= homePaddle._boardPos+2){
        checkPaddleCollision(homePaddle);
    }
    else if (_xPos >= awayPaddle._boardPos-1 && _xPos <= awayPaddle._boardPos){
        checkPaddleCollision(awayPaddle);
    }
    if (_yPos <= 3 || _yPos >= 62){
        _yVel = -_yVel;
    }
    if (_xPos < 10){
        redrawPaddle(display, homePaddle);
    }
    else if (_xPos > display.width()-10){
        redrawPaddle(display, awayPaddle);
    }
    display.display();
}

void BallClass::checkPaddleCollision(PaddleClass &paddle){
    int primaryVel;
    int secondaryVel;
    int pos;
    int delt;
    int left;
    int inc;
    int velMag = 2;
    int paddleStart;
    int paddleEnd;
    delt = floor(paddle._paddleLength/5);
    left = paddle._paddleLength - 5*delt;
    inc = ceil(left/2);
    if (paddle._paddleType == "breakout"){
        pos = _xPos;
        primaryVel = velMag*sign(_yVel);
        secondaryVel = _xVel;
        paddleStart = 1;
        paddleEnd = 2;
    }
    else{
        pos = _yPos;
        primaryVel = velMag*sign(_xVel);
        secondaryVel = _yVel;
        paddleStart = 0;
        paddleEnd = 1;
    }
    if (pos >= paddle._paddlePos[0]-paddleStart && pos <= paddle._paddlePos[delt+inc-1]){
        primaryVel = -primaryVel;
        secondaryVel = -2;
    }
    else if (pos >= paddle._paddlePos[delt+inc] && pos <= paddle._paddlePos[2*delt+inc-1]){
        primaryVel = -primaryVel;
        secondaryVel = -1;
    }
    else if (pos >= paddle._paddlePos[2*delt+inc] && pos <= paddle._paddlePos[3*delt+inc-1]){
        primaryVel = -primaryVel;
        secondaryVel = 0;
    }
    else if (pos >= paddle._paddlePos[3*delt+inc] && pos <= paddle._paddlePos[4*delt+inc-1]){
        primaryVel = -primaryVel;
        secondaryVel = 1;
    }
    else if (pos >= paddle._paddlePos[4*delt+inc] && pos <= paddle._paddlePos[paddle._paddleLength-1]+paddleEnd){
        primaryVel = -primaryVel;
        secondaryVel = 2;
    }
    if (paddle._paddleType == "breakout"){
        _yVel = primaryVel;
        _xVel = secondaryVel;
    }
    else{
        _xVel = primaryVel;
        _yVel = secondaryVel;
    }
}

void BallClass::redrawPaddle(Adafruit_SSD1306 &display, PaddleClass &paddle){
   if (paddle._paddleType == "breakout"){
        for (int y = paddle._boardPos; y <= paddle._boardPos + 1; y++){
            for (int x = paddle._paddleRangeMin; x < paddle._paddleRangeMax; x++) {
                if (display.getPixel(x,y) == 0){
                    display.drawPixel(x,y,SSD1306_WHITE);
                }
            }
        }
    }
    else{
        for (int x = paddle._boardPos; x <= paddle._boardPos + 1; x++){
            for (int y = paddle._paddleRangeMin; y < paddle._paddleRangeMax; y++) {
                if (display.getPixel(x,y) == 0){
                    display.drawPixel(x,y,SSD1306_WHITE);
                }
            }
        }
    }
}

void BallClass::resetLaunch(Adafruit_SSD1306& display, PaddleClass &paddle){
    int randNum = random(1,3);
    paddle.drawPaddle(display,0,"BLACK");
    paddle._paddleRangeMin = display.width()/2 - paddle._paddleLength/2;
    paddle._paddleRangeMax = display.width()/2 + paddle._paddleLength/2;
    delay(1500);
    _launchBall = 0;
    if (randNum == 1){
        _xVel = 1;
    }
    else{
        _xVel = -1;
    }
    _yVel = -1;
    paddle.drawPaddle(display, 0, "WHITE");
    _xPos = paddle._paddlePos[paddle._paddleLength/2];
    _yPos = paddle._boardPos-1;
    _prevXPos = _xPos;
    _prevYPos = _yPos;
    drawBall(display, "WHITE");

}

void BallClass::checkBlockCollision(Adafruit_SSD1306& display, GameHarness &gameHarness){
    int flag = 0;
    for (int i = gameHarness._numRows; i >= 0; i--){
        for (int j = 0; j < gameHarness._numCols; j++){
            if (_xPos >= gameHarness._blockArr[i][j][0] && _xPos <= gameHarness._blockArr[i][j][0]+gameHarness._blockWidth){ // second & third iteration
                if (_yPos <= gameHarness._blockArr[i][j][1]+1 && _yPos >= gameHarness._blockArr[i][j][1]-1){ // first & second iteration
                    _yVel = -2;
                    if (display.getPixel(gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1])==1){
                        gameHarness._numBlocks--;
                    }
                    gameHarness.drawBlock(display,gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
                else if (_yPos <= gameHarness._blockArr[i][j][1]+gameHarness._blockHeight+1 && _yPos >= gameHarness._blockArr[i][j][1]+gameHarness._blockHeight-1){ // second iteration
                    _yVel = 2;
                    if (display.getPixel(gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1])==1){
                        gameHarness._numBlocks--;
                    }
                    gameHarness.drawBlock(display,gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
            }

            if (_yPos <= gameHarness._blockArr[i][j][1]+gameHarness._blockHeight && _yPos >= gameHarness._blockArr[i][j][1]){ // third iteration
                if (_xPos >= gameHarness._blockArr[i][j][0]-1 && _xPos <= gameHarness._blockArr[i][j][0]+1){
                    _xVel = -1;
                    if (display.getPixel(gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1])==1){
                        gameHarness._numBlocks--;
                    }
                    gameHarness.drawBlock(display,gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
                else if (_xPos-1 <= gameHarness._blockArr[i][j][0]+gameHarness._blockWidth && _xPos-1 >= gameHarness._blockArr[i][j][0]+gameHarness._blockWidth-3){ // second iteration
                    _xVel = 1;
                    if (display.getPixel(gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1])==1){
                        gameHarness._numBlocks--;
                    }
                    gameHarness.drawBlock(display,gameHarness._blockArr[i][j][0],gameHarness._blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
            }
            if (flag == 1){
                gameHarness._blockArr[i][j][0] = 1000;
                gameHarness._blockArr[i][j][1] = 1000;
                flag = 0;
            }

        }
    }
}