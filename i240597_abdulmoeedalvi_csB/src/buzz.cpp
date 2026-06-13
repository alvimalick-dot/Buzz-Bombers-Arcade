#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <string>
using namespace std;
using namespace sf;

Texture fastBeeTexture;
const int maxFlowers = 50; 
const int MAX_LIVES = 3;
const int BULLETS_PER_LIFE = 56;
const int MAX_SCORES = 10; 
int lives = MAX_LIVES;
int bullets = BULLETS_PER_LIFE;
const int MAX_LEVEL = 4;
const int requiredBeesToKill[MAX_LEVEL + 1] = {0, 15, 12, 15,20};          
const int requiredFastBeesToKill[MAX_LEVEL + 1] = {0, 0, 3, 7,15};      
int killedBees = 0;
int killedFastBees = 0;
bool levelCompleted = false;
bool gameComplete = false;
int highScores[MAX_SCORES] = {0};
string highScoreNames[MAX_SCORES];
const int resolutionX = 960;
const int resolutionY = 640;
const int windowWidth = 800; // Example width
const int windowHeight = 600; 
const int boxPixelsX = 32;
const int boxPixelsY = 32;
const int beeWidth = 32;
const int beeHeight = 32;
bool gameOver = false;  // Game over state
const int Row = resolutionX / boxPixelsX;
const int Column = resolutionY / boxPixelsY;
int grid[Row][Column] = {}; 
const int maxBees = 20;
const int MAX_HONEYCOMBS = 100; 
Sprite honeycombs[MAX_HONEYCOMBS];
int currentLevel = 1; // Default Level
Texture honeycombTexture1;
int honeycombHits[MAX_HONEYCOMBS] = {0};
int honeycombHitCount[MAX_HONEYCOMBS] = {0};// Keep track of hits for each honeycomb
// Maximum number of bees
// Global variables for flower management
int passedBees = 0;  // Global variable to track passed bees
Sprite sprays[3];  
bool active= false;
float playerSpeed = 0.3f;
float bulletHeight = 4.5f;
const int maxFastBees = 25;  
          
 bool ok = false;
// Fast Bees
Sprite fastBees[maxFastBees];
int fastBeeDirections[maxFastBees];
int fastBeeVerticalDirections[maxFastBees];

// Flower properties
void checkForBonus(int& score);

void drawHUD(RenderWindow& window, int score, Font& font, int currentLevel, int lives, int bullets);

void killBee(int index, Sprite bees[], int directions[], int beeCount) ;
void drawPauseMenu(RenderWindow& window, Font& font);
void drawPlayer(RenderWindow& window, Sprite& playerSprite);
void movePlayer(Sprite& playerSprite, float playerSpeed, int windowWidth, int grid[Row][Column]) ;
void drawObstacles(RenderWindow& window, Texture& obstacleTexture, int grid[Row][Column]);
void drawBullet(RenderWindow& window, Sprite& bulletSprite, bool bullet_exists);
void moveBullet(Sprite& bulletSprite, bool& bullet_exists);
void drawBees(RenderWindow& window, Sprite bees[], int beeCount);
void moveBees(Sprite bees[], int directions[], int verticalDirections[], int beeCount, bool& flowerTriggered, int grid[Row][Column], bool& firstBeeTouchedGround);

bool checkCollision(Sprite& sprite1, Sprite& sprite2);
void drawHoneycombs(RenderWindow& window, Sprite honeycombs[], int honeycombCount);
void handleBeeDestruction(Sprite bees[], int& beeCount, int directions[], int verticalDirections[], Texture& beeTexture);
void checkBulletCollision(Sprite& bulletSprite, bool& bullet_exists, Sprite bees[], int& beeCount, 
                         int directions[], int verticalDirections[], Texture& beeTexture, 
                         Sprite honeycombs[], int& honeycombCount, int& score, 
                         Texture& honeycombTexture, bool honeycombHit[], bool gameRunning) ;
void drawScore(RenderWindow& window, int score, Font& font);
void drawMenu(RenderWindow& window, Font& font, int& selectedOption, string names[MAX_SCORES], int highScores[MAX_SCORES]);
void handleMenuInput(RenderWindow& window, int& selectedOption, bool& gameRunning, bool& gamePaused, int& selectedLevel) ;
void moveHummingbird(Sprite& hummingbirdSprite, bool& hummingbirdSick, float hummingbirdSpeed) ;
void handleHummingbirdSpray(Sprite& hummingbirdSprite, bool& hummingbirdSick) ;
void handleHoneycombCollection(Sprite& hummingbirdSprite, Sprite honeycombs[], int& honeycombCount, int& score, Texture* redHoneycombTexture, Texture* yellowHoneycombTexture, int screenTire, bool active) ;
void handleBeeHoneycombCollision(Sprite bees[], int beeCount, int directions[], int verticalDirections[], 
                                 Sprite honeycombs[], int honeycombCount, bool honeycombHit[], 
                                 Texture& honeycombChangedTexture, float beeHeight, int resolutionX, float resolutionY , int score);
void handleGameOver(RenderWindow& window, Font& font, bool& gameRunning) ;
void handleGameOver(sf::RenderWindow& window, sf::Font& font, bool& gameRunning, int& score, int& beeCount, int& honeycombCount, bool& bullet_exists, sf::Sprite& bulletSprite, sf::Sprite& playerSprite) ;
void checkBeeCollisionWithHoneycombs(Sprite bees[], int& beeCount, Sprite honeycombs[], int& honeycombCount, Texture& honeycombTexture, Texture& honeycombChangedTexture) ;
void resetGame(Sprite honeycombs[], int honeycombHits[], int& honeycombCount, Texture& honeycombTexture);
void initializeGame(int currentLevel, Sprite bees[], int& beeCount, int directions[], int verticalDirections[], 
                   Sprite honeycombs[], int& honeycombCount, Sprite& playerSprite, Sprite& bulletSprite, 
                   int& score, bool& bullet_exists, Texture& beeTexture, Texture& honeycombTexture,
                   Sprite fastBees[], int& fastBeeCount, int fastBeeDirections[], int fastBeeVerticalDirections[],
                   Texture& fastBeeTexture) ;
                  void moveFastBees(Sprite fastBees[], int fastBeeCount, int directions[], int verticalDirections[], float speed, bool& flowerTriggered, int grid[Row][Column], bool& firstFastBeeTouchedGround);
void coll(Sprite& playerSprite, float& playerSpeed, float& bulletHeight, Sprite& powersprite, int selectedLevel, bool& moe);
                void drawFastBees(RenderWindow& window, Sprite fastBees[], int fastBeeCount);
    void checkFastBeeCollision(
    Sprite& bulletSprite, bool& bullet_exists,
    Sprite fastBees[], int& fastBeeCount, int fastBeeDirections[], int fastBeeVerticalDirections[],
    Texture& fastBeeTexture, Sprite honeycombs[], int& honeycombCount, int& score,
    Texture& honeybeeRedTexture, bool honeycombHit[]
, bool gameRunning, bool active) ;
void checkBulletHummingbirdCollision(Sprite& bulletSprite, bool& bullet_exists, Sprite& hummingbirdSprite, bool& hummingbirdSick, int& score) ;

void saveHighScores() {
    ofstream file("highscores.txt");
    if (file.is_open()) {
        for (int i = 0; i < MAX_SCORES; i++) {
            file << highScoreNames[i] << " " << highScores[i] << endl;
        }
        file.close();
    }
}
void getHighScores() {
    ifstream file("highscores.txt");
    if (file.is_open()) {
        for (int i = 0; i < MAX_SCORES; i++) {
            file >> highScoreNames[i] >> highScores[i];
        }
        file.close();
    }
}
void checkAndUpdateHighScore(int score) {
    // Check if the score qualifies for the high scores list
    for (int i = 0; i < MAX_SCORES; i++) {
        if (score > highScores[i]) {
            // Shift lower scores down
            for (int j = MAX_SCORES - 1; j > i; j--) {
                highScores[j] = highScores[j - 1];
                highScoreNames[j] = highScoreNames[j - 1];
            }

            // Prompt for player name
            string playerName;
            cout << "Congratulations! You've made the high scores list!" << endl;
            cout << "Enter your name: ";
            cin >> playerName;

            // Update the high score
            highScores[i] = score;
            highScoreNames[i] = playerName;

            // Save the updated high scores
            saveHighScores();
            break; // Exit after updating
        }
    }
}





void displayHighScores(RenderWindow& window, Font& font) {
    Text titleText;
    titleText.setFont(font);
    titleText.setString("Top 10 High Scores");
    titleText.setCharacterSize(30);
    titleText.setFillColor(Color::Yellow);
    titleText.setPosition(resolutionX / 2 - titleText.getGlobalBounds().width / 2, 50);
    window.draw(titleText);

    for (int i = 0; i < MAX_SCORES; i++) {
        Text scoreText;
        scoreText.setFont(font);
        scoreText.setString(to_string(i + 1) + ". " + highScoreNames[i] + " - " + to_string(highScores[i]));
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(Color::White);
        scoreText.setPosition(resolutionX / 2 - scoreText.getGlobalBounds().width / 2, 100 + i * 30);
        window.draw(scoreText);
    }
}




         
int main() {

  bool moe=false;   

























sf::Clock moveclock;  
 getHighScores();
int screenTiers = windowHeight / boxPixelsY; 
// Load Fast Bee Texture
if (!fastBeeTexture.loadFromFile("Textures/Fast_bee.png")) {
    cout << "Error: Could not load fast bee texture!" << endl;
    return -1;
}

// Flower Initialization
Sprite flowersArray[maxFlowers];
int flowerCount = 0;

// Flower Growth Timer
sf::Clock flowerGrowthClock;

// Texture for Flowers
Texture flowerTexture;
if (!flowerTexture.loadFromFile("obstacles.png")) { // Ensure correct path
    cout << "Error: Could not load flower texture!" << endl;
    return -1;
}

// Initialize Flowers Off-Screen
for (int i = 0; i < maxFlowers; i++) {
    flowersArray[i].setTexture(flowerTexture);
    flowersArray[i].setPosition(-100, -100); // Off-screen initially
    flowersArray[i].setScale(1.0f, 1.0f); // Adjust scale as needed
}

bool honeycombHit[MAX_HONEYCOMBS] = {false}; // Correct size
 // Assuming maxBees is the maximum honeycomb count
  // Array to track the number of hits per honeycomb

srand(static_cast<unsigned>(time(0)));
    // Initialize RenderWindow
    RenderWindow window(VideoMode(resolutionX, resolutionY), "Buzz Bombers", Style::Close | Style::Titlebar);
    window.setPosition(Vector2i(500, 200));

    // Load font for score and menu display
    Font font;
    if (!font.loadFromFile("Roboto-LightItalic.ttf")) {
        cout << "Error: Could not load font!" << endl;
        return -1;
    }
      Clock gameClock; 
    Texture  honeycombChangedTexture;

honeycombChangedTexture.loadFromFile("player.png");
  string names[MAX_SCORES];  // Array to store player names
     // Array to store high scores
    int hiveCount=0;
   // Number of fast bees in Level 2
              // Counter for the number of flowers created
 
// Fast Bees
Sprite hives[4];


// Ground Initialization
RectangleShape ground(Vector2f(resolutionX, 64)); // Width equals screen width, height is 64
ground.setFillColor(Color(139, 69, 19)); // Brown color for the ground
ground.setPosition(0, resolutionY - 64); // Place at the bottom of the window


    // Background Music
    Music bgMusic;
    if (!bgMusic.openFromFile("Music/Music3.ogg")) {
        cout << "Error: Could not load music file!" << endl;
    }
    bgMusic.setVolume(50);
    bgMusic.setLoop(true);
    bgMusic.play();
// Array to store spray textures
bool sprayVisible[3] = {true, true, true};  // Visibility of sprays
Texture sprayTexture;  // Texture for the spray

    // Player Initialization
    Texture playerTexture;
    if (!playerTexture.loadFromFile("Textures/spray.png")) {
        cout << "Error: Could not load player texture!" << endl;
        return -1;
    }
     Texture obstacleTexture;
    if (!obstacleTexture.loadFromFile("obstacles.png")) {
        cout << "Error: Could not load player texture!" << endl;
        return -1;
    }
    if (!sprayTexture.loadFromFile("Textures/spray.png")) {
    cout << "Error: Could not load spray texture!" << endl;
    return -1;
}
  // Position the sprays at the bottom-left corner of the ground
for (int i = 0; i < 3; i++) {
    sprays[i].setTexture(sprayTexture);
    sprays[i].setPosition(32 * i, resolutionY - 64);  // Adjust the X position to space the sprays
    sprays[i].setScale(0.7f, 0.7f);  // Optional: Scale the spray texture if needed
}
    Sprite playerSprite(playerTexture);
   playerSprite.setPosition(resolutionX / 2 - boxPixelsX / 2, resolutionY - 64 - 2 * boxPixelsY);

Texture powerTexture;
 if (!powerTexture.loadFromFile("bullet.png")) {
    cout << "Error: Could not load spray texture!" << endl;
    return -1;
}
Sprite powersprite;
    powersprite.setTexture(powerTexture);
    powersprite.setPosition(550, 540);  // Adjust the X position to space the sprays
    powersprite.setScale(3.5f, 3.5f);  // Optional: Scale the spray texture if needed

    // Bullet Initialization
    Texture bulletTexture;
    if (!bulletTexture.loadFromFile("Textures/bullet.png")) {
        cout << "Error: Could not load bullet texture!" << endl;
        return -1;
    }
    Sprite bulletSprite(bulletTexture);
    bulletSprite.setPosition(-100, -100);  // Initially off-screen
    bulletSprite.setScale(4.5f, 4.5f);    // Optional: Adjust bullet size
    bool bullet_exists = false;

// Arrays to store the properties of flowers
        // Array to track whether a flower is active

    // Bee Initialization
    Texture beeTexture;
    if (!beeTexture.loadFromFile("Textures/Regular_bee.png")) {
        cout << "Error: Could not load bee texture!" << endl;
        return -1;
    }
    Sprite bSprite(beeTexture);
     // Initially off-screen
    bSprite.setScale(0.5f, 0.5f);   

    Sprite bees[maxBees];  // Array for bees
    int directions[maxBees];  // Array for horizontal movement directions
    int verticalDirections[maxBees];  // Array for vertical movement directions
    int beeCount = 0;  // Start with 3 bees

    // Pre-generate 3 bees
    
bool flowerTriggered = false;
    // Honeycomb Initialization
  sf::Texture honeycombTexture;
    if (!honeycombTexture.loadFromFile("Textures/honeycomb.png")) {
        cout << "Error: Could not load honeycomb texture!" << endl;
        return -1;
    }
     Sprite cSprite(honeycombTexture);
     // Initially off-screen
    cSprite.setScale(1.5f, 1.5f);   
int screenTire= 640/32;

   
    Sprite honeycombs[maxBees];  // Array for honeycombs
 // Start with no honeycombs
 int honeycombCount = 3; // Set honeycomb count to 3
    
    Texture honeybeeRedTexture;

    
// Load the red honeybee texture
if (!honeybeeRedTexture.loadFromFile("Textures/honeycomb_red.png")) {
    cout << "Error: Could not load red honeybee texture!" << endl;
    return -1;
}

Texture hummingbirdTexture;
if (!hummingbirdTexture.loadFromFile("bird.png")) {
    cout << "Error: Could not load hummingbird texture!" << endl;
    return -1;
}
Sprite hummingbirdSprite(hummingbirdTexture);
hummingbirdSprite.setPosition(rand() % resolutionX, rand() % resolutionY / 2);

// Movement logic (Random or specific pattern)
float hummingbirdSpeed = -0.6f;
bool hummingbirdSick = false;
    // Score Initialization
    int score = 0;
// Fast Bee Variables
int fastBeeCount = 0;
bool firstBeeTouchedGround = false;
    // Menu State
    int selectedOption = 0;  // 0 - Start, 1 - Pause, 2 - Restart, 3 - Exit
    bool gameRunning = false;
    bool gamePaused = false;
  int selectedLevel = 1; 
    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) { 
             checkForBonus(score);
 checkAndUpdateHighScore(score);
                window.close();
            }

            // Menu and Game control
            // Handle menu and game controls
            if (!gameRunning) {
            
                if (levelCompleted) {

                  checkForBonus(score);
                if(selectedLevel==4){cout<<"level";
                checkAndUpdateHighScore(score);
    handleGameOver(window, font, gameRunning, score, beeCount, honeycombCount, bullet_exists, bulletSprite, playerSprite);

    // Save updated high scores to file
   }
                
                
                    // Display Level Completion Prompt
                    Text levelCompleteText;
                    levelCompleteText.setFont(font);
                    levelCompleteText.setString("Level " + to_string(currentLevel) + " Completed!\nPress N for Next Level\nPress E to Exit");
                    levelCompleteText.setCharacterSize(30);
                    levelCompleteText.setFillColor(Color::Yellow);
                    levelCompleteText.setPosition(resolutionX / 2 - 200, resolutionY / 2 - 50);
                    
                    // Render the level completion text
                    window.draw(levelCompleteText);
                    
                    // Handle Input for Level Completion
                    if (Keyboard::isKeyPressed(Keyboard::N) && currentLevel < MAX_LEVEL) {
                        currentLevel++;
                        initializeGame(currentLevel, bees, beeCount, directions, verticalDirections, honeycombs, honeycombCount, 
                                       playerSprite, bulletSprite, score, bullet_exists, beeTexture, honeycombTexture,
                                       fastBees, fastBeeCount, fastBeeDirections, fastBeeVerticalDirections, fastBeeTexture);
                        levelCompleted = false;
                        gameRunning = true;
                    }
                    else if (Keyboard::isKeyPressed(Keyboard::E)) { checkForBonus(score);checkAndUpdateHighScore(score);
                        window.close();
                    }
                }
                else {checkAndUpdateHighScore(score);
                cout<<endl;
                    // Handle Main Menu Input
                   handleMenuInput(window, selectedOption, gameRunning, gamePaused, selectedLevel);
                    if (gameRunning) {
                        currentLevel = selectedLevel;
                        // Initialize game variables for the selected level
                        initializeGame(currentLevel, bees, beeCount, directions, verticalDirections, honeycombs, honeycombCount, 
                                       playerSprite, bulletSprite, score, bullet_exists, beeTexture, honeycombTexture,
                                       fastBees, fastBeeCount, fastBeeDirections, fastBeeVerticalDirections, fastBeeTexture);
                    }
                }
            }      else {
                // Handle In-Game Controls
                if (e.type == Event::KeyPressed) {
                    // Handle Shooting, Pausing, Restarting, and Exiting
                    if (e.key.code == Keyboard::Space && !bullet_exists && bullets > 0) {
                        bullet_exists = true;
                        bulletSprite.setPosition(
                            playerSprite.getPosition().x + boxPixelsX / 2 - bulletSprite.getGlobalBounds().width / 2,
                            playerSprite.getPosition().y
                        );
                        bullets--; // Decrement bullet count

                        // Update spray color based on bullets
                        int currentLifeIndex = lives - 1;
                        if (currentLifeIndex >= 0 && currentLifeIndex < 3) { // Ensure index is valid
                            float percentageRemaining = static_cast<float>(bullets) / BULLETS_PER_LIFE;
                            sf::Uint8 newColorValue = static_cast<sf::Uint8>(255 * percentageRemaining);
                            sprays[currentLifeIndex].setColor(sf::Color(newColorValue, newColorValue, newColorValue));
                        }

                        // Check if bullets have reached zero
                        if (bullets <= 0) {
                            if (currentLifeIndex >= 0 && currentLifeIndex < 3) {
                                sprays[currentLifeIndex].setColor(Color::Black);
                            }

                            lives--; // Decrement life
                            bullets = BULLETS_PER_LIFE; // Reset bullets for the new life
                            cout << "Life lost! Remaining lives: " << lives << endl;

                            // Check for game over
                            if (lives <= 0) {
                                gameOver = true;
                                gameRunning = false;
                            }
                        }
                    }

                    // Handle Pause (P)
                    if (e.key.code == Keyboard::P) {
                        gamePaused = !gamePaused; // Toggle pause state
                    }

                    // Handle Restart (A)
                    if (e.key.code == Keyboard::A) {
                        // Reset the game variables
                        score = 0;
                        beeCount = 0;  // Reset bee count to initial value
                        honeycombCount = 0;
                        bullet_exists = false;
                        bulletSprite.setPosition(-100, -100);  // Reset bullet position
                        playerSprite.setPosition(resolutionX / 2 - boxPixelsX / 2, resolutionY - 4 * boxPixelsY); // Reset player position

                        // Reset lives and bullets
                        lives = MAX_LIVES;
                        bullets = BULLETS_PER_LIFE;

                        // Reset all sprays to white to indicate full lives
                        for (int i = 0; i < 3; i++) {
                            sprays[i].setColor(Color::White);
                        }

                        // Reset kill counters
                        killedBees = 0;
                        killedFastBees = 0;
                        levelCompleted = false;

                        // Re-initialize the current level
                        initializeGame(currentLevel, bees, beeCount, directions, verticalDirections, honeycombs, honeycombCount, 
                                       playerSprite, bulletSprite, score, bullet_exists, beeTexture, honeycombTexture,
                                       fastBees, fastBeeCount, fastBeeDirections, fastBeeVerticalDirections, fastBeeTexture);
                    }

                    // Handle Exit (E)
                    if (e.key.code == Keyboard::E) {  checkForBonus(score); checkAndUpdateHighScore(score); cout<<"End"; 
                  
                        window.close();
                    }
                }
            }
        }

        if (gameRunning && !gamePaused) {
                 // Game logic when playing
            movePlayer(playerSprite, playerSpeed, resolutionX, grid);
            if (bullet_exists) {
                moveBullet(bulletSprite, bullet_exists);
            }


 

            // Check bullet collision with bees
         checkBulletCollision(bulletSprite, bullet_exists, bees, beeCount, directions, verticalDirections, beeTexture, honeycombs, honeycombCount, score, honeycombTexture, honeycombHit, gameRunning);
          // Inside the main game loop, after moving bees
coll(playerSprite, playerSpeed, bulletHeight, powersprite, selectedLevel,moe);
moveBees(bees, directions, verticalDirections, beeCount, flowerTriggered, grid, firstBeeTouchedGround);



              if ((currentLevel != 1)&& fastBeeCount > 0) {
        float fastBeeSpeed = 0.2f;  // Increased speed for fast bees
        moveFastBees(fastBees, fastBeeCount, fastBeeDirections, fastBeeVerticalDirections, fastBeeSpeed, flowerTriggered, grid, firstBeeTouchedGround);

    }
            moveHummingbird(hummingbirdSprite, hummingbirdSick, hummingbirdSpeed);
        handleHummingbirdSpray(hummingbirdSprite, hummingbirdSick);
     checkBulletHummingbirdCollision(bulletSprite, bullet_exists, hummingbirdSprite, hummingbirdSick, score);
   handleBeeHoneycombCollision(bees, beeCount, directions, verticalDirections, 
                            honeycombs, honeycombCount, honeycombHit, 
                            honeycombChangedTexture, beeHeight, resolutionX, beeWidth, score);

    handleGameOver(window, font, gameRunning, score, beeCount, honeycombCount, bullet_exists, bulletSprite, playerSprite);
// Handle collision with fast bees
 checkFastBeeCollision(bulletSprite, bullet_exists, fastBees, fastBeeCount, fastBeeDirections, fastBeeVerticalDirections, fastBeeTexture, honeycombs, honeycombCount, score, honeybeeRedTexture, honeycombHit,  gameRunning, active);
handleHoneycombCollection(hummingbirdSprite, honeycombs, honeycombCount, score, &honeybeeRedTexture, &honeycombTexture, screenTire,  active );

 
       
        if (killedBees >= requiredBeesToKill[currentLevel] && 
               (currentLevel == 1 || killedFastBees >= requiredFastBeesToKill[currentLevel])) 
            {
                // Level completed
                levelCompleted = true;
                gameRunning = false; // Pause the game to show the level completion prompt
                cout << "Level " << currentLevel << " Completed!" << endl;
            }

            // Handle Game Over
            if (gameOver) {  cout<<"end";
checkAndUpdateHighScore(score); 
    handleGameOver(window, font, gameRunning, score, beeCount, honeycombCount, bullet_exists, bulletSprite, playerSprite);

    // Save updated high scores to file
   

   
                handleGameOver(window, font, gameRunning, score, beeCount, honeycombCount, bullet_exists, bulletSprite, playerSprite);
          

  }
       if (selectedOption == 4) { // Assuming 4 is the high scores option

            displayHighScores(window, font);

        }
       
       }

        // Drawing
        window.clear();

       if (!gameRunning) {
            if (levelCompleted) {
             checkForBonus(score);
                // Display Level Completion Prompt
                Text levelCompleteText;
                levelCompleteText.setFont(font);
                levelCompleteText.setString("Level " + to_string(currentLevel) + " Completed!\nPress N for Next Level\nPress E to Exit");
                levelCompleteText.setCharacterSize(30);
                levelCompleteText.setFillColor(Color::Yellow);
                levelCompleteText.setPosition(resolutionX / 2 - 200, resolutionY / 2 - 50);
                window.draw(levelCompleteText);
            }
            else {
               drawMenu(window, font, selectedOption, names, highScores); // Draw main menu

            }
        } else {
        if (gamePaused) {
    drawPauseMenu(window, font);
}
else if(gameOver){   


    handleGameOver(window, font, gameRunning, score, beeCount, honeycombCount, bullet_exists, bulletSprite, playerSprite);

    // Save updated high scores to file

handleGameOver(window, font, gameRunning, score, beeCount, honeycombCount, bullet_exists, bulletSprite, playerSprite);}

  else {
        window.draw(ground);
        // Draw the sprays at the bottom-left corner of the ground
        for (int i = 0; i < 3; i++) {
            window.draw(sprays[i]);
        }
        drawHUD(window, score, font, currentLevel, lives, bullets); // Updated HUD call
        if ((currentLevel !=1 ) && fastBeeCount > 0) {
            drawFastBees(window, fastBees, fastBeeCount); // Draw fast bees in Level 2
        }

        // Draw flowers
        for (int i = 0; i < flowerCount; i++) {
            if( flowerTriggered ){
                window.draw(flowersArray[i]);
            } 
            flowerTriggered=false;
        }
        int x;        int ne=333;
if(!moe){
         ne=rand()%8;
        }
     
        if(ne==0)  x=50;
        else if(ne==1)  x=150;
 else if(ne==2)  x=200;
else if(ne==3)  x=300;
else if(ne==4)  x=450;
 else if(ne==5)  x=500;
else  if(ne==6)  x=550;
 else if(ne==7)  x=600;
if(selectedLevel==4){
        if(ok){
        
      powersprite.setPosition(x,550);
      
        window.draw(powersprite);
        moe=true;
}}
        
        
        drawObstacles(window, obstacleTexture, grid);
        drawPlayer(window, playerSprite);
        drawBullet(window, bulletSprite, bullet_exists);
        drawBees(window, bees, beeCount);
        drawHoneycombs(window, honeycombs, honeycombCount);
        window.draw(hummingbirdSprite); 
        drawScore(window, score, font); 
    }
        }

        window.display();
    }


    return 0;
}

// Function to move the bullet
void moveBullet(Sprite& bulletSprite, bool& bullet_exists) {
    bulletSprite.move(0, -0.5f); // Move bullet upwards
    if (bulletSprite.getPosition().y < -boxPixelsY) {
        bullet_exists = false;
        bulletSprite.setPosition(-100, -100); // Reset bullet off-screen
    }
}

// Function to draw the bees
void drawBees(RenderWindow& window, Sprite bees[], int beeCount) {
    for (int i = 0; i < beeCount; i++) {
        window.draw(bees[i]);
    }
}
void drawFastBees(RenderWindow& window, Sprite fastBees[], int fastBeeCount) {
    for (int i = 0; i < fastBeeCount; i++) {
        window.draw(fastBees[i]);
    }
}
 // Variable to track how many bees have passed the tire

// In your moveBees function
void moveBees(Sprite bees[], int directions[], int verticalDirections[], int beeCount, bool& flowerTriggered, int grid[Row][Column], bool& firstBeeTouchedGround) {
    float horizontalSpeed = 0.08f;

    for (int i = 0; i < beeCount; i++) {
        // Move horizontally
        bees[i].move(horizontalSpeed * directions[i], 0);

        // Flip the bee's head direction based on movement
        if (directions[i] == 1) {
            bees[i].setScale(-0.7f, 0.7f);  // Normal scale (right direction)
        } else {
            bees[i].setScale(0.7f, 0.7f); // Flip the sprite horizontally (left direction)
        }

        float beeX = bees[i].getPosition().x;
        float beeY = bees[i].getPosition().y;

        if (beeY >= 550) {  // Adjust this condition to match your ground level
            int gridX = static_cast<int>(beeX / 32);  // Calculate grid position based on bee's X position
            int gridY = static_cast<int>(beeY / 32);  // Calculate grid position based on bee's Y position

            // Make sure the position is within the grid bounds and the cell is empty
            if (gridX >= 0 && gridX < Row && gridY >= 0 && gridY < Column && grid[gridX][gridY] == 0) {
                // Check if this is the first bee to touch the ground
                if (!firstBeeTouchedGround) {
                    // Place two flowers for the first bee: one to the left and one to the right
                    grid[gridX][gridY] = 3;  // Place the first flower at the bee's position
                    flowerTriggered = true;   // Trigger flower drawing flag

                    // Randomly place the second flower to the left or right
                    bool placeLeft = rand() % 2 == 0;  // Randomly choose left or right

                    if (placeLeft) {
                        // Place flower on the left if there's space
                        if (gridX - 1 >= 0 && grid[gridX - 1][gridY] == 0) {
                            grid[gridX - 1][gridY] = 3;  // Place a flower on the left
                        }
                    } else {
                        // Place flower on the right if there's space
                        if (gridX + 1 < Row && grid[gridX + 1][gridY] == 0) {
                            grid[gridX + 1][gridY] = 3;  // Place a flower on the right
                        }
                    }

                    firstBeeTouchedGround = true;  // Set flag to true after the first bee triggers two flowers
                } else {
                    // For all subsequent bees, place one flower at their position
                    grid[gridX][gridY] = 3;  // Place a flower (one for the subsequent bees)
                    flowerTriggered = true;   // Trigger flower drawing flag
                }

                // Remove or hide the bee by moving it off-screen
                bees[i].setPosition(-100, -100);  // Move the bee off the screen to make it disappear
            }
        }

        // Reverse direction if the bee hits the screen edges
        if (bees[i].getPosition().x <= 0 || bees[i].getPosition().x + beeWidth >= resolutionX) {
            directions[i] = -directions[i];  // Reverse direction
            bees[i].move(0, 13);  // Drop to the next tier
        }
    }
}

// Function to draw the player
void drawPlayer(RenderWindow& window, Sprite& playerSprite) {
  
  window.draw(playerSprite);
}







void movePlayer(Sprite& playerSprite, float playerSpeed, int windowWidth, int grid[Row][Column]) {
    // Get the player's position in terms of grid coordinates
    
    int playerX =  static_cast<int>(playerSprite.getPosition().x / boxPixelsX);  // Convert X position to grid X
    int playerY = static_cast<int>(playerSprite.getPosition().y / boxPixelsY);  // Convert Y position to grid Y

    // Check left movement
    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        if (playerX > 0 && grid[playerY][playerX - 1] != 3) { // Ensure not moving into a flower
            playerSprite.move(-playerSpeed, 0);  // Move left
        }
    }

    // Check right movement
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        if (playerX < Column +7  && grid[playerY][playerX + 1] != 3) { // Ensure not moving into a flower
            playerSprite.move(playerSpeed, 0);  // Move right
        }
    }
}


// Function to draw the bullet
void drawBullet(RenderWindow& window, Sprite& bulletSprite, bool bullet_exists) {
    if (bullet_exists) {
        window.draw(bulletSprite);
    }
}

// Function to check collision between two sprites
bool checkCollision(Sprite& sprite1, Sprite& sprite2) {
    return sprite1.getGlobalBounds().intersects(sprite2.getGlobalBounds());
}

// Function to draw honeycombs
void drawHoneycombs(RenderWindow& window, Sprite honeycombs[], int honeycombCount) {
    for (int i = 0; i < honeycombCount; i++) {
     honeycombs[i].setScale(0.7f, 0.7f);
        window.draw(honeycombs[i]);
    }
}

void handleBeeDestruction(Sprite bees[], int& beeCount, int directions[], int verticalDirections[], Texture& beeTexture, int hitIndex) {
    if (hitIndex >= 0 && hitIndex < beeCount) {
        // Overwrite the hit bee with the last bee in the array
        bees[hitIndex] = bees[beeCount - 1];
        directions[hitIndex] = directions[beeCount - 1];
        verticalDirections[hitIndex] = verticalDirections[beeCount - 1];
        
        // Decrement the bee count to remove the last bee
        beeCount--;
        
        // Optionally, reset the position of the removed bee
        bees[beeCount].setPosition(-100, -100); // Move it off-screen

        // Debugging Statement
        cout << "Bee destroyed. Remaining bees: " << beeCount << endl;
    }
}

void handleGameOver(sf::RenderWindow& window, sf::Font& font, bool& gameRunning, int& score, int& beeCount, int& honeycombCount, bool& bullet_exists, sf::Sprite& bulletSprite, sf::Sprite& playerSprite) {
    // Game Over logic
    Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setString("Game Over!\nPress 1 to Restart\nPress 2 to Exit");
    gameOverText.setCharacterSize(30);
    gameOverText.setFillColor(Color::White);
    gameOverText.setPosition(resolutionX / 2 - 100, resolutionY / 2 - 50);

    // Draw the Game Over screen
    window.draw(gameOverText);

    // Handle user input for options
    if (Keyboard::isKeyPressed(Keyboard::P)) {
        // Restart the game
        gameRunning = true;
        gameOver = false;
      
        score = 0;
        beeCount = 0;  // Reset bee count
        honeycombCount = 0;
        bullet_exists = false;
        bulletSprite.setPosition(-100, -100); // Reset bullet position
     
        playerSprite.setPosition(resolutionX / 2 - boxPixelsX / 2, resolutionY - 4 * boxPixelsY); // Reset player position
    }

    if (Keyboard::isKeyPressed(Keyboard::E)) {
        // Exit the game
        checkAndUpdateHighScore(score);
        window.close();
    }
}
void checkBulletCollision(Sprite& bulletSprite, bool& bullet_exists, Sprite bees[], int& beeCount, 
                         int directions[], int verticalDirections[], Texture& beeTexture, 
                         Sprite honeycombs[], int& honeycombCount, int& score, 
                         Texture& honeycombTexture, bool honeycombHit[], bool gameRunning) 
{
    // Iterate through all bees
    for (int i = 0; i < beeCount; i++) {
        if (checkCollision(bulletSprite, bees[i]) && bullet_exists) {
            // Create a honeycomb at the bee's position
            if (honeycombCount < MAX_HONEYCOMBS) { // Prevent exceeding array bounds
                honeycombs[honeycombCount].setTexture(honeycombTexture); 
                honeycombs[honeycombCount].setPosition(bees[i].getPosition());
                honeycombHit[honeycombCount] = false; // Initially not a hive
                honeycombCount++;
            }

            // Handle bee destruction
            handleBeeDestruction(bees, beeCount, directions, verticalDirections, beeTexture, i);

            // Increment kill counters
            killedBees++;
            score += 100; // Increase the score by 10 points for each bee destroyed

            // Reset the bullet
            bullet_exists = false;
            bulletSprite.setPosition(-100, -100);

            // Check if level requirements are met
            if (currentLevel <= MAX_LEVEL) { // Ensure currentLevel is within bounds
                if (killedBees >= requiredBeesToKill[currentLevel] && 
                   (currentLevel == 1 || killedFastBees >= requiredFastBeesToKill[currentLevel])) 
                {
                    // Level completed
                    levelCompleted = true;
                    gameRunning = false; // Pause the game
                    cout << "Level " << currentLevel << " Completed!" << endl;
                }
            }

            return; // Exit after handling one collision
        }
    }

    // Check collision with honeycombs
    for (int i = 0; i < honeycombCount; i++) {
        if (checkCollision(bulletSprite, honeycombs[i]) && bullet_exists) {
            if (!honeycombHit[i]) { // Only destroy if it's a regular honeycomb
                // Remove the honeycomb (move off-screen or reset position)
                honeycombs[i].setPosition(-100, -100); // Move honeycomb off-screen
                honeycombHit[i] = false; // Reset hit state

                // Reset the bullet
                bullet_exists = false;
                bulletSprite.setPosition(-100, -100);

                // Increase the score by 5 points for each honeycomb destroyed
               
            } else {
                // It's a hive; do not destroy it
                // Optionally, provide feedback to the player
                // e.g., play a sound or display a message
            }
            return;
        }
    }
}

// Function to draw the score
void drawScore(RenderWindow& window, int score, Font& font) {
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("Score: " + to_string(score));
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(10, 10);
    window.draw(scoreText);
}


// Function to draw the menu
// Function to draw the menu
void drawMenu(RenderWindow& window, Font& font, int& selectedOption, string names[MAX_SCORES], int highScores[MAX_SCORES]) {

 Text titleText;
    titleText.setFont(font);
    titleText.setString("Buzz Bombers");
    titleText.setCharacterSize(50);
    titleText.setFillColor(Color::Yellow);
    titleText.setPosition(resolutionX / 2 - titleText.getLocalBounds().width / 2, 50);
    window.draw(titleText);
    const int menuItemCount = 6; // 5 options (levels + exit)
    Text menu[menuItemCount];
    string options[menuItemCount] = {"Start Level 1", "Start Level 2", "Start Level 3","Boss level", "High Scores", "Exit Game"};

    // Draw the main menu items
    for (int i = 0; i < menuItemCount; i++) {
        menu[i].setFont(font);
        menu[i].setString(options[i]);
        menu[i].setCharacterSize(30);
        menu[i].setFillColor(selectedOption == i ? Color::Yellow : Color::White);
        menu[i].setPosition(
            resolutionX / 2 - menu[i].getGlobalBounds().width / 2,
            resolutionY / 2 - (menuItemCount * 20) + i * 40
        );
        window.draw(menu[i]);
    }

    // If "High Scores" is selected, display the top 10 scores with names
    if (selectedOption == 4) {  // High Scores option is selected
        // Draw high scores title
        Text highScoreTitle;
        highScoreTitle.setFont(font);
        highScoreTitle.setString("Top 10 High Scores");
        highScoreTitle.setCharacterSize(30);
        highScoreTitle.setFillColor(Color::Yellow);
        highScoreTitle.setPosition(resolutionX / 2 - highScoreTitle.getGlobalBounds().width / 2, resolutionY / 2 - 150); // Adjusted position
        window.draw(highScoreTitle);

        // Draw the top 10 high scores with player names
        for (int i = 0; i < MAX_SCORES; i++) {
            Text scoreText;
            scoreText.setFont(font);
            scoreText.setString(to_string(i + 1) + ". " + names[i] + " - " + to_string(highScores[i]));
            scoreText.setCharacterSize(25);
            scoreText.setFillColor(Color::White);
            scoreText.setPosition(resolutionX / 6 - scoreText.getGlobalBounds().width / 2, resolutionY / 2 - 100 + i * 30); // Adjusted position
            window.draw(scoreText);
        }
    }
}

void handleMenuInput(RenderWindow& window, int& selectedOption, bool& gameRunning, bool& gamePaused, int& selectedLevel) {
    // Navigation Input
    if (Keyboard::isKeyPressed(Keyboard::Up)) {
        selectedOption--;
        if (selectedOption < 0) selectedOption = 5;  // Adjusted to 4 for new menu (levels + high scores)
        sf::sleep(sf::milliseconds(150));
    }

    if (Keyboard::isKeyPressed(Keyboard::Down)) {
        selectedOption++;
        if (selectedOption > 5) selectedOption = 0;  // Adjusted to 4 for new menu
        sf::sleep(sf::milliseconds(150));
    }

    // Selection Input
    if (Keyboard::isKeyPressed(Keyboard::Enter)) {
        switch (selectedOption) {
            case 0: // Start Level 1
                selectedLevel = 1;
                gameRunning = true;
                break;
            case 1: // Start Level 2
                selectedLevel = 2;
                gameRunning = true;
                break;
            case 2: // Start Level 3
                selectedLevel = 3;
                gameRunning = true;
                break;
            case 3: // High Scores
 selectedLevel = 4;
                gameRunning = true;               
 // High Scores will be shown in the menu, no action needed here
                break;
             case 4: // Exit Game
                
                
                case 5: // Exit Game
                window.close();
                break;
        }
        sf::sleep(sf::milliseconds(150));
    }
}

 // Declare this outside the function to maintain the clock state
sf::Clock moveClock;  // Declare this outside the function to maintain the clock state
void moveHummingbird(sf::Sprite& hummingbirdSprite, bool& hummingbirdSick, float hummingbirdSpeed) {
    const float groundY = 500.0f; // Y-coordinate of the brown dash ground

    if (!hummingbirdSick) {
        static bool isMoving = true;  // Flag to check if the bird is ready to move
        static float timeToWait = 2.0f;  // Time to wait at a spot (in seconds)

        // If enough time has passed, start moving to a new random position
        if (moveClock.getElapsedTime().asSeconds() >= timeToWait && isMoving) {
            int moveDirection = rand() % 8;  // Now we have 8 possible directions

            // Check proximity to the right or left wall
            float birdPosX = hummingbirdSprite.getPosition().x;

            if (birdPosX < 100) {
                // Close to left wall, move to the right
                hummingbirdSprite.move(hummingbirdSpeed + 150, 0);
            } else if (birdPosX > resolutionX - 100 - hummingbirdSprite.getGlobalBounds().width) {
                // Close to right wall, move to the left
                hummingbirdSprite.move(-hummingbirdSpeed - 100, 0);
            } else {
                // Move in one of the 8 directions
                switch (moveDirection) {
                    case 0: // Move up
                        hummingbirdSprite.move(0, -hummingbirdSpeed - 100);
                        break;
                    case 1: // Move down
                        // Ensure the hummingbird doesn't go below the ground level
                        if (hummingbirdSprite.getPosition().y + hummingbirdSprite.getGlobalBounds().height < groundY) {
                            hummingbirdSprite.move(0, hummingbirdSpeed + 100);
                        }
                        break;
                    case 2: // Move left
                        hummingbirdSprite.move(-150 - hummingbirdSpeed, 0);
                        break;
                    case 3: // Move right
                        hummingbirdSprite.move(hummingbirdSpeed + 180, 0);
                        break;
                    case 4: // Move up-left (diagonal)
                        hummingbirdSprite.move(-hummingbirdSpeed - 100, -hummingbirdSpeed - 100);
                        break;
                    case 5: // Move up-right (diagonal)
                        hummingbirdSprite.move(hummingbirdSpeed + 100, -hummingbirdSpeed - 100);
                        break;
                    case 6: // Move down-left (diagonal)
                        // Ensure the hummingbird doesn't go below the ground level
                        if (hummingbirdSprite.getPosition().y + hummingbirdSprite.getGlobalBounds().height < groundY) {
                            hummingbirdSprite.move(-hummingbirdSpeed - 100, hummingbirdSpeed + 100);
                        }
                        break;
                    case 7: // Move down-right (diagonal)
                        // Ensure the hummingbird doesn't go below the ground level
                        if (hummingbirdSprite.getPosition().y + hummingbirdSprite.getGlobalBounds().height < groundY) {
                            hummingbirdSprite.move(hummingbirdSpeed + 150, hummingbirdSpeed + 100);
                        }
                        break;
                }
            }

            // After moving, reset the clock and disable further movement for a short period
            moveClock.restart();
            isMoving = false;
        }

        // Check if the waiting time has passed, and allow the bird to start moving again
        if (moveClock.getElapsedTime().asSeconds() >= timeToWait && !isMoving) {
            isMoving = true;
        }

        // Keep the hummingbird within screen bounds
        if (hummingbirdSprite.getPosition().x < 0)
            hummingbirdSprite.setPosition(0, hummingbirdSprite.getPosition().y);
        if (hummingbirdSprite.getPosition().x > resolutionX - hummingbirdSprite.getGlobalBounds().width)
            hummingbirdSprite.setPosition(resolutionX - hummingbirdSprite.getGlobalBounds().width, hummingbirdSprite.getPosition().y);
        if (hummingbirdSprite.getPosition().y < 0)
            hummingbirdSprite.setPosition(hummingbirdSprite.getPosition().x, 0);
        if (hummingbirdSprite.getPosition().y > resolutionY - hummingbirdSprite.getGlobalBounds().height)
            hummingbirdSprite.setPosition(hummingbirdSprite.getPosition().x, resolutionY - hummingbirdSprite.getGlobalBounds().height);
    }
}

// Function to handle hummingbird spray (when it gets sick)
void handleHummingbirdSpray(Sprite& hummingbirdSprite, bool& hummingbirdSick) {
    // If the hummingbird gets sprayed, it becomes sick
    if (hummingbirdSick) {
        // Change color to green if it's sick
        hummingbirdSprite.setColor(Color::Green);
        // Simulate recovery after a brief pause (you can adjust the duration)
        static int recoveryTime = 0;
        if (recoveryTime > 20000) {  // For example, 200 frames of recovery
            hummingbirdSick = false;  // Hummingbird recovers
            hummingbirdSprite.setColor(Color::White);  // Reset color
            recoveryTime = 0;  // Reset recovery time
        } else {
            recoveryTime++;  // Increase recovery time
        }
    }
}
int calculateHiveScore(int tireLevel) {
    if (tireLevel == 1) {
        return 2000;  // Hive on top 2 tires
    } else if (tireLevel >= 3 && tireLevel <= 5) {
        return 1600;  // Hive on 3, 4, 5 tires
    } else if (tireLevel == 2) {
        return 1000;  // Hive on top tire 2
    }
    return 0;
}

// Function to determine the tire level of a bee based on its Y position
int determineTireLevel(Sprite& bee) {
    float beeY = bee.getPosition().y;

    if (beeY <= 100) { return 1; }  // On top tire
    else if (beeY <= 200) { return 2; }  // On second tire
    else if (beeY <= 300) { return 3; }  // On third tire
    else if (beeY <= 400) { return 4; }  // On fourth tire
    else { return 5; }  // On fifth tire
}

// Function to handle honeycomb collection and score increment
void handleBeeHoneycombCollision(Sprite bees[], int beeCount, int directions[], int verticalDirections[], 
                                 Sprite honeycombs[], int honeycombCount, bool honeycombHit[], 
                                 Texture& honeycombChangedTexture, float beeHeight, int resolutionX, float beeWidth , int score) {
    for (int i = 0; i < beeCount; i++) { // Iterate through all bees
        for (int j = 0; j < honeycombCount; j++) { // Iterate through all honeycombs
            if (checkCollision(bees[i], honeycombs[j])) {
                // Handle honeycomb texture change
                 honeycombHitCount[i]++;  // Increment hit counter for the honeycomb
            
            // If the honeycomb is hit twice, change its texture to the hive texture
         if (honeycombHitCount[i] == 2 && 
    (bees[i].getPosition().x > 0 && bees[i].getPosition().y > 0)  
    ) {
    // Additional logic here

 
                honeycombs[i].setTexture(honeycombChangedTexture);  // Change the texture to hive
                 // Increase the score for changing the texture
                 
                  int tireLevel = determineTireLevel(bees[i]); // Determine the tire level of the bee
                    score += calculateHiveScore(tireLevel);
            }

                // Move the bee down to the next tire
                bees[i].move(0, beeHeight);

                // Reverse the bee's horizontal direction
                directions[i] = -directions[i];

                // Ensure the bee stays within horizontal bounds
                if (bees[i].getPosition().x <= 0) {
                    directions[i] = 1; // Move right
                } else if (bees[i].getPosition().x >= resolutionX - beeWidth) {
                    directions[i] = -1; // Move left
                }

                // Exit the inner loop after handling collision with this honeycomb
                break;
            }
        }
    }
}
void initializeGame(int currentLevel, Sprite bees[], int& beeCount, int directions[], int verticalDirections[], 
                   Sprite honeycombs[], int& honeycombCount, Sprite& playerSprite, Sprite& bulletSprite, 
                   int& score, bool& bullet_exists, Texture& beeTexture, Texture& honeycombTexture,
                   Sprite fastBees[], int& fastBeeCount, int fastBeeDirections[], int fastBeeVerticalDirections[],
                   Texture& fastBeeTexture) 
{
    // Reset Score
    

    // Reset Bee Counts and Honeycombs based on the current level
    switch(currentLevel) {
        case 1:
            beeCount = 20; // Regular Bees for Level 1
            fastBeeCount = 0; // No Fast Bees in Level 1
            honeycombCount = 3; // Starting Honeycombs
            break;
        case 2:
            beeCount = 15; // Regular Bees for Level 2
            fastBeeCount = 5; // Fast Bees for Level 2
            honeycombCount = 9; // Starting Honeycombs
            break;
        case 3:
            beeCount = 20; // Regular Bees for Level 3
            fastBeeCount = 10; // Fast Bees for Level 3
            honeycombCount = 15; // Starting Honeycombs
            break;
            case 4:
             beeCount = 20; // Regular Bees for Level 3
            fastBeeCount = 15; // Fast Bees for Level 3
            honeycombCount=15;
            break;
        default:
            beeCount = 20; // Default to 3 if undefined
            fastBeeCount = 15;
            honeycombCount = 15;
            break;
    }

    // Reset Kill Counters
    killedBees = 0;
    killedFastBees = 0;
    levelCompleted = false; // Reset level completion flag

    // Initialize Regular Bees
    for (int i = 0; i < beeCount; i++) {
        bees[i].setTexture(beeTexture);
        bees[i].setPosition(rand() % resolutionX, rand() % (resolutionY / 3));  // Position above middle of the screen
        directions[i] = rand() % 2 == 0 ? 1 : -1;  // Random horizontal direction
        verticalDirections[i] = rand() % 2 == 0 ? 1 : -1;  // Random vertical direction
    }

    // Initialize Honeycombs
    for (int i = 0; i < honeycombCount; i++) {
        honeycombs[i].setTexture(honeycombTexture);
        honeycombs[i].setPosition(rand() % (windowWidth - 50), rand() % (windowHeight / 2));  // Position above the middle
    }

    // Initialize Fast Bees
    for (int i = 0; i < fastBeeCount; i++) {
        fastBees[i].setTexture(fastBeeTexture);
        fastBees[i].setPosition(rand() % resolutionX, rand() % (resolutionY / 4));  // Position above the middle of the screen
        fastBeeDirections[i] = rand() % 2 == 0 ? 1 : -1;  // Random horizontal direction for fast bees
        fastBeeVerticalDirections[i] = rand() % 2 == 0 ? 1 : -1;  // Random vertical direction for fast bees
    }

    // Reset Bullet
    bullet_exists = false;
    bulletSprite.setPosition(-100, -100);  // Initially off-screen

    // Reset Player Position
    playerSprite.setPosition(resolutionX / 2 - boxPixelsX / 2, resolutionY - 64 - 2 * boxPixelsY);  // Place player at the bottom of the screen
}

// Function to draw the score and current level
void drawHUD(RenderWindow& window, int score, Font& font, int currentLevel, int lives, int bullets) {
    // Draw Score
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("Score: " + to_string(score));
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(10, 10);
    window.draw(scoreText);

    // Draw Current Level
    Text levelText;
    levelText.setFont(font);
    levelText.setString("Level: " + to_string(currentLevel));
    levelText.setCharacterSize(24);
    levelText.setFillColor(Color::White);
    levelText.setPosition(10, 40);
    window.draw(levelText);

    // Draw Lives
    Text livesText;
    livesText.setFont(font);
    livesText.setString("Lives: " + to_string(lives));
    livesText.setCharacterSize(24);
    livesText.setFillColor(Color::Red);
    livesText.setPosition(10, 70);
    window.draw(livesText);

    // Draw Bullets
    Text bulletsText;
    bulletsText.setFont(font);
    bulletsText.setString("Bullets: " + to_string(bullets));
    bulletsText.setCharacterSize(24);
    bulletsText.setFillColor(Color::Yellow);
    bulletsText.setPosition(10, 100);
    window.draw(bulletsText);
}
void moveFastBees(Sprite fastBees[], int fastBeeCount, int directions[], int verticalDirections[], float speed, bool& flowerTriggered, int grid[Row][Column], bool& firstFastBeeTouchedGround) {
    for (int i = 0; i < fastBeeCount; i++) {
        // Move horizontally with increased speed
        fastBees[i].move(speed * directions[i], 0);

        // Flip the bee's direction based on movement
        if (directions[i] == 1) {
            fastBees[i].setScale(-0.9f, 0.9f);  // Facing right
        } else {
            fastBees[i].setScale(0.9f, 0.9f);   // Facing left
        }

        float beeX = fastBees[i].getPosition().x;
        float beeY = fastBees[i].getPosition().y;

        if (beeY >= 550) {  // Adjust this condition to match your ground level
            int gridX = static_cast<int>(beeX / 32);  // Calculate grid position based on bee's X position
            int gridY = static_cast<int>(beeY / 32);  // Calculate grid position based on bee's Y position

            // Make sure the position is within the grid bounds and the cell is empty
            if (gridX >= 0 && gridX < Row && gridY >= 0 && gridY < Column && grid[gridX][gridY] == 0) {
                // Check if this is the first fast bee to touch the ground
                if (!firstFastBeeTouchedGround) {
                    // Place two flowers for the first fast bee: one to the left and one to the right
                    grid[gridX][gridY] = 3;  // Place the first flower at the fast bee's position
                    flowerTriggered = true;   // Trigger flower drawing flag

                    // Randomly place the second flower to the left or right
                    bool placeLeft = rand() % 2 == 0;  // Randomly choose left or right

                    if (placeLeft) {
                        // Place flower on the left if there's space
                        if (gridX - 1 >= 0 && grid[gridX - 1][gridY] == 0) {
                            grid[gridX - 1][gridY] = 3;  // Place a flower on the left
                        }
                    } else {
                        // Place flower on the right if there's space
                        if (gridX + 1 < Row && grid[gridX + 1][gridY] == 0) {
                            grid[gridX + 1][gridY] = 3;  // Place a flower on the right
                        }
                    }

                    firstFastBeeTouchedGround = true;  // Set flag to true after the first fast bee triggers two flowers
                } else {
                    // For all subsequent fast bees, place one flower at their position
                    grid[gridX][gridY] = 3;  // Place a flower (one for the subsequent fast bees)
                    flowerTriggered = true;   // Trigger flower drawing flag
                }

                // Remove or hide the fast bee by moving it off-screen
                fastBees[i].setPosition(-100, -100);  // Move the fast bee off the screen to make it disappear
            }
        }

        // Reverse direction if the bee hits the screen edges
        if (fastBees[i].getPosition().x <= 0 || fastBees[i].getPosition().x + beeWidth >= resolutionX) {
            directions[i] = -directions[i];  // Reverse direction
            fastBees[i].move(0, 20);  // Drop to the next tier
        }
    }
}


void checkFastBeeCollision(
    Sprite& bulletSprite, bool& bullet_exists,
    Sprite fastBees[], int& fastBeeCount, int fastBeeDirections[], int fastBeeVerticalDirections[],
    Texture& fastBeeTexture, Sprite honeycombs[], int& honeycombCount, int& score,
    Texture& honeybeeRedTexture, bool honeycombHit[]
, bool gameRunning, bool active) 
{ 
    for (int i = 0; i < fastBeeCount; i++) {
        if (checkCollision(bulletSprite, fastBees[i]) && bullet_exists) {         ok= true;
      
            // Create a honeycomb at the fast bee's position
            if (honeycombCount < MAX_HONEYCOMBS) {
                honeycombs[honeycombCount].setTexture(honeybeeRedTexture);
                honeycombs[honeycombCount].setPosition(fastBees[i].getPosition());
                honeycombs[honeycombCount].setScale(0.5f, 0.5f);
                honeycombHit[honeycombCount] = false;
                honeycombCount++;
            }

            // Destroy the fast bee by shifting the array
            for (int j = i; j < fastBeeCount - 1; j++) {
                fastBees[j] = fastBees[j + 1];
                fastBeeDirections[j] = fastBeeDirections[j + 1];
                fastBeeVerticalDirections[j] = fastBeeVerticalDirections[j + 1];
            }
            fastBeeCount--;

            // Increment kill counters
            killedFastBees++;
            score += 1000; // Fast bees give more points

            // Reset the bullet
            bullet_exists = false;
            bulletSprite.setPosition(-100, -100);

            // Check if level requirements are met
            if (currentLevel <= MAX_LEVEL) { // Ensure currentLevel is within bounds
                if (killedBees >= requiredBeesToKill[currentLevel] && 
                   (currentLevel == 1 || killedFastBees >= requiredFastBeesToKill[currentLevel])) 
                {
                    // Level completed
                    levelCompleted = true;
                    gameRunning = false; // Pause the game
                    cout << "Level " << currentLevel << " Completed!" << endl;
                }
            }

            return; // Exit after handling one collision
        }
    }
}


void handleHoneycombCollection(Sprite& hummingbirdSprite, Sprite honeycombs[], int& honeycombCount, int& score,sf:: Texture* redHoneycombTexture,sf:: Texture* yellowHoneycombTexture, int screenTire,bool active) {
    for (int i = 0; i < honeycombCount; i++) {
        // Check if the hummingbird collides with the honeycomb
        if (checkCollision(hummingbirdSprite, honeycombs[i])) {  
            // Get the texture of the current honeycomb
            ok = true;
        const    Texture* currentTexture = honeycombs[i].getTexture();
               
            // Handle red honeycomb (compare texture pointers)
            if (currentTexture == redHoneycombTexture) {
                if (screenTire <= 2) {
                    score += 2000; // Top 2 screen tires
                } else if (screenTire <= 5) {
                    score += 1800; // 3-5 screen tires
                } else {
                    score += 2000; // Remaining tires
                }
            }
            // Handle yellow honeycomb (compare texture pointers)
            else if (currentTexture == yellowHoneycombTexture) {
                if (screenTire <= 2) {
                    score += 1000; // Top 2 screen tires
                } else if (screenTire <= 5) {
                    score += 800; // 3-5 screen tires
                } else {
                    score += 500; // Remaining tires
                }
            }

            // Remove the collected honeycomb by shifting the remaining ones
            for (int j = i; j < honeycombCount - 1; j++) {
                honeycombs[j] = honeycombs[j + 1];
            }
            honeycombCount--;  // Decrease honeycomb count

            break;  // Exit loop after collecting one honeycomb
        }
    }
}


// Function to check collision between the bullet and the hummingbird
void checkBulletHummingbirdCollision(Sprite& bulletSprite, bool& bullet_exists, Sprite& hummingbirdSprite, bool& hummingbirdSick, int& score) {
    if (checkCollision(bulletSprite, hummingbirdSprite) && bullet_exists) {
        // Handle the collision
        hummingbirdSick = true;  // Set hummingbird as sick (you can handle any behavior you want here)

        // Reset the bullet
        bullet_exists = false;
        bulletSprite.setPosition(-100, -100); // Move the bullet off-screen

        // Increase the score by a certain amount when a bullet hits a hummingbird
       
    }
}

// Function to determine flower growth pattern and add a flower

void checkForBonus(int& score) {
    if (score >= 80000) {
        score += 8000;  // Bonus after 80,000
    } else if (score >= 40000) {
        score += 4000;  // Bonus after 40,000
    } else if (score >= 20000) {
        score += 2000;  // Bonus after 20,000
    }
}
void drawObstacles(RenderWindow& window, Texture& obstacleTexture, int grid[Row][Column]) {
    Sprite obstacleSprite(obstacleTexture);
    for (int i = 0; i < Row; ++i) {
        for (int j = 0; j < Column - 2; ++j) {  // Avoid rows corresponding to the ground
            if (grid[i][j] == 3) {  // Obstacle present
                // Set the position of the obstacle based on the grid position.
                obstacleSprite.setPosition(i * boxPixelsX, j * boxPixelsY);
                window.draw(obstacleSprite);
            }
        }
    }
}
void drawPauseMenu(RenderWindow& window, Font& font) {
    Text pauseText;
    pauseText.setFont(font);
    pauseText.setString("Game Paused\nPress P to Resume\nPress E to Exit");
    pauseText.setCharacterSize(30);
    pauseText.setFillColor(Color::Yellow);
    pauseText.setPosition(resolutionX / 2 - pauseText.getGlobalBounds().width / 2, resolutionY / 2 - 40);
    window.draw(pauseText);
}

void coll(Sprite& playerSprite, float& playerSpeed, float& bulletHeight, Sprite& powersprite, int selectedLevel, bool& moe) {
    static sf::Clock powerUpClock; // Declare the clock as static to maintain its state
    static bool powerUpActive = false; // Track if a power-up is active
    static int currentPowerUpType = -1; // Track the type of the currently active power-up

    if (selectedLevel == 4) {
        if (checkCollision(playerSprite, powersprite)) {
            moe = false;
ok = false;
            powersprite.setPosition(-100, -100); // Hide the power-up sprite

            // Randomly select a power-up type
            int newPowerUpType = rand() % 4; // 0: Speed Increase, 1: Speed Decrease, 2: Height Increase, 3: Height Decrease

            // Check for opposite power-up
            if (powerUpActive && ((newPowerUpType == 0 && currentPowerUpType == 1) || // Speed Increase cancels Speed Decrease
                                  (newPowerUpType == 1 && currentPowerUpType == 0) || // Speed Decrease cancels Speed Increase
                                  (newPowerUpType == 2 && currentPowerUpType == 3) || // Height Increase cancels Height Decrease
                                  (newPowerUpType == 3 && currentPowerUpType == 2))) { // Height Decrease cancels Height Increase
                // Cancel the current power-up effect
                if (currentPowerUpType == 0) {
                    playerSpeed -= 7.0f; // Reset speed increase
                } else if (currentPowerUpType == 1) {
                    playerSpeed += 7.0f; // Reset speed decrease
                } else if (currentPowerUpType == 2) {
                    bulletHeight -= 7.0f; // Reset height increase
                } else if (currentPowerUpType == 3) {
                    bulletHeight += 6.0f; // Reset height decrease
                }
                powerUpActive = false; // Deactivate the current power-up
                cout << "Power-up effect canceled!" << endl; // Optional feedback
            } else {
                // Apply new power-up effects
                if (newPowerUpType == 0) {
                    playerSpeed += 7.0f; // Speed increase
                    cout << "Power-up: Speed increased!" << endl;
                } else if (newPowerUpType == 1) {
                    playerSpeed -= 7.0f; // Speed decrease
                    cout << "Power-up: Speed decreased!" << endl;
                } else if (newPowerUpType == 2) {
                    bulletHeight += 7.0f; // Height increase
                    cout << "Power-up: Bullet height increased!" << endl;
                } else if (newPowerUpType == 3) {
                    bulletHeight -= 6.0f; // Height decrease
                    cout << "Power-up: Bullet height decreased!" << endl;
                }
                currentPowerUpType = newPowerUpType; // Update the current power-up type
                powerUpActive = true; // Set power-up as active
                powerUpClock.restart(); // Start the timer
            }
        }

        // Reset effects after duration in the main loop
        if (powerUpActive && powerUpClock.getElapsedTime().asSeconds() >= 6.0f) {
            // Reset effects
            if (currentPowerUpType == 0) {
                playerSpeed -= 7.0f; // Reset speed increase
                cout << "Power-up expired: Speed reset!" << endl;
            } else if (currentPowerUpType == 1) {
                playerSpeed += 7.0f; // Reset speed decrease
                cout << "Power-up expired: Speed reset!" << endl;
            } else if (currentPowerUpType == 2) {
                bulletHeight -= 7.0f; // Reset height increase
                cout << "Power-up expired: Bullet height reset!" << endl;
            } else if (currentPowerUpType == 3) {
                bulletHeight += 6.0f; // Reset height decrease
                cout << "Power-up expired: Bullet height reset!" << endl;
            }
            powerUpActive = false; // Deactivate the power-up
            currentPowerUpType = -1; // Reset current power-up type
        }
    }
}
