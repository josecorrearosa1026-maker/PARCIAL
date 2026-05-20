#ifndef GAME_H
#define GAME_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include "boss_system.h"
#include "dynamic_maze.h"
#include "enemy.h"
#include "guardian_system.h"
#include "item.h"
#include "light_system.h"
#include "player.h"
#include "portal_system.h"
#include "projectile_system.h"
#include "room.h"

const int ROOM_COUNT = 6;
const int ENEMY_COUNT = 4;
const int ITEM_COUNT = 4;
const int TILE_SIZE = 40;
const int WINDOW_WIDTH = ROOM_COLS * TILE_SIZE;
const int WINDOW_HEIGHT = ROOM_ROWS * TILE_SIZE;

class Game
{
private:
    sf::RenderWindow window;
    Room rooms[ROOM_COUNT];
    Enemy enemies[ENEMY_COUNT];
    Item items[ITEM_COUNT];
    Player player;
    Room* currentRoom;
    bool running;
    bool victory;
    bool defeat;
    bool finalMessagePrinted;
    int lives;
    float lifeFlashTimer;
    float restartTimer;
    DynamicMaze dynamicMaze;
    ProjectileSystem patrolProjectiles;
    LightSystem lightSystem;
    PortalSystem portalSystem;
    GuardianSystem guardianSystem;
    BossSystem bossSystem;
    sf::Texture redEnemyTexture;
    sf::Texture purpleEnemyTexture;
    sf::Texture portalTexture;
    sf::Texture keyTexture;
    sf::Texture heartTexture;
    sf::Music victoryMusic;
    bool redEnemyTextureLoaded;
    bool purpleEnemyTextureLoaded;
    bool portalTextureLoaded;
    bool keyTextureLoaded;
    bool heartTextureLoaded;
    bool victoryMusicLoaded;
    bool victoryMusicStarted;
    float patrolShootTimer;
    float patrolMoveTimer;
    int patrolRow;
    int patrolDirection;
    bool firstRoomUnlocked;
    bool finalDoorUnlocked;

    void buildRooms();
    void buildEntities();
    void loadAssets();
    void loadAudio();
    void resetWorldAfterLifeLost();
    void processEvents();
    void processKey(sf::Keyboard::Key key);
    void tryMovePlayer(int rowChange, int colChange);
    void tryChangeRoom(int direction);
    void pickUpItem();
    void dropItem();
    void update(float deltaTime);
    void updateEnemies(float deltaTime);
    void updateRoomMechanics(float deltaTime);
    void checkFinalState();
    void render();
    void drawRoom();
    void drawItems();
    void drawEnemies();
    void drawRoomMechanics();
    void drawPlayer();
    void drawTile(int row, int col, sf::Color color);
    void drawCircleTile(int row, int col, sf::Color color);
    void drawEnemyTextureTile(int row, int col);
    void drawPurpleEnemyTextureTile(int row, int col);
    void drawKeyTextureTile(int row, int col);
    void drawHeartTextureTile(int row, int col);
    void drawEndOverlay(sf::Color color);
    void drawPailaText();
    void drawSiuuuText();
    void drawBlockLetter(const int pattern[7][5], float startX, float startY, float blockSize);
    void updateWindowTitle();
    void printFinalMessage();
    void loseLife();
    void restartFullGame();
    void playVictoryMusic();
    bool playerHasItemNamed(const std::string& itemName) const;
    void consumeCarriedItem();
    Item* findItemAtPlayerPosition();
    const Item* findVisibleItemAt(int roomId, int row, int col) const;
    const Enemy* findEnemyAt(int roomId, int row, int col) const;

public:
    Game();

    void initialize();
    void run();
};

#endif
