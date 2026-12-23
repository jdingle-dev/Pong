#include "pong.h"



void setup() {

  pinMode(startButton, INPUT);
  pinMode(CLK, INPUT);
  pinMode(DT, INPUT);
  pinMode(SW, INPUT_PULLUP);


  
  Serial.begin(9600);

    // initialize the OLED object
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    while(1); // Don't proceed, loop forever
  }

    // Clear the buffer and screen
  display.clearDisplay();
  display.display();

  lastStateCLK = digitalRead(CLK);

  ball.x = 64;
  ball.y = 32;
  int balldxR = 2;
  int balldyR = 2;
  int radius = 3;
  ball.dx = balldxR;
  ball.dy = balldyR;
  ball.radius = radius;
  ball.accx = 0;
  ball.accy = 0;

  p1.y = 40;
  p2.y = 40;
  p1.height = 16;
  p2.height = 16;
  /* SNIP */
}


void loop() {
  switch(state){
    case BASE:
      base();
      break;
    case GAME:
      game();
      break;
    case RANDOM:
      randomGame();
      break;
    case GRAVITY:
      gravity();
      break;
    case WIND:
      wind();
      break;
    case FOOTBALL:
      football();
      break;
    case BOT:
      bot();
      break;
    case MIDPIECE:
      midPiece();
      break;
    case DOUBLE:
      doubleBall();
      break;
    case RALLYP1:
      rallyP1();
      break;
    case RALLYP2:
      rallyP2();
      break;
    case WIN:
      win();
      break;
  }
}


void base(){
  boolean buttonPress = false;
  // Read the current state of CLK
  currentStateCLK = digitalRead(CLK);

  // If last and current state of CLK are different, then pulse occurred
  // React to only 1 state change to avoid double count
  if (currentStateCLK != lastStateCLK && currentStateCLK == 1) {

    // If the DT state is different than the CLK state then
    // the encoder is rotating CCW so decrement
    if (digitalRead(DT) != currentStateCLK) {
      counters--;
      currentDir = "CCW";
    } else {
      // Encoder is rotating CW so increment
      counters++;
      currentDir = "CW";
    }
  }

  // Remember last CLK state
  lastStateCLK = currentStateCLK;

  // Read the button state
  int btnState = digitalRead(startButton);

  //If we detect LOW signal, button is pressed
  if (btnState == HIGH) {
    //if 50ms have passed since last LOW pulse, it means that the
    //button has been pressed, released and pressed again
    if (millis() - lastButtonPress > 0) {
      buttonPress = true;
    }

    // Remember last button press event
    lastButtonPress = millis();
  }

  // Put in a slight delay to help debounce the reading
  delay(1);

  if(buttonPress == true){
    ball.x = 64;
    ball.y = 32;
    if(mode == 1){
      ball.dx = random(1, 10);
      ball.dy = random(1, 10);
      ball.radius = random(1, 5);
      p1.height = random(10, 24);
      p2.height = random(10, 24);
      starterDX = abs(ball.dx);
      starterDY = abs(ball.dy);
    }
    int negPosx = random(0, 2);
    int negPosy = random(0, 2);
    if(negPosx == 0){
        ball.dx = -ball.dx;
    }
    if (negPosy == 0){
      ball.dy = -ball.dy;
    }

    if(mode == 0){
      state = GAME;
    }
    else if (mode == 1){
      another = millis();
      state = RANDOM;
    }
    else if (mode == 2){
      ball.accy = 1;
      state = GRAVITY;
    }
    else if(mode == 3){
      ball.accx = 1;
      another = millis();
      state = WIND;
    }
    else if(mode == 4){
      ball.radius = 2;
      state = FOOTBALL;
    }
    else if(mode == 5){
      isBot = true;
      state = BOT;
    }
    else if(mode == 6){
      if(ball.dx < 0){
        ball.x = 48;
      }
      else{
        ball.x = 80;
      }
      state = MIDPIECE;
    }
    else if(mode == 7){
      isDouble = true;
      state = DOUBLE;
    }
    else if(mode == 8){
      isRally = true;
      ball.dx = -1;
      p2.height = 48;
      state = RALLYP1;
    }
    else if(mode == 9){
      isRally = true;
      ball.dx = -1;
      p2.height = 48;
      state = RALLYP2;
    }
    buttonPress = false;
  }
  
  else{
    long start = millis();
    display.clearDisplay();
    
    if(counters % 10 == 0){
      mode = 0;
    }
    else if(counters % 10 == 1){
      mode = 1;
    }
    else if(counters % 10 == 2){
      mode = 2;
    }
    else if(counters % 10 == 3){
      mode = 3;
    }
    else if(counters % 10 == 4){
      mode = 4;
    }
    else if(counters % 10 == 5){
      mode = 5;
    }
    else if(counters % 10 == 6){
      mode = 6;
    }
    else if(counters % 10 == 7){
      mode = 7;
    }
    else if(counters % 10 == 8){
      mode = 8;
    }
    else if(counters % 10 == 9){
      mode = 9;
    }

    //Move the ball
    ball.x += ball.dx;
    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      ball.dx = -ball.dx;
    }
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63) {
      ball.dy = -ball.dy;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    if(mode == 0){
      display.print("Pong  ->");
    }
    else if(mode == 1){
      display.print("<- Randomized Pong ->");
    }
    else if(mode == 2){
      display.print("<- Gravity ->");
    }
    else if (mode == 3){
      display.print("<- Wind ->");
    }
    else if(mode == 4){
      
      display.print("<- Football ->");
    }
    else if(mode == 5){
      display.print("<- Bot(P2) ->");
    }
    else if(mode == 6){
      display.print("<- Middle Piece ->");
    }
    else if(mode == 7){
      display.print("<- Two Balls ->");
    }
    else if(mode == 8){
      display.print("<- Rally(P1) ->");
    }
    else if(mode == 9){
      display.print("<- Rally(P2)");
    }
    display.display();
    while(millis()-start < 33);
  }
}



void game(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      if(ball.dx <= 5 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0){
        ball.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      ball.dy = -ball.dy;
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p1Score >= 10 || p2Score >= 10){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(96,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}

void randomGame(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      if(ball.dx <= 10 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -10 && ball.dx < 0){
        ball.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -10){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 10){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y - ball.radius >= p1.y) &&  
    (ball.y + ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      ball.dy = -ball.dy;
      if(ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63){
        int randomChance = random(1, 2);
        if(ball.dy > ball.dx){
          if(randomChance == 1){
            if(ball.dy > 0){
              ball.dy -= 1;
            }
            else{
              ball.dy += 1;
            }
          }
          
        }
      }
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dy = random(3, 6);
      if(starterDX > 5){
        ball.dx = random(6, 7);
      }
      else{
        ball.dx = random(1, 5);
      }
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p1Score >= 10 || p2Score >= 10){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(96,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}

void gravity(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      if(ball.dx <= 5 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0){
        ball.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -10){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 10){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
    
    ball.y += ball.dy;
    ball.dy += ball.accy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      
      ball.dy = -ball.dy;
      if((ball.accy > 0 && ball.y - ball.radius <= 16) ||
        (ball.accy < 0 && ball.y + ball.radius >= 63)){
        ball.accy = -ball.accy;
      }
      
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p1Score >= 10 || p2Score >= 10){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(96,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}


void wind(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();

    //Move the ball
    counter++;
    if(counter >= 2){
      counter = 0;
      ball.dx += ball.accx;
    }
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      if(ball.dx <= 10 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -10 && ball.dx < 0){
        ball.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    display.setCursor(44, 0);
    if(ball.accx > 0){
      display.print("-->");
    }
    else{
      display.print("<--");
    }
  
    

    if(millis() - another >= 2000){
      another = millis();
      ball.accx = -ball.accx;
      
    }
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      ball.dy = -ball.dy;
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p1Score >= 10 || p2Score >= 10){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(96,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}

void football(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4)) || 
        ((ball.x - ball.radius <= 38) &&
        (ball.x + ball.radius >= 34))) &&
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124)) ||
        ((ball.x + ball.radius >= 90) &&
        (ball.x - ball.radius <= 94))) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
     /* if(ball.dx <= 10 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -10 && ball.dx < 0){
        ball.dx -= 1;
      }
      */
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    (((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) ||
    ((ball.x - ball.radius <= 38) &&
      (ball.x + ball.radius >= 34))) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    (((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) || 
    ((ball.x + ball.radius >= 90) &&
    (ball.x - ball.radius <= 94))) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      ball.dy = -ball.dy;
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p1Score >= 10 || p2Score >= 10){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(34, p1.y, 4, p1.height, WHITE);
    display.fillRect(90, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(96,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}

void bot(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P2), 0, 4095,  16, 48);
    if(ball.dx > 0 && ball.x >= 64){
      if(ball.y + ball.radius < botValue + 8 && botValue > 16){
        if(abs(ball.dy) >= 2 && botValue - (1 + (abs(ball.dy) - 2)) >= 16){
          botValue -= 1 + (abs(ball.dy) - 2);
        }
        else if(ball.dx > 2 && botValue > 15 || botValue - ball.y >= 15){
          botValue -= 2;
        }
        else{
          botValue -= 1;
        }
      }

      if(ball.y - ball.radius > botValue + 8 && botValue < 48){
        if(abs(ball.dy) >= 2 && botValue + (1 + (abs(ball.dy) - 2)) <= 48){
          botValue += 1 + (abs(ball.dy) - 2);
        }
        else if(ball.dx > 2 && botValue < 47 || ball.y - botValue >= 15){
          botValue += 2;
        }
        else{
          botValue += 1;
        }
      }
    }

    p1.y = p1Value;
    p2.y = botValue;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      int randomX = random(1, 3);
      if(ball.dx <= 5 && ball.dx > 0 && randomX == 1){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0 && randomX == 1){
        ball.dx -= 1;
      }
      
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height))) {
      ball.dy = -ball.dy;
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        botScore += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      botValue = 32;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p1Score >= 10 || botScore >= 10){
      isWin = true;
      botValue = 32;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(80,0);
    display.print("BOT: ");
    display.println(botScore);
    display.display();
    while(millis()-start < 33);

    
  }
}



void midPiece(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();


    m.y += m.dy;
    if(m.y + m.height >= 63 || m.y <= 16){
      m.dy = -m.dy;
    }


    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height)) ||
        ((ball.x + ball.radius >= 64 && ball.x - ball.radius <= 68) &&
        (ball.y + ball.radius >= m.y && ball.y - ball.radius <= m.y + m.height))) {
      if(ball.dx <= 5 && ball.dx > 0 && !(ball.x + ball.radius >= 64 && ball.x - ball.radius <= 68)){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0 && !(ball.x + ball.radius >= 64 && ball.x - ball.radius <= 68)){
        ball.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5 && !(ball.x + ball.radius >= 64 && ball.x - ball.radius <= 68)){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 5 && !(ball.x + ball.radius >= 64 && ball.x - ball.radius <= 68)){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height)) ||
    ((ball.x + ball.radius >= 64 && ball.x - ball.radius <= 68) &&
    (ball.y + ball.radius >= m.y && ball.y - ball.radius <= m.y + m.height))) {
      ball.dy = -ball.dy;
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      if(ball.dx < 0){
        ball.x = 48;
      }
      else{
        ball.x = 80;
      }
      
    }
    if(p1Score >= 10 || p2Score >= 10){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, m.y, m.length, m.height, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(96,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}



void doubleBall(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095, 16, 48);
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p1Value;
    p2.y = p2Value;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        ((ball.x + ball.radius >= 120) && 
        (ball.x - ball.radius <= 124) && 
        (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height)) ||
        (ball.x + ball.radius >= ball2.x - ball2.radius &&
        ball.x - ball.radius <= ball2.x + ball2.radius &&
        (ball.y + ball.radius >= ball2.y - ball2.radius && ball.y - ball.radius <= ball2.y + ball2.radius))) {
      if(ball.dx <= 5 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0){
        ball.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
      }
      
      ball.dx = -ball.dx;
    }
    
    
    //Ball 2 Movement
    ball2.x += ball2.dx;
    if (((ball2.x - ball2.radius <= 8) && 
        (ball2.x + ball2.radius >= 4) && 
        (ball2.y + ball2.radius >= p1.y) &&  
        (ball2.y - ball2.radius <= p1.y + p1.height)) || 
        ((ball2.x + ball2.radius >= 120) && 
        (ball2.x - ball2.radius <= 124) && 
        (ball2.y + ball2.radius >= p2.y && ball2.y - ball2.radius <= p2.y + p2.height)) ||
        (ball.x + ball.radius >= ball2.x - ball2.radius &&
        ball.x - ball.radius <= ball2.x + ball2.radius &&
        (ball.y + ball.radius >= ball2.y - ball2.radius && ball.y - ball.radius <= ball2.y + ball2.radius))) {
      if(ball2.dx <= 5 && ball2.dx > 0){
        ball2.dx += 1;
      }
      else if(ball2.dx >= -5 && ball2.dx < 0){
        ball2.dx -= 1;
      }
      int randomY = random(1, 3);
      if(randomY == 1 && ball2.dy > -10){
        ball2.dy -= 1;
      }
      else if(randomY == 2 && ball2.dy < 10){
        ball2.dy += 1;
      }
      
      ball2.dx = -ball2.dx;
    }
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    ((ball.x + ball.radius >= 120) && 
    (ball.x - ball.radius <= 124) && 
    (ball.y + ball.radius >= p2.y && ball.y - ball.radius <= p2.y + p2.height)) ||
    (ball.x + ball.radius >= ball2.x - ball2.radius &&
    ball.x - ball.radius <= ball2.x + ball2.radius &&
    (ball.y + ball.radius >= ball2.y - ball2.radius && ball.y - ball.radius <= ball2.y + ball2.radius))) {
      ball.dy = -ball.dy;
      
    }


    //Ball 2 Movement Y
    ball2.y += ball2.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball2.y - ball2.radius <= 16 || ball2.y + ball2.radius >= 63 ||
    ((ball2.x - ball2.radius <= 8 && ball2.x + ball2.radius >= 4) &&
    (ball2.y + ball2.radius >= p1.y) &&  
    (ball2.y - ball2.radius <= p1.y + p1.height)) ||
    ((ball2.x + ball2.radius >= 120) && 
    (ball2.x - ball2.radius <= 124) && 
    (ball2.y + ball2.radius >= p2.y && ball2.y - ball2.radius <= p2.y + p2.height)) ||
    (ball.x + ball.radius >= ball2.x - ball2.radius &&
    ball.x - ball.radius <= ball2.x + ball2.radius &&
    (ball.y + ball.radius >= ball2.y - ball2.radius && ball.y - ball.radius <= ball2.y + ball2.radius))) {
      ball2.dy = -ball2.dy;
      
    }



    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
      
    }

    //Ball 2 scoring
    if (ball2.x - ball2.radius <= 0 || ball2.x + ball2.radius >= 127) {
      if(ball2.x - ball2.radius <= 0){
        p2Score += 1;
      }
      else{
        p1Score += 1;
      }
      ball2.x = 64;
      ball2.y = 48;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball2.dx = 2;
      ball2.dy = 2;
      if(negPosx == 0){
        ball2.dx = -ball2.dx;
      }
      if (negPosy == 0){
        ball2.dy = -ball2.dy;
      }
      
    }


    if(p1Score >= 20 || p2Score >= 20){
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillCircle(ball2.x, ball2.y, ball2.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(120, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(85,0);
    display.print("P2: ");
    display.println(p2Score);
    display.display();
    while(millis()-start < 33);

    
  }
}


void rallyP1(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    p2.height = 16;
    state = WIN;
  }
  else{
    long start = millis();
    int p1Value = map(analogRead(P1), 0, 4095,  16, 48);
    p1.y = p1Value;
    p2.y = 16;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        (ball.x + ball.radius >= 116)) {
      /*if(ball.dx <= 5 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0){
        ball.dx -= 1;
      }
      */
      if(ball.x + ball.radius >= 116){
          p1Score += 1;
          if(p1Score == scoreCount){
            ball.dx += 1;
            scoreCount *= 2;
          }
        }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
        if(ball.dy == -4){
          ball.dy += 1;
        }
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
        if(ball.dy == 4){
          ball.dy -= 1;
        }
      }
      
      ball.dx = -ball.dx;
    }
    
    
    
  
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    (ball.x + ball.radius >= 116)) {
      ball.dy = -ball.dy;
      
    }

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p2Score >= 1){
      scoreCount = 5;
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(116, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.println(p1Score);
    display.setCursor(76,0);
    display.print("Speed: ");
    display.println(abs(ball.dx));
    display.display();
    while(millis()-start < 33);

    
  }
}

void rallyP2(){
  if(isWin){
    another = millis();
    display.clearDisplay();
    p2.height = 16;
    state = WIN;
  }
  else{
    long start = millis();
    int p2Value = map(analogRead(P2), 0, 4095, 16, 48);
    p1.y = p2Value;
    p2.y = 16;
    display.clearDisplay();
    //Move the ball
    ball.x += ball.dx;
    if (((ball.x - ball.radius <= 8) && 
        (ball.x + ball.radius >= 4) && 
        (ball.y + ball.radius >= p1.y) &&  
        (ball.y - ball.radius <= p1.y + p1.height)) || 
        (ball.x + ball.radius >= 116)) {
      /*if(ball.dx <= 5 && ball.dx > 0){
        ball.dx += 1;
      }
      else if(ball.dx >= -5 && ball.dx < 0){
        ball.dx -= 1;
      }
      */
      if(ball.x + ball.radius >= 116){
          p1Score += 1;
          if(p1Score >= scoreCount){
            ball.dx += 1;
            scoreCount *= 2;
          }
        }
      int randomY = random(1, 3);
      if(randomY == 1 && ball.dy > -5){
        ball.dy -= 1;
        if(ball.dy == -4){
          ball.dy += 1;
        }
      }
      else if(randomY == 2 && ball.dy < 5){
        ball.dy += 1;
        if(ball.dy == 4){
          ball.dy -= 1;
        }
      }
      
      ball.dx = -ball.dx;
    
    
    
  }
    ball.y += ball.dy;
    //Yellow portion is from 0-15, setting the ceiling at 16 will keep the ball from turning yellow
    if (ball.y - ball.radius <= 16 || ball.y + ball.radius >= 63 ||
    ((ball.x - ball.radius <= 8 && ball.x + ball.radius >= 4) &&
    (ball.y + ball.radius >= p1.y) &&  
    (ball.y - ball.radius <= p1.y + p1.height)) ||
    (ball.x + ball.radius >= 116)) {
      ball.dy = -ball.dy;
      
    }
      
    

    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= 127) {
      if(ball.x - ball.radius <= 0){
        p2Score += 1;
      }
      
      ball.x = 64;
      ball.y = 32;
      int negPosx = random(0, 2);
      int negPosy = random(0, 2);
      ball.dx = 2;
      ball.dy = 2;
      if(negPosx == 0){
        ball.dx = -ball.dx;
      }
      if (negPosy == 0){
        ball.dy = -ball.dy;
      }
      
    }
    if(p2Score >= 1){
      scoreCount = 5;
      isWin = true;
    }
  
    //draw the ball
    display.fillCircle(ball.x, ball.y, ball.radius, WHITE);
    display.fillRect(4, p1.y, 4, p1.height, WHITE);
    display.fillRect(116, p2.y, 4, p2.height, WHITE);
    display.fillRect(64, 16, 2, 5, WHITE);
    display.fillRect(64, 25, 2, 5, WHITE);
    display.fillRect(64, 34, 2, 5, WHITE);
    display.fillRect(64, 43, 2, 5, WHITE);
    display.fillRect(64, 52, 2, 5, WHITE);
    display.fillRect(64, 61, 2, 5, WHITE);
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print("P1: ");
    display.print(p1Score);
    display.setCursor(66,0);
    display.print("Speed: ");
    display.println(abs(ball.dx));
    display.display();
    while(millis()-start < 33);

    
  }
}

void win(){
  //Should make an animation for a certain amount of time
  
  if(millis() - another <= 200){
    display.drawRect(64, 32, 5, 2, WHITE);
  }
  if(millis() - another > 200 && millis() - another <= 400){
    display.drawRect(64-3.2, 32-3.2, 15, 12, WHITE);
  }
  if(millis() - another > 400 && millis() - another <= 600){
    display.drawRect(64-(2*3.2), 32-(2*3.2), 25, 22, WHITE);
  }
  if(millis() - another > 600 && millis() - another <= 800){
    display.drawRect(64-(3*3.2), 32-(3*3.2), 35, 32, WHITE);
  }
  if(millis() - another > 800 && millis() - another <= 1000){
    display.drawRect(64-(4*3.2), 32-(4*3.2), 45, 42, WHITE);
  }
  if(millis() - another > 1000){
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(32,32);
    if(p1Score >= 20 && isDouble){
      display.println("Player one Wins");
    }
    else if(p2Score >= 20 && isDouble){
      display.println("Player two Wins");
    }
    else if(p1Score >= 10 && !(isRally || isBot)){
      display.println("Player one Wins");
    }
    else if(p1Score >= 10 && isBot){
      display.println("You Win!");
    }
    else if(p2Score >= 10 && !isRally){
      display.println("Player two Wins");
    }
    else if(botScore >= 10 && isBot){
      display.println("YOU LOSE!");
    }
    else if(p2Score >= 1 && isRally){
      display.print("Your Score: ");
      display.println(p1Score);
      display.setCursor(0,0);
      if(p1Score >= 80){
        
        display.println("Amazing Job! You Did it!");
      }
      else if(p1Score >= 40){
        display.println("Excellent Job!");
      }
      else if(p1Score >= 20){
        display.println("Good Job!");
      }
      
      
    }
  }
  display.display();
  if(millis() - another >= 2000){
    p1Score = 0;
    p2Score = 0;
    botScore = 0;
    isWin = false;
    ball.x = 64;
    ball.y = 32;
    ball.dx = 2;
    ball.dy = 2;
    ball.radius = 3;
    p1.height = 16;
    p2.height = 16;
    isDouble = false;
    isBot = false;
    isRally = false;
    state = BASE;
  }
}


