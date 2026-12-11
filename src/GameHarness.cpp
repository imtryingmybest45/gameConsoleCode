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

void GameHarness::gameStartup(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle){
    TextFunctions txtFuncs(100, 5, 32, display);
    display.clearDisplay();
    display.setCursor(0,0);
    txtFuncs.drawCenteredText("Are you aready to play pong?",display);
    delay(1500);
    display.clearDisplay();
    homePaddle.drawPaddle(display, 0, "WHITE");
    awayPaddle.drawPaddle(display, 0, "WHITE");
    pongBall.createBall(display);
}

void GameHarness::gameStartup(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle){
    TextFunctions txtFuncs(100, 5, 32, display);
    display.clearDisplay();
    display.setCursor(0, 0);
    txtFuncs.drawCenteredText("Are you aready to play breakout?", display);
    delay(1500);
    display.clearDisplay();
    breakoutPaddle.drawPaddle(display, 0, "WHITE");
    breakoutBall._xPos = breakoutPaddle._paddlePos[breakoutPaddle._paddleLength/2];
    breakoutBall._yPos = breakoutPaddle._boardPos-1;
    breakoutBall._prevXPos = breakoutBall._xPos;
    breakoutBall._prevYPos = breakoutBall._yPos;
    breakoutBall.drawBall(display, "WHITE");
    populateLives();
    updateLives(display);
    breakoutBall._launchBall = 0;
    if (random(1,3) == 1){
        breakoutBall._xVel = 1;
    }
    else{
        breakoutBall._xVel = -1;
    }
    breakoutBall._yVel = -1;
    createBreakoutBoard(display);
    display.display();
}

void GameHarness::gameStartup(Adafruit_SSD1306 &display, SnakeClass &snake){
    TextFunctions txtFuncs(100, 5, 32, display);
    display.clearDisplay();
    display.setCursor(0, 0);
    txtFuncs.drawCenteredText("Are you aready to play snake?", display);
    delay(1500);
    display.clearDisplay();
    /*display.setCursor(5,5);
    display.print(_score);*/
    snake.createSnake(display, *this);
    spawnFood(display, snake);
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

void GameHarness::drawBreakoutBoard(Adafruit_SSD1306 &display){
    for (int i = 0; i < _numRows; i++){
        for (int j = 0; j < _numCols; j++){
            if(_blockArr[i][j][0] < 1000){
                drawBlock(display,_blockArr[i][j][0],_blockArr[i][j][1],"WHITE");
            }
        }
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

void GameHarness::resetGame(Adafruit_SSD1306 &display, SnakeClass &snake){
    snake._currentLength = snake._initialLength;
    _spawnFlag = 1;
    _eatFood = 0;
    snake._dirCounter = 2;
    snake._gameOver = 0;
}

void GameHarness::updateScore(Adafruit_SSD1306 &display, MenuClass &menu, char (&initials)[5][4][3], int (&highScores)[5][3]){
    TextFunctions txtFuncs(100, 5, 32, display);
    display.clearDisplay();
    char result[25];
    char arr1[] = "You scored ";
    char buffer[7];
    itoa(_score,buffer,10);
    strcpy(result,arr1);
    strcat(result,buffer);
    txtFuncs.drawCenteredText(result,display);
    delay(1500);
    display.clearDisplay();
    if (_score <= highScores[4][1]){
        txtFuncs.drawCenteredText("Game Over",display);
        delay(1500);
        display.clearDisplay();
        _score = 0;
        menu.displayEndMenu(display);
    }
    else{
        txtFuncs.drawCenteredText("New Highscore!",display);
        delay(1500);
        display.clearDisplay();
        menu._menuInd = 0;
        for (int i = 0; i < 3; i++){
            menu._initialsString[i] = 'A';
        }
        menu.dispSetInitials(display);
    }
}

void GameHarness::updateScore(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle, MenuClass &menu, int &startGameFlag, char (&initials)[5][4][3], int (&highScores)[5][3]){
        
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
        if (_score <= highScores[4][2]){
            txtFuncs.drawCenteredText("Game Over",display);
            delay(1500);
            display.clearDisplay();
            resetGame(display, breakoutBall, breakoutPaddle);
            _score = 0;
            populateLives();
            menu.displayEndMenu(display);
        }
        else{
            txtFuncs.drawCenteredText("New Highscore!",display);
            delay(1500);
            display.clearDisplay();
            menu._menuInd = 0;
            for (int i = 0; i < 3; i++){
                menu._initialsString[i] = 'A';
            }
            menu.dispSetInitials(display);
            resetGame(display, breakoutBall, breakoutPaddle);
        }
    }
}

void GameHarness::updateScore(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle, MenuClass &menu, int &startGameFlag, char (&initials)[5][4][3], int (&highScores)[5][3]){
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
                _score++;
                delay(1500);
                resetGame(display, pongBall, homePaddle, awayPaddle);
                menu.displayEndMenu(display);
            }
            else{
                txtFuncs.drawCenteredText("You lose!",display);
                delay(1500);
                resetGame(display, pongBall, homePaddle, awayPaddle);
                if (_score > highScores[4][0]){
                    txtFuncs.drawCenteredText("New Highscore!",display);
                    delay(1500);
                    display.clearDisplay();
                    menu._menuInd = 0;
                    for (int i = 0; i < 3; i++){
                        menu._initialsString[i] = 'A';
                    }
                    menu.dispSetInitials(display);
                }
                else{
                    menu.displayEndMenu(display);
                }
            }
            _gameMode = "menu";
            startGameFlag = 1;
        }
        else{
            resetMatch(display, pongBall, homePaddle, awayPaddle, winner);
        }
    }
}

void GameHarness::generateFoodPosition(Adafruit_SSD1306 &display, SnakeClass &snake){
    int flag = 1;
    int xPos; int yPos;
    //int scoreSize = 0;

    xPos = random(3,display.width()-2);
    yPos = random(3,display.height()-2);

    /*for (int i = 0; i < 25; i++){
        if (_scorePos[i][0] == 0 && _scorePos[i][1]==0){
            scoreSize = i;
            break;
        }
    }*/

    while (flag == 1){
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < snake._currentLength; j++){
                if (xPos == snake._snakeInfo[i][j][0] && yPos == snake._snakeInfo[i][j][1]){
                    flag = 1;
                    xPos = random(3,display.width()-2);
                    yPos = random(3,display.height()-2);
                    break;
                }
                else{
                    flag = 0;
                }
            }
        }
        /*if (flag == 0){
            for (int i = 0; i < scoreSize; i++){
                if (xPos == _scorePos[i][0] && yPos == _scorePos[i][1]){
                    flag = 1;
                    xPos = random(3,display.width()-2);
                    yPos = random(3,display.height()-2);
                    break;
                }
                else{
                    flag = 0;
                }
            }
        }*/
    }

    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            _foodPos[i][j][0] = xPos-j;
            _foodPos[i][j][1] = yPos-i;
        }
    }
}
 

void GameHarness::spawnFood(Adafruit_SSD1306 &display, SnakeClass &snake){

    if (_spawnFlag == 1){
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < 2; j++){
                display.drawPixel(_foodPos[i][j][0],_foodPos[i][j][1],SSD1306_BLACK);
            }
        }

        generateFoodPosition(display, snake);


        for (int i = 0; i < 2; i++){
            for (int j = 0; j < 2; j++){
                display.drawPixel(_foodPos[i][j][0],_foodPos[i][j][1],SSD1306_WHITE);
            }
        }
        
        _spawnFlag = 0;
    }

    for (int i = 0; i < 2; i++){
        for (int j =0; j < 2; j++){
            if (display.getPixel(_foodPos[i][j][0],_foodPos[i][j][1])==0){
                display.drawPixel(_foodPos[i][j][0],_foodPos[i][j][1],SSD1306_WHITE);
            }
        }
    }
}

void GameHarness::checkFood(Adafruit_SSD1306 &display, SnakeClass &snake){

    _eatFood = 0;
    for (int k = 0; k < 2; k++){
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < 2; j++){
                if (_foodPos[i][j][0] == snake._snakeInfo[k][0][0] && _foodPos[i][j][1] == snake._snakeInfo[k][0][1]){
                    _eatFood = 1;
                    break;
                }
            }
        }
    }
    if (_eatFood == 1){
        if (snake._currentLength < snake._MAX_COLUMNS-4){
            snake.increaseLength();
        }
        _score++;
        /*for (int i = 0; i < 25; i++){
            _scorePos[i][0] = 0;
            _scorePos[i][1] = 0;
        }
        display.clearDisplay();
        display.setCursor(5,5);
        display.print(_score);*/
        _spawnFlag = 1;
    }

    //getPixelsFromCanvas(display, 5, 5);
}

void GameHarness::calcHighScoreInd(char (&initials)[5][4][3], int (&highScores)[5][3], MenuClass &menu){
    int row = 0;
    int tempVar = 0;
    row = menu._gameMode;
    for (int i = 4; i >= 0; i--){
        if (_score > highScores[i][row]){
            _hsUpdateInd = i;
        }
    }
    for (int i = 4; i >= _hsUpdateInd+1; i--){
        tempVar = highScores[i-1][row];
        highScores[i][row] = tempVar;
        for (int j = 0; j < 3; j++){
            tempVar = initials[i-1][j][row];
            initials[i][j][row] = tempVar;
        }
    }
    highScores[_hsUpdateInd][row] = _score;
    for (int i = 0; i < 3; i++){
        initials[_hsUpdateInd][i][row] = menu._initialsString[i];
    }
    _score = 0;
}

void GameHarness::resumeGame(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle){
    homePaddle.drawPaddle(display, 0, "WHITE");
    awayPaddle.drawPaddle(display, 0, "WHITE");
    pongBall.drawBall(display, "WHITE");
}

/*void GameHarness::getPixelsFromCanvas(Adafruit_SSD1306 &display, int16_t startX, int16_t startY) {
  // Create a 1-bit offscreen canvas (e.g., 32x32 pixels)
  GFXcanvas1 canvas(20, 20);
  canvas.setCursor(0, 0);
  char buffer[7];
  itoa(_score,buffer,10);
  canvas.print(buffer);
  int count = 0;
  // Scan the canvas for active pixels (1 = drawn, 0 = empty)
  for (int16_t y = 0; y < canvas.height(); y++) {
    for (int16_t x = 0; x < canvas.width(); x++) {
      if (canvas.getPixel(x, y)) {
        int16_t actualX = startX + x;
        int16_t actualY = startY + y;
        _scorePos[count][0] = actualX;
        _scorePos[count][1] = actualY;
        if (display.getPixel(actualX,actualY)==0){
            display.drawPixel(actualX,actualY, SSD1306_WHITE);
        }
        count++;
      }
    }
  }
}*/