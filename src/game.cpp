#include "game.h"
#include <iostream>
#include <optional>
#include <string>

Game::Game() :
    window(sf::VideoMode(sf::Vector2u(static_cast<unsigned int>(WINDOW_WIDTH), static_cast<unsigned int>(WINDOW_HEIGHT))), "Dungeon Crawler SFML")
{
    currentRoom = 0;
    running = false;
    victory = false;
    defeat = false;
    finalMessagePrinted = false;
    lives = 3;
    lifeFlashTimer = 0.0f;
    restartTimer = 0.0f;
    patrolShootTimer = 0.0f;
    patrolMoveTimer = 0.0f;
    patrolRow = 2;
    patrolDirection = 1;
    firstRoomUnlocked = false;
    finalDoorUnlocked = false;
    redEnemyTextureLoaded = false;
    purpleEnemyTextureLoaded = false;
    portalTextureLoaded = false;
    keyTextureLoaded = false;
    heartTextureLoaded = false;
    victoryMusicLoaded = false;
    victoryMusicStarted = false;
}

void Game::initialize()
{
    buildRooms();
    buildEntities();
    loadAssets();
    loadAudio();

    currentRoom = &rooms[0];
    player.setPosition(ROOM_ROWS / 2, ROOM_COLS / 2);
    running = true;
    victory = false;
    defeat = false;
    finalMessagePrinted = false;
    lives = 3;
    lifeFlashTimer = 0.0f;
    restartTimer = 0.0f;
    victoryMusicStarted = false;
    patrolProjectiles.configure(static_cast<float>(TILE_SIZE));
    bossSystem.configure(static_cast<float>(TILE_SIZE));
    dynamicMaze.reset(&rooms[0], player.getPosition());
    lightSystem.reset();
    portalSystem.reset();
    guardianSystem.reset();
    bossSystem.reset();
    patrolProjectiles.clear();
    patrolShootTimer = 0.0f;
    patrolMoveTimer = 0.0f;
    patrolRow = 2;
    patrolDirection = 1;
    firstRoomUnlocked = false;
    finalDoorUnlocked = false;
    window.setFramerateLimit(60);
    updateWindowTitle();
}

void Game::resetWorldAfterLifeLost()
{
    player.removeCarriedItem();
    buildRooms();
    buildEntities();

    currentRoom = &rooms[0];
    player.setPosition(ROOM_ROWS / 2, ROOM_COLS / 2);
    dynamicMaze.reset(&rooms[0], player.getPosition());
    lightSystem.reset();
    portalSystem.reset();
    guardianSystem.reset();
    bossSystem.reset();
    patrolProjectiles.clear();
    patrolShootTimer = 0.0f;
    patrolMoveTimer = 0.0f;
    patrolRow = 2;
    patrolDirection = 1;
    firstRoomUnlocked = false;
    finalDoorUnlocked = false;
}

void Game::loadAssets()
{
    redEnemyTextureLoaded = redEnemyTexture.loadFromFile("assets/ludo.png");
    purpleEnemyTextureLoaded = purpleEnemyTexture.loadFromFile("assets/morado.png");
    portalTextureLoaded = portalTexture.loadFromFile("assets/portal.png");
    keyTextureLoaded = keyTexture.loadFromFile("assets/key.png");
    heartTextureLoaded = heartTexture.loadFromFile("assets/heart.png");
}

void Game::loadAudio()
{
    victoryMusicLoaded = victoryMusic.openFromFile("assets/condenado_al_exito.ogg");

    if (!victoryMusicLoaded)
    {
        victoryMusicLoaded = victoryMusic.openFromFile("assets/condenado_al_exito.wav");
    }
}

void Game::run()
{
    sf::Clock clock;
    float deltaTime;

    while (window.isOpen())
    {
        deltaTime = clock.restart().asSeconds();
        processEvents();

        if (running)
        {
            update(deltaTime);
        }
        else
        {
            printFinalMessage();

            if (defeat)
            {
                restartTimer = restartTimer + deltaTime;

                if (restartTimer >= 7.0f)
                {
                    restartFullGame();
                }
            }
        }

        render();
    }
}

void Game::buildRooms()
{
    int row;

    rooms[0].configure(0, "Laberinto Dinamico");
    rooms[1].configure(1, "Patrullero y Cazador");
    rooms[2].configure(2, "Luz Roja");
    rooms[3].configure(3, "Pasillo de Portales");
    rooms[4].configure(4, "Corazon de Magia");
    rooms[5].configure(5, "Puerta del Reino Oscuro");

    rooms[0].setExit(DIRECTION_RIGHT, 1);
    rooms[0].setExit(DIRECTION_DOWN, 3);

    rooms[1].setExit(DIRECTION_LEFT, 0);
    rooms[1].setExit(DIRECTION_RIGHT, 2);
    rooms[1].setExit(DIRECTION_DOWN, 4);

    rooms[2].setExit(DIRECTION_LEFT, 1);
    rooms[2].setExit(DIRECTION_DOWN, 5);

    rooms[3].setExit(DIRECTION_UP, 0);
    rooms[3].setExit(DIRECTION_RIGHT, 4);

    rooms[4].setExit(DIRECTION_UP, 1);
    rooms[4].setExit(DIRECTION_LEFT, 3);
    rooms[4].setExit(DIRECTION_RIGHT, 5);

    rooms[5].setExit(DIRECTION_UP, 2);
    rooms[5].setExit(DIRECTION_LEFT, 4);
    rooms[5].setTile(2, 5, '#');
    rooms[5].setTile(3, 5, '#');
    rooms[5].setTile(5, 5, '#');
    rooms[5].setTile(6, 5, '#');
    rooms[5].setTile(2, 10, '#');
    rooms[5].setTile(6, 10, '#');
    rooms[5].setTile(2, 14, '#');
    rooms[5].setTile(3, 14, '#');
    rooms[5].setTile(5, 14, '#');
    rooms[5].setTile(6, 14, '#');

    for (row = 2; row < ROOM_ROWS - 2; row++)
    {
        rooms[1].setTile(row, 6, '#');
        rooms[3].setTile(row, 14, '#');
    }

    rooms[2].setTile(2, 7, '#');
    rooms[2].setTile(3, 7, '#');
    rooms[2].setTile(4, 7, '#');
    rooms[2].setTile(4, 8, '#');
    rooms[2].setTile(4, 9, '#');

    rooms[4].setTile(3, 8, '#');
    rooms[4].setTile(3, 9, '#');
    rooms[4].setTile(3, 10, '#');
    rooms[4].setTile(5, 10, '#');
    rooms[4].setTile(5, 11, '#');
    rooms[4].setTile(5, 12, '#');

    rooms[5].setTile(ROOM_ROWS / 2, ROOM_COLS - 3, 'E');
}

void Game::buildEntities()
{
    enemies[0].configure("Murcielago rapido", 'M', 1, 3, 2, 4);
    enemies[1].configure("Guardia lento", 'G', 2, 1, 7, 18);
    enemies[2].configure("Sombra rapida", 'S', 1, 5, 6, 16);
    enemies[3].configure("Esqueleto lento", 'Q', 2, 4, 6, 5);

    items[0].configure("Llave dorada", 'K', 0, 2, 17);
    items[1].configure("Antorcha", 'T', 0, 2, 3);
    items[2].configure("Corazon magico", 'H', 4, ROOM_ROWS / 2, ROOM_COLS / 2);
    items[3].configure("Llave final", 'K', 3, 2, 10);
    items[3].deactivate();
}

void Game::processEvents()
{
    std::optional<sf::Event> event;
    const sf::Event::KeyPressed* keyPressed;

    event = window.pollEvent();

    while (event.has_value())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        else
        {
            keyPressed = event->getIf<sf::Event::KeyPressed>();

            if (keyPressed != 0)
            {
                processKey(keyPressed->code);
            }
        }

        event = window.pollEvent();
    }
}

void Game::processKey(sf::Keyboard::Key key)
{
    bool movementKey;

    if (key == sf::Keyboard::Key::Escape)
    {
        window.close();
        return;
    }

    if (!running)
    {
        return;
    }

    movementKey = key == sf::Keyboard::Key::W ||
                  key == sf::Keyboard::Key::Up ||
                  key == sf::Keyboard::Key::S ||
                  key == sf::Keyboard::Key::Down ||
                  key == sf::Keyboard::Key::A ||
                  key == sf::Keyboard::Key::Left ||
                  key == sf::Keyboard::Key::D ||
                  key == sf::Keyboard::Key::Right;

    if (currentRoom->getId() == 2 && lightSystem.isOrange() && movementKey)
    {
        loseLife();
        return;
    }

    if (key == sf::Keyboard::Key::W || key == sf::Keyboard::Key::Up)
    {
        tryMovePlayer(-1, 0);
    }
    else if (key == sf::Keyboard::Key::S || key == sf::Keyboard::Key::Down)
    {
        tryMovePlayer(1, 0);
    }
    else if (key == sf::Keyboard::Key::A || key == sf::Keyboard::Key::Left)
    {
        tryMovePlayer(0, -1);
    }
    else if (key == sf::Keyboard::Key::D || key == sf::Keyboard::Key::Right)
    {
        tryMovePlayer(0, 1);
    }
    else if (key == sf::Keyboard::Key::E)
    {
        pickUpItem();
    }
    else if (key == sf::Keyboard::Key::R)
    {
        dropItem();
    }

    checkFinalState();
    updateWindowTitle();
}

void Game::tryMovePlayer(int rowChange, int colChange)
{
    Position position;
    int nextRow;
    int nextCol;
    int direction;

    position = player.getPosition();
    nextRow = position.row + rowChange;
    nextCol = position.col + colChange;
    direction = -1;

    if (!currentRoom->isWalkable(nextRow, nextCol))
    {
        return;
    }

    if (currentRoom->isDoor(nextRow, nextCol, &direction))
    {
        tryChangeRoom(direction);
        return;
    }

    player.setPosition(nextRow, nextCol);
}

void Game::tryChangeRoom(int direction)
{
    int nextRoomId;
    Position entry;
    int currentRoomId;
    Item* carriedItem;

    currentRoomId = currentRoom->getId();
    nextRoomId = currentRoom->getExit(direction);

    if (nextRoomId < 0 || nextRoomId >= ROOM_COUNT)
    {
        return;
    }

    if (currentRoomId == 0 && !firstRoomUnlocked && !playerHasItemNamed("Llave dorada"))
    {
        dynamicMaze.activateHunter();
        return;
    }

    if (currentRoomId == 0 && !firstRoomUnlocked && playerHasItemNamed("Llave dorada"))
    {
        carriedItem = player.removeCarriedItem();

        if (carriedItem != 0)
        {
            carriedItem->deactivate();
        }

        firstRoomUnlocked = true;
    }

    if (currentRoomId == 3 && nextRoomId == 4 && !finalDoorUnlocked)
    {
        if (!playerHasItemNamed("Llave final"))
        {
            return;
        }

        consumeCarriedItem();
        finalDoorUnlocked = true;
    }

    if (currentRoomId == 4 && nextRoomId == 5 && (!finalDoorUnlocked || !playerHasItemNamed("Corazon magico")))
    {
        return;
    }

    currentRoom = &rooms[nextRoomId];
    entry = currentRoom->getEntryPosition(direction);
    player.setPosition(entry.row, entry.col);

    if (nextRoomId == 2)
    {
        lightSystem.reset();
    }
}

void Game::pickUpItem()
{
    Item* item;

    if (player.hasItem())
    {
        return;
    }

    item = findItemAtPlayerPosition();

    if (item != 0)
    {
        player.pickItem(item);
    }
}

void Game::dropItem()
{
    if (player.hasItem())
    {
        player.dropItem(currentRoom->getId());
    }
}

void Game::update(float deltaTime)
{
    if (lifeFlashTimer > 0.0f)
    {
        lifeFlashTimer = lifeFlashTimer - deltaTime;
    }

    updateEnemies(deltaTime);
    updateRoomMechanics(deltaTime);
    checkFinalState();
    updateWindowTitle();
}

void Game::updateEnemies(float deltaTime)
{
    int index;
    Position playerPosition;

    playerPosition = player.getPosition();

    for (index = 0; index < ENEMY_COUNT; index++)
    {
        enemies[index].update(deltaTime, currentRoom, playerPosition, currentRoom->getId());
    }
}

void Game::updateRoomMechanics(float deltaTime)
{
    Position playerPosition;
    Position heartPosition;
    bool heartCarried;
    float projectileSpeed;
    Position portalPosition;

    playerPosition = player.getPosition();

    if (currentRoom->getId() == 0)
    {
        dynamicMaze.update(deltaTime, currentRoom, playerPosition);
    }
    else if (currentRoom->getId() == 1)
    {
        projectileSpeed = 180.0f;
        patrolMoveTimer = patrolMoveTimer + deltaTime;
        patrolShootTimer = patrolShootTimer + deltaTime;

        if (patrolMoveTimer > 0.40f)
        {
            patrolMoveTimer = 0.0f;
            patrolRow = patrolRow + patrolDirection;

            if (patrolRow <= 1 || patrolRow >= ROOM_ROWS - 2)
            {
                patrolDirection = patrolDirection * -1;
            }
        }

        if (patrolShootTimer > 1.2f)
        {
            patrolShootTimer = 0.0f;
            patrolProjectiles.shootFromCell(patrolRow, ROOM_COLS - 4, -projectileSpeed, 0.0f);
        }

        patrolProjectiles.update(deltaTime, currentRoom);
    }
    else if (currentRoom->getId() == 2)
    {
        lightSystem.update(deltaTime);
    }
    else if (currentRoom->getId() == 3)
    {
        portalPosition = playerPosition;

        if (portalSystem.tryUsePortal(&portalPosition))
        {
            player.setPosition(portalPosition.row, portalPosition.col);
            playerPosition = portalPosition;

            if (portalPosition.row == 4 && portalPosition.col == ROOM_COLS - 2 && !items[3].isActive())
            {
                items[3].activateAt(3, 4, ROOM_COLS - 3);
            }
        }

        portalSystem.update(deltaTime, currentRoom, playerPosition);
    }
    else if (currentRoom->getId() == 4)
    {
        heartPosition = items[2].getPosition();
        heartCarried = items[2].isCarried();
        guardianSystem.update(deltaTime, currentRoom, playerPosition, heartPosition, heartCarried);
    }
    else if (currentRoom->getId() == 5)
    {
        bossSystem.update(deltaTime, currentRoom, playerPosition);
    }
}

void Game::checkFinalState()
{
    int index;
    Position playerPosition;
    const Item* carriedItem;
    char tile;

    if (!running)
    {
        return;
    }

    playerPosition = player.getPosition();

    for (index = 0; index < ENEMY_COUNT; index++)
    {
        if (enemies[index].touchesPlayer(playerPosition, currentRoom->getId()))
        {
            loseLife();
            return;
        }
    }

    if (currentRoom->getId() == 0 && dynamicMaze.touchesPlayer(playerPosition))
    {
        loseLife();
        return;
    }

    if (currentRoom->getId() == 1 && patrolProjectiles.touchesPlayer(playerPosition))
    {
        loseLife();
        return;
    }

    if (currentRoom->getId() == 3 && portalSystem.touchesPlayer(playerPosition))
    {
        loseLife();
        return;
    }

    if (currentRoom->getId() == 4 && guardianSystem.touchesPlayer(playerPosition))
    {
        loseLife();
        return;
    }

    if (currentRoom->getId() == 5 && bossSystem.touchesPlayer(playerPosition))
    {
        loseLife();
        return;
    }

    carriedItem = player.getCarriedItem();
    tile = currentRoom->getTile(playerPosition.row, playerPosition.col);

    if (tile == 'E' && carriedItem != 0 && carriedItem->getName() == "Corazon magico")
    {
        running = false;
        victory = true;
        playVictoryMusic();
        updateWindowTitle();
    }
}

void Game::render()
{
    window.clear(sf::Color(18, 20, 24));
    drawRoom();
    drawItems();
    drawEnemies();
    drawRoomMechanics();
    drawPlayer();

    if (currentRoom->getId() == 2)
    {
        lightSystem.drawOverlay(&window, WINDOW_WIDTH, WINDOW_HEIGHT);
    }

    if (lifeFlashTimer > 0.0f)
    {
        drawEndOverlay(sf::Color(180, 30, 30, 115));
    }

    if (victory)
    {
        drawEndOverlay(sf::Color(60, 130, 80, 110));
        drawSiuuuText();
    }
    else if (defeat)
    {
        drawEndOverlay(sf::Color(160, 40, 40, 110));
        drawPailaText();
    }

    window.display();
}

void Game::drawRoom()
{
    int row;
    int col;
    char tile;
    sf::Color color;

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            tile = currentRoom->getTile(row, col);

            if (tile == '#')
            {
                color = sf::Color(30, 70, 160);
            }
            else if (tile == '+')
            {
                color = sf::Color(190, 150, 70);
            }
            else if (tile == 'E')
            {
                color = sf::Color(70, 240, 110);
            }
            else
            {
                color = sf::Color(34, 38, 45);
            }

            drawTile(row, col, color);
        }
    }
}

void Game::drawItems()
{
    int index;
    Position position;
    sf::Color color;

    for (index = 0; index < ITEM_COUNT; index++)
    {
        if (items[index].isActive() && !items[index].isCarried() && items[index].getRoomId() == currentRoom->getId())
        {
            position = items[index].getPosition();

            if (items[index].getSymbol() == 'K')
            {
                if (keyTextureLoaded)
                {
                    drawKeyTextureTile(position.row, position.col);
                    continue;
                }

                color = sf::Color(235, 210, 70);
            }
            else if (items[index].getSymbol() == 'H')
            {
                if (heartTextureLoaded)
                {
                    drawHeartTextureTile(position.row, position.col);
                    continue;
                }

                color = sf::Color(255, 70, 160);
            }
            else
            {
                color = sf::Color(235, 125, 55);
            }

            drawTile(position.row, position.col, color);
        }
    }
}

void Game::drawEnemies()
{
    int index;
    Position position;
    sf::Color color;

    for (index = 0; index < ENEMY_COUNT; index++)
    {
        if (enemies[index].isActive() && enemies[index].getRoomId() == currentRoom->getId())
        {
            position = enemies[index].getPosition();

            if (enemies[index].getType() == 1)
            {
                if (redEnemyTextureLoaded)
                {
                    drawEnemyTextureTile(position.row, position.col);
                    continue;
                }

                color = sf::Color(195, 55, 70);
            }
            else
            {
                if (purpleEnemyTextureLoaded)
                {
                    drawPurpleEnemyTextureTile(position.row, position.col);
                    continue;
                }

                color = sf::Color(145, 65, 175);
            }

            drawTile(position.row, position.col, color);
        }
    }
}

void Game::drawRoomMechanics()
{
    sf::RectangleShape rectangle;

    if (currentRoom->getId() == 0)
    {
        dynamicMaze.draw(&window, static_cast<float>(TILE_SIZE), redEnemyTextureLoaded ? &redEnemyTexture : 0);
    }
    else if (currentRoom->getId() == 1)
    {
        if (redEnemyTextureLoaded)
        {
            drawEnemyTextureTile(patrolRow, ROOM_COLS - 4);
        }
        else
        {
            drawTile(patrolRow, ROOM_COLS - 4, sf::Color(210, 40, 55));
        }

        patrolProjectiles.draw(&window, sf::Color(255, 120, 60));
    }
    else if (currentRoom->getId() == 2)
    {
        drawCircleTile(1, 1, sf::Color(210, 210, 210));
        drawCircleTile(1, ROOM_COLS - 2, sf::Color(210, 210, 210));
    }
    else if (currentRoom->getId() == 3)
    {
        portalSystem.draw(&window, static_cast<float>(TILE_SIZE), redEnemyTextureLoaded ? &redEnemyTexture : 0, portalTextureLoaded ? &portalTexture : 0);
    }
    else if (currentRoom->getId() == 4)
    {
        guardianSystem.draw(&window, static_cast<float>(TILE_SIZE), redEnemyTextureLoaded ? &redEnemyTexture : 0);
    }
    else if (currentRoom->getId() == 5)
    {
        drawCircleTile(ROOM_ROWS / 2, ROOM_COLS - 3, sf::Color(230, 190, 45));
        bossSystem.draw(&window, static_cast<float>(TILE_SIZE), redEnemyTextureLoaded ? &redEnemyTexture : 0);
    }
}

void Game::drawPlayer()
{
    Position position;

    position = player.getPosition();
    drawTile(position.row, position.col, sf::Color(60, 210, 90));
}

void Game::drawTile(int row, int col, sf::Color color)
{
    sf::RectangleShape rectangle;
    float size;
    float x;
    float y;

    size = static_cast<float>(TILE_SIZE - 2);
    x = static_cast<float>(col * TILE_SIZE + 1);
    y = static_cast<float>(row * TILE_SIZE + 1);

    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setPosition(sf::Vector2f(x, y));
    rectangle.setFillColor(color);
    window.draw(rectangle);
}

void Game::drawCircleTile(int row, int col, sf::Color color)
{
    sf::CircleShape circle;
    float radius;

    radius = static_cast<float>(TILE_SIZE) / 3.0f;
    circle.setRadius(radius);
    circle.setPosition(sf::Vector2f(static_cast<float>(col * TILE_SIZE) + radius / 2.0f, static_cast<float>(row * TILE_SIZE) + radius / 2.0f));
    circle.setFillColor(color);
    window.draw(circle);
}

void Game::drawEnemyTextureTile(int row, int col)
{
    sf::RectangleShape rectangle;
    float size;
    float x;
    float y;

    size = static_cast<float>(TILE_SIZE - 2);
    x = static_cast<float>(col * TILE_SIZE + 1);
    y = static_cast<float>(row * TILE_SIZE + 1);

    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setPosition(sf::Vector2f(x, y));
    rectangle.setTexture(&redEnemyTexture);
    window.draw(rectangle);
}

void Game::drawPurpleEnemyTextureTile(int row, int col)
{
    sf::RectangleShape rectangle;
    float size;
    float x;
    float y;

    size = static_cast<float>(TILE_SIZE - 2);
    x = static_cast<float>(col * TILE_SIZE + 1);
    y = static_cast<float>(row * TILE_SIZE + 1);

    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setPosition(sf::Vector2f(x, y));
    rectangle.setTexture(&purpleEnemyTexture);
    window.draw(rectangle);
}

void Game::drawKeyTextureTile(int row, int col)
{
    sf::RectangleShape rectangle;
    float size;
    float x;
    float y;

    size = static_cast<float>(TILE_SIZE - 2);
    x = static_cast<float>(col * TILE_SIZE + 1);
    y = static_cast<float>(row * TILE_SIZE + 1);

    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setPosition(sf::Vector2f(x, y));
    rectangle.setTexture(&keyTexture);
    window.draw(rectangle);
}

void Game::drawHeartTextureTile(int row, int col)
{
    sf::RectangleShape rectangle;
    float size;
    float x;
    float y;

    size = static_cast<float>(TILE_SIZE - 2);
    x = static_cast<float>(col * TILE_SIZE + 1);
    y = static_cast<float>(row * TILE_SIZE + 1);

    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setPosition(sf::Vector2f(x, y));
    rectangle.setTexture(&heartTexture);
    window.draw(rectangle);
}

void Game::drawEndOverlay(sf::Color color)
{
    sf::RectangleShape rectangle;

    rectangle.setSize(sf::Vector2f(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)));
    rectangle.setPosition(sf::Vector2f(0.0f, 0.0f));
    rectangle.setFillColor(color);
    window.draw(rectangle);
}

void Game::drawPailaText()
{
    int letterP[7][5] = {
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0}
    };
    int letterA[7][5] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    };
    int letterI[7][5] = {
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1}
    };
    int letterL[7][5] = {
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    };
    float blockSize;
    float startX;
    float startY;
    float spacing;

    blockSize = 12.0f;
    spacing = blockSize * 6.0f;
    startX = 120.0f;
    startY = 120.0f;

    drawBlockLetter(letterP, startX, startY, blockSize);
    drawBlockLetter(letterA, startX + spacing, startY, blockSize);
    drawBlockLetter(letterI, startX + spacing * 2.0f, startY, blockSize);
    drawBlockLetter(letterL, startX + spacing * 3.0f, startY, blockSize);
    drawBlockLetter(letterA, startX + spacing * 4.0f, startY, blockSize);
}

void Game::drawSiuuuText()
{
    int letterS[7][5] = {
        {0, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 0}
    };
    int letterI[7][5] = {
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1}
    };
    int letterU[7][5] = {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 1, 1, 0}
    };
    float blockSize;
    float startX;
    float startY;
    float spacing;

    blockSize = 12.0f;
    spacing = blockSize * 6.0f;
    startX = 135.0f;
    startY = 120.0f;

    drawBlockLetter(letterS, startX, startY, blockSize);
    drawBlockLetter(letterI, startX + spacing, startY, blockSize);
    drawBlockLetter(letterU, startX + spacing * 2.0f, startY, blockSize);
    drawBlockLetter(letterU, startX + spacing * 3.0f, startY, blockSize);
    drawBlockLetter(letterU, startX + spacing * 4.0f, startY, blockSize);
}

void Game::drawBlockLetter(const int pattern[7][5], float startX, float startY, float blockSize)
{
    int row;
    int col;
    sf::RectangleShape rectangle;

    rectangle.setSize(sf::Vector2f(blockSize - 1.0f, blockSize - 1.0f));
    rectangle.setFillColor(sf::Color(255, 230, 80));

    for (row = 0; row < 7; row++)
    {
        for (col = 0; col < 5; col++)
        {
            if (pattern[row][col] == 1)
            {
                rectangle.setPosition(sf::Vector2f(startX + static_cast<float>(col) * blockSize, startY + static_cast<float>(row) * blockSize));
                window.draw(rectangle);
            }
        }
    }
}

void Game::updateWindowTitle()
{
    std::string title;
    const Item* carriedItem;

    title = "Dungeon SFML | Sala ";
    title = title + std::to_string(currentRoom->getId() + 1);
    title = title + ": ";
    title = title + currentRoom->getName();
    title = title + " | Inventario: ";

    carriedItem = player.getCarriedItem();

    if (carriedItem != 0)
    {
        title = title + carriedItem->getName();
    }
    else
    {
        title = title + "vacio";
    }

    if (victory)
    {
        title = title + " | Victoria";
    }
    else if (defeat)
    {
        title = title + " | Derrota";
    }
    else
    {
        title = title + " | Vidas: ";
        title = title + std::to_string(lives);
        title = title + " | W A S D / Flechas, E recoger, R soltar, Esc salir";
    }

    window.setTitle(title);
}

void Game::loseLife()
{
    lives--;
    lifeFlashTimer = 0.65f;

    if (lives <= 0)
    {
        lives = 0;
        running = false;
        defeat = true;
        restartTimer = 0.0f;
        updateWindowTitle();
        return;
    }

    resetWorldAfterLifeLost();
    updateWindowTitle();
}

void Game::restartFullGame()
{
    player.removeCarriedItem();
    buildRooms();
    buildEntities();

    currentRoom = &rooms[0];
    player.setPosition(ROOM_ROWS / 2, ROOM_COLS / 2);
    running = true;
    victory = false;
    defeat = false;
    finalMessagePrinted = false;
    victoryMusicStarted = false;
    lives = 3;
    lifeFlashTimer = 0.0f;
    restartTimer = 0.0f;
    dynamicMaze.reset(&rooms[0], player.getPosition());
    lightSystem.reset();
    portalSystem.reset();
    guardianSystem.reset();
    bossSystem.reset();
    patrolProjectiles.clear();
    patrolShootTimer = 0.0f;
    patrolMoveTimer = 0.0f;
    patrolRow = 2;
    patrolDirection = 1;
    firstRoomUnlocked = false;
    finalDoorUnlocked = false;
    updateWindowTitle();
}

void Game::playVictoryMusic()
{
    if (victoryMusicLoaded && !victoryMusicStarted)
    {
        victoryMusic.play();
        victoryMusicStarted = true;
    }
}

void Game::printFinalMessage()
{
    if (finalMessagePrinted)
    {
        return;
    }

    if (victory)
    {
        std::cout << "Victoria: entraste al portal final con el Corazon magico." << std::endl;
    }
    else if (defeat)
    {
        std::cout << "PAILA: se acabaron las vidas." << std::endl;
    }

    finalMessagePrinted = true;
}

bool Game::playerHasItemNamed(const std::string& itemName) const
{
    const Item* carriedItem;

    carriedItem = player.getCarriedItem();

    return carriedItem != 0 && carriedItem->getName() == itemName;
}

void Game::consumeCarriedItem()
{
    Item* item;

    item = player.removeCarriedItem();

    if (item != 0)
    {
        item->deactivate();
    }
}

Item* Game::findItemAtPlayerPosition()
{
    int index;
    Position playerPosition;
    Position itemPosition;

    playerPosition = player.getPosition();

    for (index = 0; index < ITEM_COUNT; index++)
    {
        itemPosition = items[index].getPosition();

        if (items[index].isActive() &&
            !items[index].isCarried() &&
            items[index].getRoomId() == currentRoom->getId() &&
            itemPosition.row == playerPosition.row &&
            itemPosition.col == playerPosition.col)
        {
            return &items[index];
        }
    }

    return 0;
}

const Item* Game::findVisibleItemAt(int roomId, int row, int col) const
{
    int index;
    Position position;

    for (index = 0; index < ITEM_COUNT; index++)
    {
        position = items[index].getPosition();

        if (items[index].isActive() &&
            !items[index].isCarried() &&
            items[index].getRoomId() == roomId &&
            position.row == row &&
            position.col == col)
        {
            return &items[index];
        }
    }

    return 0;
}

const Enemy* Game::findEnemyAt(int roomId, int row, int col) const
{
    int index;
    Position position;

    for (index = 0; index < ENEMY_COUNT; index++)
    {
        position = enemies[index].getPosition();

        if (enemies[index].isActive() &&
            enemies[index].getRoomId() == roomId &&
            position.row == row &&
            position.col == col)
        {
            return &enemies[index];
        }
    }

    return 0;
}
