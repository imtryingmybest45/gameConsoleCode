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
#include <SnakeClass.h>

class TextFunctions;
class BallClass;
class PaddleClass;
class MenuClass;
class SnakeClass;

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
    int _spawnFlag;
    int _eatFood;
    int _foodPos[2][2][2];
    int _hsUpdateInd = 0;
    //int _scorePos[25][2];

    GameHarness(Adafruit_SSD1306& display); 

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

    void gameStartup(Adafruit_SSD1306& display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle);
    void gameStartup(Adafruit_SSD1306& display, BallClass &breakoutBall, PaddleClass &breakoutPaddle);
    void gameStartup(Adafruit_SSD1306& display, SnakeClass &snake);
    void createScoreboard(Adafruit_SSD1306& display);
    void createBreakoutBoard(Adafruit_SSD1306& display);
    void drawBlock(Adafruit_SSD1306& display, int xPos, int yPos, String color);
    void updateLives(Adafruit_SSD1306& display);
    void populateLives();
    void updateScore(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle, MenuClass &menu, int &startGameFlag, char (&initials)[5][4][3], int (&highScores)[5][3]);
    void updateScore(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle, MenuClass &menu, int &startGameFlag, char (&initials)[5][4][3], int (&highScores)[5][3]);
    void updateScore(Adafruit_SSD1306 &display, MenuClass &menu, char (&initials)[5][4][3], int (&highScores)[5][3]);
    void resetGame(Adafruit_SSD1306 &display, BallClass &breakoutBall, PaddleClass &breakoutPaddle);
    void resetGame(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle);
    void resetGame(Adafruit_SSD1306 &display, SnakeClass &snake);
    void generateFoodPosition(Adafruit_SSD1306 &display, SnakeClass &snake);
    void spawnFood(Adafruit_SSD1306 &display, SnakeClass &snake);
    void checkFood(Adafruit_SSD1306 &display, SnakeClass &snake);
    void calcHighScoreInd(char (&initials)[5][4][3], int (&highScores)[5][3], MenuClass &menu);
    void drawBreakoutBoard(Adafruit_SSD1306 &display);
    void resumeGame(Adafruit_SSD1306 &display, BallClass &pongBall, PaddleClass &homePaddle, PaddleClass &awayPaddle);
    //void getPixelsFromCanvas(Adafruit_SSD1306 &display, int16_t startX, int16_t startY);

};

#endif