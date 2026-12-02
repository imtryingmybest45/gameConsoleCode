#include "PongClass.h" // Bind the implementation to your header file
#include "MenuClass.h" // Bind the implementation to your header file
#include "TextFunctions.h" // Bind the implementation to your header file
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PaddleClass.h>
#include <BallClass.h>

// Constructor implementation
PongClass::PongClass(Adafruit_SSD1306& display): _display(display) {
  _display = display;

}

void PongClass::gameStartup(Adafruit_SSD1306 &display, PaddleClass &homePaddle, PaddleClass &awayPaddle, BallClass &ball) {
  TextFunctions txtFuncs(100, 5, 32, display);
  display.clearDisplay();
  display.setCursor(0,0);
  txtFuncs.drawCenteredText("Are you aready to play pong?",display);
  delay(1500);
  display.clearDisplay();
  homePaddle.drawPaddle(display, 0, "WHITE");
  awayPaddle.drawPaddle(display, 0, "WHITE");
  ball.createBall(display);
}

void PongClass::createScoreboard(Adafruit_SSD1306 &display) {
  display.setCursor(20,5);
  display.print(_homeScore);
  display.setCursor(102,5);
  display.print(_awayScore);
}

void PongClass::resetMatch(Adafruit_SSD1306 &display, PaddleClass &homePaddle, PaddleClass &awayPaddle, BallClass &ball, String winner){
  display.clearDisplay();
  homePaddle._paddleRangeMin = display.height()/2 - homePaddle._paddleLength/2;
  homePaddle._paddleRangeMax = display.height()/2 + homePaddle._paddleLength/2;
  awayPaddle._paddleRangeMin = display.height()/2 - awayPaddle._paddleLength/2;
  awayPaddle._paddleRangeMax = display.height()/2 + awayPaddle._paddleLength/2;
  ball._xPos = display.width()/2;
  ball._yPos = display.height()/2;
  ball._prevXPos = ball._xPos;
  ball._prevYPos = ball._yPos;
  if (winner == "home"){
    ball._xVel = -1;
  }
  else{
    ball._xVel = 1;
  }
  ball._yVel = 0;
  homePaddle.drawPaddle(display, 0, "WHITE");
  awayPaddle.drawPaddle(display, 0, "WHITE");
  ball.createBall(display);
  display.display();
}

void PongClass::resetGame(Adafruit_SSD1306 &display, PaddleClass &homePaddle, PaddleClass &awayPaddle, BallClass &ball){
  homePaddle._paddleRangeMin = display.height()/2 - homePaddle._paddleLength/2;
  homePaddle._paddleRangeMax = display.height()/2 + homePaddle._paddleLength/2;
  awayPaddle._paddleRangeMin = display.height()/2 - awayPaddle._paddleLength/2;
  awayPaddle._paddleRangeMax = display.height()/2 + awayPaddle._paddleLength/2;
  ball._xPos = display.width()/2;
  ball._yPos = display.height()/2;
  ball._prevXPos = ball._xPos;
  ball._prevYPos = ball._yPos;
  ball._xVel = -1;
  ball._yVel = 0;
  _awayScore = 0;
  _homeScore = 0;
  display.clearDisplay();
}
