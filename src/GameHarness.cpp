#include "GameHarness.h" // Bind the implementation to your header file
#include "MenuClass.h" // Bind the implementation to your header file
#include "TextFunctions.h" // Bind the implementation to your header file
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PaddleClass.h>
#include <BallClass.h>

// Constructor implementation
GameHarness::GameHarness(Adafruit_SSD1306& display): _display(display) {
  _display = display;
}

void GameHarness::createScoreboard(Adafruit_SSD1306 &display) {
  display.setCursor(20,5);
  display.print(_homeScore);
  display.setCursor(102,5);
  display.print(_awayScore);
}

void GameHarness::createBreakoutBoard(Adafruit_SSD1306 &display){
    int xPos = _sideMargin+1;
    int yPos = _topMargin+1;
    int startXPos = xPos;
    for (int i = 0; i < _numRows; i++){
        for (int j = 0; j < _numCols; j++){
            _blockArr[i][j][0] = xPos;
            _blockArr[i][j][1] = yPos;
            drawBlock(display,xPos,yPos,"WHITE");
            xPos = xPos + _blockWidth + 1;
        }
        yPos = yPos + _blockHeight+1;
        xPos = startXPos;
    }
}

void GameHarness::drawBlock(Adafruit_SSD1306 &display, int xPos, int yPos, String color){
    if (color == "WHITE"){
        for (int i = 0; i < _blockWidth-1; i++){
            for (int j = 0; j < _blockHeight-1; j++){
                display.drawPixel(xPos+i,yPos+j,SSD1306_WHITE);
            }
        }
    }
    else{
        for (int i = 0; i < _blockWidth-1; i++){
            for (int j = 0; j < _blockHeight-1; j++){
                display.drawPixel(xPos+i,yPos+j,SSD1306_BLACK);
            }
        }
    }
}

void GameHarness::updateLives(Adafruit_SSD1306& display){
    for (int j = 0; j < _numLives-1; j++){
        for (int x = _livesArr[j][0]-1; x <= _livesArr[j][0]; x++){
            for (int y = _livesArr[j][1]-1; y <= _livesArr[j][1]; y++){
                display.drawPixel(x, y, SSD1306_WHITE);
            }
        }
    }
}

void GameHarness::populateLives(){
    int xPos = _sideMargin-1;
    int yPos = _display.height() - 4;
    for (int j = 0; j < _maxLives-1; j++){
        _livesArr[j][0] = xPos;
        _livesArr[j][1] = yPos;
        yPos = yPos-5;
    }
}

void GameHarness::checkBlockCollision(Adafruit_SSD1306& display, BallClass &ball){
    int flag = 0;
    for (int i = _numRows; i >= 0; i--){
        for (int j = 0; j < _numCols; j++){
            if (ball._xPos >= _blockArr[i][j][0] && ball._xPos <= _blockArr[i][j][0]+_blockWidth){ // second & third iteration
                if (ball._yPos <= _blockArr[i][j][1]+1 && ball._yPos >= _blockArr[i][j][1]-1){ // first & second iteration
                    ball._yVel = -2;
                    if (display.getPixel(_blockArr[i][j][0],_blockArr[i][j][1])==1){
                        _numBlocks--;
                    }
                    drawBlock(display,_blockArr[i][j][0],_blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
                else if (ball._yPos <= _blockArr[i][j][1]+_blockHeight+1 && ball._yPos >= _blockArr[i][j][1]+_blockHeight-1){ // second iteration
                    ball._yVel = 2;
                    if (display.getPixel(_blockArr[i][j][0],_blockArr[i][j][1])==1){
                        _numBlocks--;
                    }
                    drawBlock(display,_blockArr[i][j][0],_blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
            }

            if (ball._yPos <= _blockArr[i][j][1]+_blockHeight && ball._yPos >= _blockArr[i][j][1]){ // third iteration
                if (ball._xPos >= _blockArr[i][j][0]-1 && ball._xPos <= _blockArr[i][j][0]+1){
                    ball._xVel = -1;
                    if (display.getPixel(_blockArr[i][j][0],_blockArr[i][j][1])==1){
                        _numBlocks--;
                    }
                    drawBlock(display,_blockArr[i][j][0],_blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
                else if (ball._xPos-1 <= _blockArr[i][j][0]+_blockWidth && ball._xPos-1 >= _blockArr[i][j][0]+_blockWidth-3){ // second iteration
                    ball._xVel = 1;
                    if (display.getPixel(_blockArr[i][j][0],_blockArr[i][j][1])==1){
                        _numBlocks--;
                    }
                    drawBlock(display,_blockArr[i][j][0],_blockArr[i][j][1],"BLACK");
                    flag = 1;
                }
            }
            if (flag == 1){
                _blockArr[i][j][0] = 1000;
                _blockArr[i][j][1] = 1000;
                flag = 0;
            }

        }
    }
}

void GameHarness::resetGame(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle){
    homePaddle._paddleRangeMin = display.height()/2 - homePaddle._paddleLength/2;
    homePaddle._paddleRangeMax = display.height()/2 + homePaddle._paddleLength/2;
    awayPaddle._paddleRangeMin = display.height()/2 - awayPaddle._paddleLength/2;
    awayPaddle._paddleRangeMax = display.height()/2 + awayPaddle._paddleLength/2;
    pongBall._xPos = display.width()/2;
    pongBall._yPos = display.height()/2;
    pongBall._prevXPos = pongBall._xPos;
    pongBall._prevYPos = pongBall._yPos;
    pongBall._xVel = -1;
    pongBall._yVel = 0;
    _awayScore = 0;
    _homeScore = 0;
    display.clearDisplay();
    display.display();
}

void GameHarness::resetGame(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle){
    _numLives = _maxLives;
    _score = 0;
    _numBlocks = _numRows*_numCols;
    breakoutPaddle._paddleRangeMin = display.width()/2 - breakoutPaddle._paddleLength/2;
    breakoutPaddle._paddleRangeMax = display.width()/2 + breakoutPaddle._paddleLength/2;
    breakoutBall._launchBall = 0;
    if (random(1,3) == 1){
        breakoutBall._xVel = 1;
    }
    else{
        breakoutBall._xVel = -1;
    }
    breakoutBall._yVel = -1;
    breakoutBall._xPos = breakoutPaddle._paddlePos[breakoutPaddle._paddleLength/2];
    breakoutBall._yPos = breakoutPaddle._boardPos-1;
    breakoutBall._prevXPos = breakoutBall._xPos;
    breakoutBall._prevYPos = breakoutBall._yPos;
}

void GameHarness::updateScore(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle, MenuClass &menu, int &startGameFlag){
        
    if (_numBlocks == 0){
        if (breakoutBall._yPos > display.height()/2){
            createBreakoutBoard(display);
            _score = _score + 10*(_numRows*_numCols);
            _numBlocks = _numRows*_numCols;
        }
    }

    if (breakoutBall._yPos > display.height() || breakoutBall._xPos < 0 || breakoutBall._xPos > display.width()+1){
        _numLives--;
        if (_numLives > 0){
            breakoutBall.resetLaunch(display, breakoutPaddle);
        }
        for (int x = _livesArr[_numLives-1][0]-1; x <= _livesArr[_numLives-1][0]; x++){
            for (int y = _livesArr[_numLives-1][1]-1; y <= _livesArr[_numLives-1][1]; y++){
                display.drawPixel(x, y, SSD1306_BLACK);
            }
        }
        updateLives(display);
        display.display();
    }

    if (_numLives == 0){
        _gameMode = "menu";
        menu._menuMode = 3;
        startGameFlag = 1;
        for (int i = 0; i < _numRows; i++){
            for (int j = 0; j < _numCols; j++){
                if (_blockArr[i][j][0] == 1000 && _blockArr[i][j][1] == 1000){
                    _score = _score+10;
                }
            }
        }
        TextFunctions txtFuncs(100, 5, 32, display);
        display.clearDisplay();
        char result[30];
        char arr1[] = "You scored ";
        char buffer[9];
        itoa(_score,buffer,10);
        strcpy(result,arr1);
        strcat(result,buffer);
        txtFuncs.drawCenteredText(result,display);
        delay(1500);
        display.clearDisplay();
        txtFuncs.drawCenteredText("Game Over",display);
        delay(1500);
        display.clearDisplay();

        resetGame(display, breakoutBall, breakoutPaddle);
        populateLives();
        menu.displayEndMenu(display);
    }
}

void GameHarness::updateScore(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle, MenuClass &menu, int &startGameFlag){
    TextFunctions txtFuncs(100, 5, 32, display);
    String winner;
    if (pongBall._xPos < 0 || pongBall._xPos > display.width()){
        if (pongBall._xPos < 0){
            _awayScore = _awayScore+1;
            winner = "away";
        }
        else{
            _homeScore = _homeScore+1;
            winner = "home";
        }
        createScoreboard(display);
        display.display();
        delay(1500);

        if(_homeScore == 7 || _awayScore == 7){
            if (_homeScore == 7){
                txtFuncs.drawCenteredText("You win!",display);
                delay(1500);
            }
            else{
                txtFuncs.drawCenteredText("You lose!",display);
                delay(1500);
            }
            resetGame(display, pongBall, homePaddle, awayPaddle);
            _gameMode = "menu";
            startGameFlag = 1;
            menu._menuMode = 3;
            menu.displayEndMenu(display);
        }
        else{
            resetMatch(display, pongBall, homePaddle, awayPaddle, winner);
        }
    }
}
