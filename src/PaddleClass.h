#ifndef PADDLECLASS_H    // Include guard: Prevents duplicate compilation errors
#define PADDLECLASS_H
#include <Adafruit_SSD1306.h>
#include <tuple>
#include <utility>

class BallClass;

class PaddleClass {
  private:
    Adafruit_SSD1306& _display;

  public:
    // Constructor: Runs automatically when a class instance is created
    int _paddleLength = 15;
    int _boardPos = 0;
    int _paddleRangeMin;
    int _paddleRangeMax;
    const static int _MAX_COLUMNS = 24;
    int _paddlePos[_MAX_COLUMNS];
    int _activeRows;
    int _activeCols;
    int _counter = 0;
    int _paddleVel = 0;
    int _t = 0;
    int _calcFlag = 1;
    int _delt = 0;
    String _paddleType;

    PaddleClass(Adafruit_SSD1306& display, String paddleType); 

    void movePaddleDown(Adafruit_SSD1306& display, int increment);
    void movePaddleUp(Adafruit_SSD1306& display, int increment);
    void movePaddleLeft(Adafruit_SSD1306 &display, BallClass &breakoutBall, int increment);
    void movePaddleRight(Adafruit_SSD1306 &display, BallClass &breakoutBall, int increment);
    void drawPaddle(Adafruit_SSD1306& display, int increment, String color);
    void moveAwayPaddle(Adafruit_SSD1306& display, BallClass &ball);
};

#endif