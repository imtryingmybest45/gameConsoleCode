#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <TextFunctions.h>
#include <MenuClass.h>
#include <PaddleClass.h>
#include <BallClass.h>
#include <SnakeClass.h>
#include <GameHarness.h>
#include <EEPROM.h>


#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
// On an arduino UNO:       A4(SDA), A5(SCL)
// On an arduino MEGA 2560: 20(SDA), 21(SCL)
// On an arduino LEONARDO:   2(SDA),  3(SCL), ...
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define NUMFLAKES 10
#define XPOS 0
#define YPOS 1
#define DELTAY 2


#define LOGO16_GLCD_HEIGHT 16
#define LOGO16_GLCD_WIDTH  16
static const unsigned char PROGMEM logo16_glcd_bmp[] =
{ B00000000, B11000000,
  B00000001, B11000000,
  B00000001, B11000000,
  B00000011, B11100000,
  B11110011, B11100000,
  B11111110, B11111000,
  B01111110, B11111111,
  B00110011, B10011111,
  B00011111, B11111100,
  B00001101, B01110000,
  B00011011, B10100000,
  B00111111, B11100000,
  B00111111, B11110000,
  B01111100, B11110000,
  B01110000, B01110000,
  B00000000, B00110000 };

#if (SSD1306_LCDHEIGHT != 64)
#endif

int switchStateV = 0;
int switchStateA = 0;
int switchStateW = 0;
int switchStateS = 0;
int switchStateD = 0;
int switchStatePower = 0;
int prevSwitchStatePower = 0;
TextFunctions txtFuncs(100, 5, 32, display);
MenuClass menu(100, 5, 32, display);

PaddleClass awayPaddle(display, "awayPaddle");
PaddleClass homePaddle(display, "homePaddle");
PaddleClass breakoutPaddle(display, "breakout");
BallClass pongBall(display, -1);
BallClass breakoutBall(display, 0);
SnakeClass snake(display);

GameHarness gameHarness(display);
int onFlag = 1;
int startGameFlag = 1;
int resumeGameFlag = 0;
String winner;
int physFlag = 1;
int powerCounter = 0;
int threshold = 100000;

char initials[5][4][3];
int highScores[5][3];

const int charAddress = 0;
const int intAddress = charAddress + sizeof(initials); // Equals 60


void setup()  {

    pinMode(2,INPUT); //S pin
    pinMode(4,INPUT); //W pin
    pinMode(5,INPUT); //A pin
    pinMode(12,INPUT); //D pin
    pinMode(13,INPUT); //V pin
    if (physFlag == 1){
        pinMode(11,INPUT);
    }
    else{
        pinMode(26, INPUT);
    }

    Serial.begin(9600);
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.display();
    delay(800);
    display.clearDisplay();
    display.display();

    display.setTextSize(1);             // Normal 1:1 pixel scale
    display.setTextColor(SSD1306_WHITE); // Draw white text
    display.setCursor(0, 0);

    txtFuncs.drawCenteredText("Welcome to my gaming console.",display);
    delay(2000);
    display.clearDisplay();
    menu.displayMenu(display);

    if (physFlag == 0){
        for (int k = 0; k < 3; k++){
            for (int i = 0; i < 5; i++){
                for (int j = 0; j < 4; j++){
                    if (j == 3){
                        initials[i][j][k] = '\0';
                    }
                    else{
                        initials[i][j][k] = 'A';
                    }
                }
                highScores[i][k] = 0;
            }
        }
    }
    else{
        /*for (int k = 0; k < 3; k++){
            for (int i = 0; i < 5; i++){
                for (int j = 0; j < 4; j++){
                    if (j == 3){
                        initials[i][j][k] = '\0';
                    }
                    else{
                        initials[i][j][k] = 'A';
                    }
                }
                highScores[i][k] = 0;
            }
        }
        EEPROM.put(charAddress,initials);
        EEPROM.put(intAddress,highScores);*/
        EEPROM.get(charAddress, initials);
        EEPROM.get(intAddress, highScores);
    }

}

void menuFunc(MenuClass &menu, Adafruit_SSD1306 &display, GameHarness &gameHarness, char (&initials)[5][4][3], int (&highScores)[5][3], int &startGameFlag, int &resumeGameFlag){
   if (menu._menuMode == 1){
        display.clearDisplay();
        menu.displayGameMenu(display);
   }
   else if (menu._menuMode == 2){
        if (menu._gameMenuOption == 0){
            if (menu._gameMode == 0){
                gameHarness._gameMode = "pong";
            }
            else if (menu._gameMode == 1){
                gameHarness._gameMode = "snake";
            }
            else{
                gameHarness._gameMode = "breakout";
            }
        }
        else if (menu._gameMenuOption == 1){
            menu.dispHighScores(display, initials, highScores);
        }
        else{
            display.clearDisplay();
            menu.displayMenu(display);
        }
   }
   else if (menu._menuMode == 3 || menu._menuMode == 4){
        if (menu._endGameOption == 0){
            if (menu._gameMode == 0){
                gameHarness._gameMode = "pong";
            }
            else if (menu._gameMode == 1){
                gameHarness._gameMode = "snake";
            }
            else if (menu._gameMode == 2){
                gameHarness._gameMode = "breakout";
            }
            if (menu._menuMode == 4){
                resumeGameFlag = 1;
                menu._menuMode = 3;
            }
        }
        else{
            startGameFlag = 1;
            gameHarness._gameMode = "menu";
            display.clearDisplay();
            gameHarness._score = 0;
            menu.displayMenu(display);
        }
   }
   else if (menu._menuMode == 5 && menu._menuInd == 3){
        gameHarness.calcHighScoreInd(initials, highScores, menu);
        EEPROM.put(charAddress, initials);
        EEPROM.put(intAddress, highScores);
        display.clearDisplay();
        menu.displayEndMenu(display);
   }
    delay(300);
}
void loop(){
  switchStateA = digitalRead(5);
  switchStateS = digitalRead(2);
  switchStateW = digitalRead(4);
  switchStateD = digitalRead(12);
  switchStateV = digitalRead(13);

  if (physFlag == 1){
    switchStatePower = digitalRead(11);
  }
  else{
    switchStatePower = digitalRead(26);
  }

  if (switchStatePower == 1){
    if(prevSwitchStatePower == 1){
        powerCounter++;
    }
    else{
        powerCounter = 0;
    }
  }

    if (switchStateV == 1){
      menuFunc(menu, display, gameHarness, initials, highScores, startGameFlag, resumeGameFlag);
      if (gameHarness._gameMode == "pong"){
        if (startGameFlag){
            gameHarness.resetGame(display, pongBall, homePaddle, awayPaddle);
            gameHarness.gameStartup(display, pongBall, homePaddle, awayPaddle);
            startGameFlag = 0;
        }
        else if (resumeGameFlag){
            display.clearDisplay();
            gameHarness.resumeGame(display, pongBall, homePaddle, awayPaddle);
            display.display();
            resumeGameFlag = 0;
        }
        else{
            display.clearDisplay();
            gameHarness._gameMode = "pause";
            menu.displayPauseMenu(display);
        }
      }
      else if (gameHarness._gameMode == "snake"){
        if (startGameFlag){
            gameHarness.resetGame(display, snake);
            gameHarness.gameStartup(display, snake);
            startGameFlag = 0;
        }
        else if (resumeGameFlag){
            display.clearDisplay();
            display.display();
            resumeGameFlag = 0;
        }
        else{
            display.clearDisplay();
            gameHarness._gameMode = "pause";
            menu.displayPauseMenu(display);
        }
      }
      else if (gameHarness._gameMode == "breakout"){
        if (startGameFlag){
            gameHarness.resetGame(display, breakoutBall, breakoutPaddle);
            gameHarness.gameStartup(display, breakoutBall, breakoutPaddle);
            startGameFlag = 0;
        }
        else if (resumeGameFlag){
            display.clearDisplay();
            gameHarness.drawBreakoutBoard(display);
            breakoutPaddle.drawPaddle(display, 0, "WHITE");
            display.display();
            resumeGameFlag = 0;
        }
        else{
             if (breakoutBall._launchBall == 0){
                breakoutBall._launchBall = 1;
                if (random(1,3) == 1){
                    breakoutBall._xVel = 1;
                }
                else{
                    breakoutBall._xVel = -1;
                }
                breakoutBall._yVel = -1;
            }
            else{
                display.clearDisplay();
                gameHarness._gameMode = "pause";
                menu.displayPauseMenu(display);
            }
        }
      }
    }

    if (switchStateA == 1){
        if (gameHarness._gameMode == "snake"){
            if (snake._snakeInfo[0][0][2]==0){
                snake.changeDirection(1);
            }
        }
        else if (gameHarness._gameMode == "breakout"){
            if (abs(breakoutBall._xVel)==2){
                breakoutPaddle.movePaddleLeft(display, breakoutBall, 4);
            }
            else{
                breakoutPaddle.movePaddleLeft(display, breakoutBall, 3);
            }
        }
        else if (gameHarness._gameMode == "menu"){
            menu.menuLeft(display);
            delay(300);
        }
    }

    if (switchStateW == 1){
        if (gameHarness._gameMode == "pong"){
            homePaddle.movePaddleUp(display, 2);
        }
        else if (gameHarness._gameMode == "snake"){
            if (snake._snakeInfo[0][0][3] == 0){
                snake.changeDirection(2);
            }
        }
        else if (gameHarness._gameMode == "menu"){
            if (menu._menuMode < 4){
                menu.menuUp(display);
            }
            else{
                menu.menuUpLetter(display);
            }
            delay(300);
       }
       else if (gameHarness._gameMode == "pause"){
            menu.menuUp(display);
            delay(300);
       }
    }

    if (switchStateS == 1){
        if (gameHarness._gameMode == "pong"){
            homePaddle.movePaddleDown(display, 2);
        }
        else if (gameHarness._gameMode == "snake"){
            if (snake._snakeInfo[0][0][3]==0){
                snake.changeDirection(4);
            }
        }
        else if (gameHarness._gameMode == "menu"){
            if (menu._menuMode < 4){
                menu.menuDown(display);
            }
            else{
                menu.menuDownLetter(display);
            }
            delay(300);
       }
       else if (gameHarness._gameMode == "pause"){
            menu.menuDown(display);
            delay(300);
       }
    }

    if (switchStateD == 1){
        if (gameHarness._gameMode == "snake"){
            if (snake._snakeInfo[0][0][2]==0){
                snake.changeDirection(3);
            }
        }
        else if (gameHarness._gameMode == "breakout"){
            if (abs(breakoutBall._xVel)==2){
                breakoutPaddle.movePaddleRight(display, breakoutBall, 4);
            }
            else{
                breakoutPaddle.movePaddleRight(display, breakoutBall, 3);
            }
        }
        else if (gameHarness._gameMode == "menu"){
            menu.menuRight(display);
            delay(300);
        }
    }

    if (switchStatePower == 1){
        if (powerCounter == threshold){
            if (onFlag == 1){
            display.clearDisplay();
            display.display();
            onFlag = 0;
            gameHarness._gameMode = "menu";
            gameHarness._score = 0;
            gameHarness.resetGame(display, pongBall, homePaddle, awayPaddle);
            gameHarness.resetGame(display, breakoutBall, breakoutPaddle);
            gameHarness.resetGame(display, snake);
            delay(500);
            startGameFlag = 1;
            resumeGameFlag = 0;
            powerCounter = 0;
            }
            else{
                txtFuncs.drawCenteredText("Welcome to my gaming console.",display);
                delay(2000);
                display.clearDisplay();
                menu.displayMenu(display);
                onFlag = 1;
            }
        }
    }

    else{
        if (gameHarness._gameMode == "pong"){
            pongBall.moveBall(display, homePaddle, awayPaddle);
            awayPaddle.moveAwayPaddle(display, pongBall);
            gameHarness.updateScore(display, pongBall, homePaddle, awayPaddle, menu, startGameFlag, initials, highScores);
        }

        else if (gameHarness._gameMode == "snake"){
            snake.moveSnake(display);
            gameHarness.checkFood(display, snake);
            gameHarness.spawnFood(display, snake);
            if (snake._gameOver == 1){
                gameHarness._gameMode = "menu";
                startGameFlag = 1;
                gameHarness.updateScore(display, menu, initials, highScores);
                gameHarness.resetGame(display, snake);
            }
        }

        else if (gameHarness._gameMode == "breakout"){
            if (breakoutBall._launchBall == 1){
                breakoutBall.moveBall(display, breakoutPaddle, gameHarness);
                gameHarness.updateScore(display, breakoutBall, breakoutPaddle, menu, startGameFlag, initials, highScores);
            }
        }
    }

    prevSwitchStatePower = switchStatePower;
}