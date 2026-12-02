#ifndef GAMEHARNESS_H    // Include guard: Prevents duplicate compilation errors
#define GAMEHARNESS_H

#include <Arduino.h> // Allows the use of built-in Arduino functions like digitalWrite()
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PaddleClass.h>
#include <BallClass.h>
#include <tuple>
#include <TextFunctions.h>
#include <MenuClass.h>

class TextFunctions;
class BallClass;
class PaddleClass;
class MenuClass;

class GameHarness {
  private:
    Adafruit_SSD1306& _display;

  public:
    // Constructor: Runs automatically when a class instance is created
    int _homeScore = 0;
    int _awayScore = 0;
    String _gameMode = "menu";
    int _breakoutScore = 0;
    const static int _maxLives = 5;
    int _numLives = _maxLives;
    const static int _MAX_BLOCK_ROWS = 5;
    const static int _MAX_BLOCK_COLUMNS = 30;
    int _blockHeight = 4;
    int _blockWidth = 9;
    int _topMargin = 4;
    int _botMargin = 8;
    int _sideMargin = 4;
    int _numCols = (_display.width()-(2*_sideMargin))/(_blockWidth+1);
    int _numRows = 4;
    int _blockArr[_MAX_BLOCK_ROWS][_MAX_BLOCK_COLUMNS][2];
    int _numBlocks = _numRows*_numCols;
    int _livesArr[_maxLives-1][2];
    int _score = 0;

    GameHarness(Adafruit_SSD1306& display); 

    template <typename... Args>
    void gameStartup(Args&... args){

        constexpr size_t count = sizeof...(args);
        auto& display = std::get<0>(std::tie(args...));
        TextFunctions txtFuncs(100, 5, 32, display);
        
        if constexpr (count==3){
            auto& breakoutBall = std::get<1>(std::tie(args...));
            auto& breakoutPaddle = std::get<2>(std::tie(args...));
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
        else if constexpr (count==4){
            auto& pongBall = std::get<1>(std::tie(args...));
            auto& homePaddle = std::get<2>(std::tie(args...));
            auto& awayPaddle = std::get<3>(std::tie(args...));
            display.clearDisplay();
            display.setCursor(0,0);
            txtFuncs.drawCenteredText("Are you aready to play pong?",display);
            delay(1500);
            display.clearDisplay();
            homePaddle.drawPaddle(display, 0, "WHITE");
            awayPaddle.drawPaddle(display, 0, "WHITE");
            pongBall.createBall(display);
        }
        else{
            display.clearDisplay();
            display.setCursor(0, 0);
            txtFuncs.drawCenteredText("Are you aready to play snake?", display);
            delay(1500);
            display.clearDisplay();
        }
    };

    template <typename... Args>
    void resetMatch(Args&... args){
        constexpr size_t count = sizeof...(args);
        auto& display = std::get<0>(std::tie(args...));
        if constexpr (count==3){
            auto& breakoutBall = std::get<1>(std::tie(args...));
            auto& breakoutPaddle = std::get<2>(std::tie(args...));
        }
        else{
            auto& pongBall = std::get<1>(std::tie(args...));
            auto& homePaddle = std::get<2>(std::tie(args...));
            auto& awayPaddle = std::get<3>(std::tie(args...));
            auto& winner = std::get<4>(std::tie(args...));
            display.clearDisplay();
            homePaddle._paddleRangeMin = display.height()/2 - homePaddle._paddleLength/2;
            homePaddle._paddleRangeMax = display.height()/2 + homePaddle._paddleLength/2;
            awayPaddle._paddleRangeMin = display.height()/2 - awayPaddle._paddleLength/2;
            awayPaddle._paddleRangeMax = display.height()/2 + awayPaddle._paddleLength/2;
            pongBall._xPos = display.width()/2;
            pongBall._yPos = display.height()/2;
            pongBall._prevXPos = pongBall._xPos;
            pongBall._prevYPos = pongBall._yPos;
            if (winner == "home"){
                pongBall._xVel = -1;
            }
            else{
                pongBall._xVel = 1;
            }
            pongBall._yVel = 0;
            homePaddle.drawPaddle(display, 0, "WHITE");
            awayPaddle.drawPaddle(display, 0, "WHITE");
            pongBall.createBall(display);
        }
        display.display();
    }

    void createScoreboard(Adafruit_SSD1306& display);
    void createBreakoutBoard(Adafruit_SSD1306& display);
    void drawBlock(Adafruit_SSD1306& display, int xPos, int yPos, String color);
    void updateLives(Adafruit_SSD1306& display);
    void populateLives();
    void checkBlockCollision(Adafruit_SSD1306& display, BallClass &ball);
    void updateScore(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle, MenuClass &menu, int &startGameFlag);
    void updateScore(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle, MenuClass &menu, int &startGameFlag);
    void resetGame(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle);
    void resetGame(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle);

};

#endif