#ifndef PONG_H
#define PONG_H


#include <Arduino.h>

#include <Adafruit_BusIO_Register.h>
#include <Adafruit_GenericDevice.h>
#include <Adafruit_I2CDevice.h>
#include <Adafruit_I2CRegister.h>
#include <Adafruit_SPIDevice.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GrayOLED.h>
#include <Adafruit_SPITFT.h>
#include <Adafruit_SPITFT_Macros.h>
#include <gfxfont.h>
#include <Adafruit_SSD1306.h>
#include <splash.h>


#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for SSD1306 display connected using I2C
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const inline int P1 = 34;
const inline int P2 = 32;

const inline int startButton = 5;
bool inline isWin = false;
const inline int CLK = 25;
const inline int DT = 26;
const inline int SW = 27;
inline int  counters = 0;
inline int currentStateCLK;
inline int lastStateCLK;
inline String currentDir = "";
unsigned inline long lastButtonPress = 0;

struct Ball {
  int x;
  int y;
  int dx;
  int dy;
  int radius;
  int accx;
  int accy;
} ;

inline Ball ball;
struct PONG1 {
  int y;
  int height;
} ;

struct PONG2 {
  int y;
  int height;
} ;

inline PONG1 p1;
inline PONG2 p2;

inline enum STATES {BASE, GAME, RANDOM, GRAVITY, WIND, FOOTBALL, BOT, MIDPIECE, DOUBLE, RALLYP1, RALLYP2, WIN} state;

inline unsigned long another = millis();
inline int mode = 0;
inline int starterDX = 0;
inline int starterDY = 0;
inline int p1Score = 0;
inline int p2Score = 0;
inline int counter = 0;
inline int botValue = 32;
inline int botScore = 0;
inline bool isBot = false;
inline bool isRally = false;
inline bool isDouble = false;
inline int scoreCount = 5;

struct MIDDLE{
  int y = 16;
  int dy = 2;
  int length = 4;
  int height = 16;
} ;

inline MIDDLE m;

struct BALL2{
  int x = 64;
  int y = 48;
  int dx = 2;
  int dy = 2;
  int radius = 3;
} ;

inline BALL2 ball2;

void base();
void game();
void randomGame();
void gravity();
void wind();
void football();
void bot();
void midPiece();
void doubleBall();
void rallyP1();
void rallyP2();
void win();

#endif