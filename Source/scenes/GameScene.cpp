// #include "GameScene.h"

// using namespace ax;

// Scene* GameScene::createScene()
// {
//     return GameScene::create();
// }

// // bool GameScene::init()
// // {
// //     if (!Scene::init())
// //     {
// //         return false;
// //     }

// //     cellSize = 100.0f;

// //     boardNode = Node::create();

// //     this->addChild(boardNode);

// //     createBoard();

// //     setupTouchHandling();

// //     return true;
// // }

// bool GameScene::init()
// {
//     if (!Scene::init())
//     {
//         return false;
//     }

//     isAnimating = false;

//     cellSize = 100.0f;

//     Size visibleSize = Director::getInstance()->getVisibleSize();

//     boardStartX =
//         (visibleSize.width - (BoardManager::COLS * cellSize)) / 2;

//     boardStartY = 100.0f;

//     boardLayer = Node::create();
//     tokenLayer = Node::create();

//     this->addChild(boardLayer);
//     this->addChild(tokenLayer);

//     for (int row = 0; row < BoardManager::ROWS; row++)
//     {
//         for (int col = 0; col < BoardManager::COLS; col++)
//         {
//             tokenSprites[row][col] = nullptr;
//         }
//     }

//     createBoard();

//     setupTouchHandling();

//     createRestartButton();

//     return true;
// }

// // void GameScene::createBoard()
// // {
// //     Size visibleSize = Director::getInstance()->getVisibleSize();

// //     float startX = (visibleSize.width - (BoardManager::COLS * cellSize)) / 2;

// //     float startY = 100.0f;

// //     for (int row = 0; row < BoardManager::ROWS; row++)
// //     {
// //         for (int col = 0; col < BoardManager::COLS; col++)
// //         {
// //             auto cell = DrawNode::create();

// //             cell->drawSolidCircle(
// //                 Vec2::ZERO,
// //                 40,
// //                 0,
// //                 50,
// //                 Color4F(0.2f, 0.2f, 1.0f, 1.0f)
// //             );

// //             cell->setPosition(
// //                 startX + col * cellSize,
// //                 startY + (BoardManager::ROWS - 1 - row) * cellSize
// //             );

// //             boardNode->addChild(cell);
// //         }
// //     }
// // }

// void GameScene::createBoard()
// {
//     for (int row = 0; row < BoardManager::ROWS; row++)
//     {
//         for (int col = 0; col < BoardManager::COLS; col++)
//         {
//             auto cell = DrawNode::create();

//             cell->drawSolidCircle(
//                 Vec2::ZERO,
//                 40,
//                 0,
//                 50,
//                 Color4F(0.2f, 0.2f, 1.0f, 1.0f)
//             );

//             cell->setPosition(getCellPosition(row, col));

//             boardLayer->addChild(cell);
//         }
//     }
// }

// Vec2 GameScene::getCellPosition(int row, int col)
// {
//     return Vec2(
//         boardStartX + col * cellSize,
//         boardStartY + (BoardManager::ROWS - 1 - row) * cellSize
//     );
// }

// void GameScene::setupTouchHandling()
// {
//     auto listener = EventListenerTouchOneByOne::create();

//     listener->onTouchBegan = [=](Touch* touch, Event* event)
//     {
//         handleColumnTouch(touch->getLocation().x);

//         return true;
//     };

//     _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
// }

// void GameScene::handleColumnTouch(float xPosition)
// {

//     if (isAnimating)
//     {
//     return;
//     }

//     if (turnManager.isGameOver())
//     {
//         return;
//     }

//     Size visibleSize = Director::getInstance()->getVisibleSize();

//     float startX = (visibleSize.width - (BoardManager::COLS * cellSize)) / 2;

//     int col = (xPosition - startX) / cellSize;

//     if (col < 0 || col >= BoardManager::COLS)
//     {
//         return;
//     }

//     int placedRow;

//     int currentPlayer = turnManager.getCurrentPlayer();

//     bool success =
//         boardManager.placeToken(col, currentPlayer, placedRow);

//     if (!success)
//     {
//         return;
//     }

//     dropToken(placedRow, col, currentPlayer);

//     bool winner =
//         boardManager.checkWinner(placedRow, col, currentPlayer);

//     // if (winner)
//     // {
//     //     turnManager.setWinner(currentPlayer);

//     //     AXLOG("PLAYER %d WINS!", currentPlayer);

//     //     return;
//     // }

//     if (winner)
//     {
//     turnManager.setWinner(currentPlayer);

//     showWinner(currentPlayer);

//     return;
//     }

//     turnManager.switchTurn();
// }

// // void GameScene::dropToken(int row, int col, int player)
// // {
// //     Size visibleSize = Director::getInstance()->getVisibleSize();

// //     float startX = (visibleSize.width - (BoardManager::COLS * cellSize)) / 2;

// //     float startY = 100.0f;

// //     auto token = DrawNode::create();

// //     Color4F color;

// //     if (player == 1)
// //     {
// //         color = Color4F::RED;
// //     }
// //     else
// //     {
// //         color = Color4F::YELLOW;
// //     }

// //     token->drawSolidCircle(
// //         Vec2::ZERO,
// //         35,
// //         0,
// //         50,
// //         color
// //     );

// //     token->setPosition(
// //         startX + col * cellSize,
// //         startY + (BoardManager::ROWS - 1 - row) * cellSize
// //     );

// //     boardNode->addChild(token);
// // }

// void GameScene::dropToken(int row, int col, int player)
// {
//     auto token = DrawNode::create();

//     Color4F color;

//     if (player == 1)
//     {
//         color = Color4F::RED;
//     }
//     else
//     {
//         color = Color4F::YELLOW;
//     }

//     token->drawSolidCircle(
//         Vec2::ZERO,
//         35,
//         0,
//         50,
//         color
//     );

//     Vec2 finalPosition = getCellPosition(row, col);

//     Vec2 startPosition =
//         Vec2(finalPosition.x,
//              finalPosition.y + 700);

//     token->setPosition(startPosition);

//     tokenLayer->addChild(token);

//     tokenSprites[row][col] = token;

//     auto moveAction =
//         MoveTo::create(0.35f, finalPosition);

//     isAnimating = true;

//     // token->runAction(moveAction);

//     auto finishCallback = CallFunc::create([=]()
// {
//     isAnimating = false;
// });

// auto sequence =
//     Sequence::create(
//         moveAction,
//         finishCallback,
//         nullptr
//     );

// token->runAction(sequence);

// }

// void GameScene::createRestartButton()
// {
//     Size visibleSize =
//         Director::getInstance()->getVisibleSize();

//     auto restartLabel =
//         Label::createWithSystemFont(
//             "Restart",
//             "Arial",
//             32
//         );

//     auto restartItem =
//         MenuItemLabel::create(
//             restartLabel,
//             AX_CALLBACK_1(GameScene::restartGame, this)
//         );

//     restartItem->setPosition(
//         visibleSize.width / 2,
//         50
//     );

//     auto menu = Menu::create(restartItem, nullptr);

//     menu->setPosition(Vec2::ZERO);

//     this->addChild(menu, 200);
// }

// void GameScene::restartGame(ax::Object* sender)
// {
//     boardManager.resetBoard();

//     turnManager.reset();

//     tokenLayer->removeAllChildren();

//     for (int row = 0; row < BoardManager::ROWS; row++)
//     {
//         for (int col = 0; col < BoardManager::COLS; col++)
//         {
//             tokenSprites[row][col] = nullptr;
//         }
//     }

//     if (resultOverlay != nullptr)
//     {
//         resultOverlay->removeFromParent();

//         resultOverlay = nullptr;
//     }
// }

// void GameScene::showWinner(int player)
// {
//     Size visibleSize =
//         Director::getInstance()->getVisibleSize();

//     resultOverlay =
//         LayerColor::create(
//             Color4B(0, 0, 0, 180)
//         );

//     this->addChild(resultOverlay, 100);

//     std::string text;

//     if (player == 1)
//     {
//         text = "PLAYER 1 WINS!";
//     }
//     else if(player ==2)
//     {
//         text = "PLAYER 2 WINS!";
//     }
//     else
//     {
//         text = "IT'S A DRAW!";
//     }

//     winnerLabel = Label::createWithSystemFont(
//         text,
//         "Arial",
//         48
//     );

//     winnerLabel->setPosition(
//         visibleSize.width / 2,
//         visibleSize.height / 2
//     );

//     resultOverlay->addChild(winnerLabel);
// }

#include "GameScene.h"
#include "MainMenuScene.h"
#include "ui/CocosGUI.h"
#include "audio/AudioEngine.h"
#include "../networking/NetworkManager.h"
// #include "json/document.h"
#include "rapidjson/document.h"

// Set this to true to connect to the live online production server, or false for local development
#define USE_PRODUCTION_SERVER true

using namespace ax;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

void GameScene::onExit()
{
    if (currentMode == GameMode::ONLINE_MULTIPLAYER || currentMode == GameMode::PLAYER_VS_BOT)
    {
        NetworkManager::getInstance().onMessageReceived = nullptr;
        NetworkManager::getInstance().disconnect();
    }

    Scene::onExit();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    // set bot difficulty
    botDifficulty = BotDifficulty::MEDIUM;

    isMyTurn             = false;
    myOnlinePlayerNumber = 0;

    isOnlineGameStarted = false;

    onlinePlayerNumber = 0;

    matchmakingLabel   = nullptr;
    matchmakingOverlay = nullptr;

    isAnimating          = false;
    opponentDisconnected = false;

    cellSize = 100.0f;

    Size visibleSize = Director::getInstance()->getVisibleSize();

    auto background = Sprite::create("images/bg_game.jpg");
    if (background)
    {
        background->setPosition(visibleSize.width / 2, visibleSize.height / 2);

        float scaleX = visibleSize.width / background->getContentSize().width;
        float scaleY = visibleSize.height / background->getContentSize().height;
        background->setScale(std::max(scaleX, scaleY));

        this->addChild(background, -100);
    }

    boardStartX = (visibleSize.width - (BoardManager::COLS * cellSize)) / 2;

    boardStartY = 140.0f;

    // boardLayer = Node::create();
    // tokenLayer = Node::create();

    // this->addChild(boardLayer);
    // this->addChild(tokenLayer);

    for (int row = 0; row < BoardManager::ROWS; row++)
    {
        for (int col = 0; col < BoardManager::COLS; col++)
        {
            tokenSprites[row][col] = nullptr;
        }
    }

    boardLayer = Node::create();
    this->addChild(boardLayer);

    tokenLayer = Node::create();
    boardLayer->addChild(tokenLayer, 5);

    createBoard();

    createTurnIndicator();

    setupTouchHandling();

    createRestartButton();

    createExitButton();

    return true;
}
void GameScene::setGameMode(GameMode mode)
{
    currentMode = mode;

    if (currentMode == GameMode::ONLINE_MULTIPLAYER)
    {
#if USE_PRODUCTION_SERVER
        NetworkManager::getInstance().connect("wss://connect4game-wu6g.onrender.com/ws");
#else
#if AX_TARGET_PLATFORM == AX_PLATFORM_ANDROID
        NetworkManager::getInstance().connect("ws://10.0.2.2:8080/ws");
#else
        NetworkManager::getInstance().connect("ws://127.0.0.1:8080/ws");
#endif
#endif

        NetworkManager::getInstance().onMessageReceived = [this](const std::string& message) {
            AXLOG("GameScene received: %s", message.c_str());

            rapidjson::Document document;
            document.Parse(message.c_str());

            if (document.HasParseError())
            {
                AXLOG("JSON Parse Error in GameScene");
                return;
            }

            if (document.HasMember("type") && document["type"].IsString())
            {
                std::string type = document["type"].GetString();

                if (type == "GAME_START")
                {
                    if (document.HasMember("player") && document["player"].IsString())
                    {
                        std::string playerStr = document["player"].GetString();
                        onlinePlayerNumber    = std::stoi(playerStr);
                        AXLOG("GAME_START: We are Player %d", onlinePlayerNumber);
                    }

                    performLocalReset();
                    isOnlineGameStarted = true;
                    hideMatchmakingUI();
                    updateTurnIndicator();
                    AXLOG("Online match started successfully!");
                }
                else if (type == "MOVE_MADE")
                {
                    if (document.HasMember("column") && document["column"].IsInt())
                    {
                        int column        = document["column"].GetInt();
                        int placedRow     = -1;
                        int currentPlayer = turnManager.getCurrentPlayer();

                        bool success = boardManager.placeToken(column, currentPlayer, placedRow);

                        if (success)
                        {
                            dropToken(placedRow, column, currentPlayer);
                            isAnimating = false;
                        }

                        AXLOG("Move synchronized: col %d", column);
                    }
                }
                else if (type == "GAME_DRAW")
                {
                    if (resultOverlay == nullptr)
                    {
                        showWinner(0);
                    }
                    AXLOG("Draw game received from server");
                }
                else if (type == "PLAYER_DISCONNECTED")
                {
                    if (turnManager.isGameOver())
                    {
                        AXLOG("Opponent disconnected after the game was already over. Ignoring message.");
                        return;
                    }
                    AXLOG("Opponent disconnected!");
                    opponentDisconnected = true;
                    turnManager.setWinner(onlinePlayerNumber);

                    if (turnLabel)
                    {
                        turnLabel->setString("Opponent Disconnected!");
                    }

                    showWinner(onlinePlayerNumber);
                }
            }
        };

        showMatchmakingUI();
    }
    else if (currentMode == GameMode::PLAYER_VS_BOT)
    {
#if USE_PRODUCTION_SERVER
        NetworkManager::getInstance().connect("wss://connect4game-wu6g.onrender.com/ws?mode=bot");
#else
#if AX_TARGET_PLATFORM == AX_PLATFORM_ANDROID
        NetworkManager::getInstance().connect("ws://10.0.2.2:8080/ws?mode=bot");
#else
        NetworkManager::getInstance().connect("ws://127.0.0.1:8080/ws?mode=bot");
#endif
#endif

        NetworkManager::getInstance().onMessageReceived = [this](const std::string& message) {
            rapidjson::Document document;
            document.Parse(message.c_str());

            if (document.HasParseError())
            {
                AXLOG("JSON Parse Error in GameScene (Bot)");
                return;
            }

            if (document.HasMember("type") && document["type"].IsString())
            {
                std::string type = document["type"].GetString();

                if (type == "BOT_MOVE_RESPONSE")
                {
                    if (document.HasMember("column") && document["column"].IsInt())
                    {
                        int botColumn = document["column"].GetInt();
                        executeBotMove(botColumn);
                    }
                }
            }
        };
    }
}

void GameScene::showMatchmakingUI()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();

    // 1. Create a dark backdrop overlay (z-order 450)
    matchmakingOverlay = LayerColor::create(Color4B(0, 0, 0, 180));
    this->addChild(matchmakingOverlay, 450);

    // 2. Create the Matchmaking Card Container
    float width  = 480.0f;
    float height = 280.0f;
    auto card    = Node::create();
    card->setContentSize(Size(width, height));
    card->setAnchorPoint(Vec2(0.5f, 0.5f));
    card->setPosition(visibleSize.width / 2.0f, visibleSize.height / 2.0f);
    matchmakingOverlay->addChild(card, 5);

    // Outer rounded border sprite (white cap)
    auto outerSprite = ui::Scale9Sprite::create("images/bg_rounded.png");
    if (outerSprite)
    {
        outerSprite->setCapInsets(Rect(40, 40, 120, 120));
        outerSprite->setContentSize(Size(width, height));
        outerSprite->setPosition(width / 2.0f, height / 2.0f);
        outerSprite->setColor(Color3B::WHITE);

        // Drop shadow for the card
        auto shadow = ui::Scale9Sprite::create("images/bg_rounded.png");
        shadow->setCapInsets(Rect(40, 40, 120, 120));
        shadow->setContentSize(Size(width, height));
        shadow->setPosition(width / 2.0f, (height / 2.0f) - 8.0f);
        shadow->setColor(Color3B(20, 20, 20));
        shadow->setOpacity(160);
        card->addChild(shadow, 0);

        card->addChild(outerSprite, 1);
    }

    // Inner rounded fill sprite (sleek dark violet-indigo)
    float innerWidth  = width - 16.0f;
    float innerHeight = height - 16.0f;
    auto innerSprite  = ui::Scale9Sprite::create("images/bg_rounded.png");
    if (innerSprite)
    {
        innerSprite->setCapInsets(Rect(40, 40, 120, 120));
        innerSprite->setContentSize(Size(innerWidth, innerHeight));
        innerSprite->setPosition(width / 2.0f, height / 2.0f);
        innerSprite->setColor(Color3B(40, 30, 80));  // Deep premium indigo
        card->addChild(innerSprite, 2);
    }

    // 3. Matchmaking Title text
    auto titleLabel = Label::createWithTTF("MATCHMAKING", "fonts/SuperJoyful.ttf", 36);
    if (!titleLabel)
    {
        titleLabel = Label::createWithSystemFont("MATCHMAKING", "Arial Black", 36);
    }
    titleLabel->setTextColor(Color4B(255, 215, 0, 255));  // Radiant Gold
    titleLabel->enableOutline(Color4B::BLACK, 3);
    titleLabel->setPosition(width / 2.0f, height - 60.0f);
    card->addChild(titleLabel, 3);

    // 4. Searching label (pulsing)
    matchmakingLabel = Label::createWithTTF("Searching for opponent...", "fonts/SuperJoyful.ttf", 26);
    if (!matchmakingLabel)
    {
        matchmakingLabel = Label::createWithSystemFont("Searching for opponent...", "Arial Black", 26);
    }
    matchmakingLabel->setTextColor(Color4B::WHITE);
    matchmakingLabel->enableOutline(Color4B::BLACK, 2);
    matchmakingLabel->setPosition(width / 2.0f, height / 2.0f - 10.0f);
    card->addChild(matchmakingLabel, 3);

    // 5. Soft loading subtitle text
    // auto subLabel = Label::createWithSystemFont("Please wait while we connect...", "Arial", 16);
    // subLabel->setTextColor(Color4B(180, 180, 220, 255));
    // subLabel->setPosition(width / 2.0f, 90.0f);
    // card->addChild(subLabel, 3);

    // Infinite pulsing action for the matchmaking card and text to make it alive
    auto scaleUp   = ScaleTo::create(1.0f, 1.03f);
    auto scaleDown = ScaleTo::create(1.0f, 0.97f);
    card->runAction(RepeatForever::create(Sequence::create(scaleUp, scaleDown, nullptr)));

    auto pulseTextUp   = FadeTo::create(0.8f, 255);
    auto pulseTextDown = FadeTo::create(0.8f, 120);
    matchmakingLabel->runAction(RepeatForever::create(Sequence::create(pulseTextDown, pulseTextUp, nullptr)));

    // 6. Add a beautiful Cancel/Exit Matchmaking Button at the bottom of the card!
    auto createBtnNode = [](const std::string& textStr) {
        float btnW   = 140.0f;
        float btnH   = 45.0f;
        auto btnNode = Node::create();
        btnNode->setContentSize(Size(btnW, btnH));
        btnNode->setAnchorPoint(Vec2(0.5f, 0.5f));

        auto drawNode = DrawNode::create();

        // Helper lambda to draw rounded rect
        auto drawRoundedRect = [](DrawNode* dn, const Vec2& origin, const Size& sz, float r, const Color4F& col) {
            float w = sz.width;
            float h = sz.height;
            // Center horizontal block
            dn->drawSolidRect(origin + Vec2(r, 0), origin + Vec2(w - r, h), col);
            // Center vertical block
            dn->drawSolidRect(origin + Vec2(0, r), origin + Vec2(w, h - r), col);

            // Four corners
            dn->drawSolidCircle(origin + Vec2(r, r), r, 0, 30, col);
            dn->drawSolidCircle(origin + Vec2(w - r, r), r, 0, 30, col);
            dn->drawSolidCircle(origin + Vec2(r, h - r), r, 0, 30, col);
            dn->drawSolidCircle(origin + Vec2(w - r, h - r), r, 0, 30, col);
        };

        float radius = 10.0f;
        // 1. Drop shadow (dark gray-blue, shifted down by 3px)
        drawRoundedRect(drawNode, Vec2(0.0f, -3.0f), Size(btnW, btnH), radius, Color4F(0.05f, 0.05f, 0.1f, 0.4f));

        // 2. Outer white rounded rectangle
        drawRoundedRect(drawNode, Vec2::ZERO, Size(btnW, btnH), radius, Color4F::WHITE);

        // 3. Inner red rounded rectangle
        float border = 4.0f;
        drawRoundedRect(drawNode, Vec2(border, border), Size(btnW - border * 2.0f, btnH - border * 2.0f), radius - 2.0f,
                        Color4F(220.0f / 255.0f, 50.0f / 255.0f, 50.0f / 255.0f, 1.0f));

        btnNode->addChild(drawNode, 1);

        auto lbl = Label::createWithSystemFont(textStr, "Arial Black", 16);
        lbl->setTextColor(Color4B::WHITE);
        lbl->enableOutline(Color4B::BLACK, 2);
        lbl->setPosition(btnW / 2.0f, btnH / 2.0f);
        btnNode->addChild(lbl, 3);

        return btnNode;
    };

    auto normalNode  = createBtnNode("CANCEL");
    auto pressedNode = createBtnNode("CANCEL");
    pressedNode->setScale(0.9f);

    auto cancelBtn = MenuItemSprite::create(normalNode, pressedNode, nullptr, [](Object* sender) {
        AudioEngine::play2d("audio/click.wav");
        NetworkManager::getInstance().onMessageReceived = nullptr;
        NetworkManager::getInstance().disconnect();
        Director::getInstance()->replaceScene(MainMenuScene::createScene());
    });

    cancelBtn->setPosition(width / 2.0f, 40.0f);

    auto menu = Menu::create(cancelBtn, nullptr);
    menu->setPosition(Vec2::ZERO);
    card->addChild(menu, 4);
}

void GameScene::hideMatchmakingUI()
{
    if (matchmakingOverlay)
    {
        matchmakingOverlay->removeFromParent();
        matchmakingOverlay = nullptr;
        matchmakingLabel   = nullptr;
    }
}

// void GameScene::createBoard()
// {
//     auto boardBackground =
//     DrawNode::create();

//     float boardWidth =
//         BoardManager::COLS * cellSize + 40;

//     float boardHeight =
//         BoardManager::ROWS * cellSize + 40;

//     Vec2 bottomLeft =
//         Vec2(
//             boardStartX - 20,
//             boardStartY - 20
//         );

//     Vec2 topRight =
//         Vec2(
//             bottomLeft.x + boardWidth,
//             bottomLeft.y + boardHeight
//         );

//     boardBackground->drawSolidRect(
//         bottomLeft,
//         topRight,
//         Color4F(0.1f, 0.2f, 0.9f, 1.0f)
//     );

//     boardLayer->addChild(boardBackground);
//     for (int row = 0; row < BoardManager::ROWS; row++)
//     {
//         for (int col = 0; col < BoardManager::COLS; col++)
//         {
//             auto cell = DrawNode::create();

//             cell->drawSolidCircle(
//                 Vec2::ZERO,
//                 40,
//                 0,
//                 50,
//                 Color4F(0.9f, 0.9f, 1.0f, 1.0f)
//             );

//             cell->setPosition(getCellPosition(row, col));

//             boardLayer->addChild(cell);
//         }
//     }
// }

void GameScene::createBoard()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();

    auto boardBack = Sprite::create("images/board_back.png");

    if (boardBack != nullptr)
    {
        boardBack->setPosition(visibleSize.width / 2, visibleSize.height / 2 - 10.75f);

        boardBack->setScale(0.9f);

        boardLayer->addChild(boardBack, 0);
    }
    else
    {
        AXLOG("BOARD BACK FAILED: images/board_back.png is missing");
    }

    auto boardFront = Sprite::create("images/board_front.png");

    if (boardFront != nullptr)
    {
        boardFront->setPosition(visibleSize.width / 2, visibleSize.height / 2 - 40);

        boardFront->setScale(0.9f);

        boardLayer->addChild(boardFront, 10);
    }
    else
    {
        AXLOG("BOARD FRONT FAILED: images/board_front.png is missing");
    }
}

void GameScene::createTurnIndicator()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();

    turnLabel = Label::createWithSystemFont("Player 1 Turn", "Arial", 36);

    turnLabel->setPosition(visibleSize.width / 2, visibleSize.height - 80);

    turnLabel->enableOutline(Color4B::BLACK, 2);

    this->addChild(turnLabel, 300);
}

void GameScene::updateTurnIndicator()
{
    if (turnManager.isGameOver())
    {
        return;
    }

    int currentPlayer = turnManager.getCurrentPlayer();

    if (currentMode == GameMode::PLAYER_VS_BOT && currentPlayer == 2)
    {
        turnLabel->setString("Bot Thinking...");
    }
    else
    {
        std::string text = "Player " + std::to_string(currentPlayer) + " Turn";

        turnLabel->setString(text);
    }
}

// Vec2 GameScene::getCellPosition(int row, int col)
// {
//     return Vec2(
//         boardStartX + col * cellSize,
//         boardStartY + (BoardManager::ROWS - 1 - row) * cellSize
//     );
// }

Vec2 GameScene::getCellPosition(int row, int col)
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 boardCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2 - 10.75f);

    // Unscaled spacing of the board is 93.0f. Since board is scaled by 0.9f,
    // the scaled spacing is 93.0f * 0.9f = 83.7f.
    // The columns and rows are perfectly centered relative to the board's center.
    float x_rel = (-279.0f + col * 93.0f) * 0.90f;
    float y_rel = (-232.5f + (BoardManager::ROWS - 1 - row) * 93.0f) * 0.90f;

    return Vec2(boardCenter.x + x_rel, boardCenter.y + y_rel);
}

void GameScene::setupTouchHandling()
{
    auto listener = EventListenerTouchOneByOne::create();

    listener->onTouchBegan = [=](Touch* touch, Event* event) {
        handleColumnTouch(touch->getLocation().x);

        return true;
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void GameScene::handleColumnTouch(float xPosition)
{

    if (isAnimating)
    {
        return;
    }

    if (turnManager.isGameOver())
    {
        return;
    }

    if (currentMode == GameMode::PLAYER_VS_BOT && turnManager.getCurrentPlayer() == 2)
    {
        return;
    }

    Size visibleSize   = Director::getInstance()->getVisibleSize();
    float boardCenterX = visibleSize.width / 2;
    float gridLeft     = boardCenterX - 292.95f;  // Center - (279 * 0.9 + 83.7 / 2)
    int col            = (xPosition - gridLeft) / 83.7f;

    if (col < 0 || col >= BoardManager::COLS)
    {
        return;
    }

    if (currentMode == GameMode::ONLINE_MULTIPLAYER)
    {
        if (!isOnlineGameStarted)
        {
            return;
        }
        if (turnManager.getCurrentPlayer() != onlinePlayerNumber)
        {
            AXLOG("Not our turn! Current: %d, We are: %d", turnManager.getCurrentPlayer(), onlinePlayerNumber);
            return;
        }
        if (!boardManager.isValidColumn(col) || boardManager.isColumnFull(col))
        {
            AXLOG("Column %d is full or invalid!", col);
            return;
        }

        isAnimating = true;

        std::string moveMessage =
            "{ \"type\": \"MAKE_MOVE\", "
            "\"column\": " +
            std::to_string(col) + "}";

        NetworkManager::getInstance().sendMessage(moveMessage);

        return;
    }

    int placedRow;
    int currentPlayer = turnManager.getCurrentPlayer();

    bool success = boardManager.placeToken(col, currentPlayer, placedRow);

    if (!success)
    {
        return;
    }

    dropToken(placedRow, col, currentPlayer);
}

void GameScene::dropToken(int row, int col, int player)
{
    // auto token = DrawNode::create();

    // Color4F color;

    // if (player == 1)
    // {
    //     color = Color4F::RED;
    // }
    // else
    // {
    //     color = Color4F::YELLOW;
    // }

    // token->drawSolidCircle(
    //     Vec2::ZERO,
    //     35,
    //     0,
    //     50,
    //     color
    // );
    // token->setScale(0.95f);

    // auto token =
    // Sprite::create(
    //     "images/disc.png"
    // );

    // auto token =
    // Sprite::create(
    //     "images/disc.png"
    // );

    // if (token == nullptr)
    // {
    //     AXLOG("DISC SPRITE FAILED TO LOAD");
    //     return;
    // }

    auto token = Sprite::create("images/disc.png");

    if (token == nullptr)
    {
        AXLOG("TOKEN FAILED");
        return;
    }

    if (player == 1)
    {
        token->setTextureRect(Rect(78, 0, 78, 78));
    }
    else
    {
        token->setTextureRect(Rect(0, 0, 78, 78));
    }

    token->setScale(0.90f);

    Vec2 finalPosition = getCellPosition(row, col);

    Vec2 startPosition = Vec2(finalPosition.x, finalPosition.y + 700);

    token->setPosition(startPosition);

    tokenLayer->addChild(token);

    tokenSprites[row][col] = token;

    // auto moveAction =
    //     MoveTo::create(0.35f, finalPosition);
    auto moveAction = EaseBounceOut::create(MoveTo::create(0.45f, finalPosition));

    ax::AudioEngine::play2d("audio/drop.wav");

    isAnimating = true;

    auto finishCallback = CallFunc::create([=]() {
        isAnimating = false;

        bool winner = boardManager.checkWinner(row, col, player);

        // if (winner)
        // {
        //     turnManager.setWinner(player);
        //     playWinnerGlow();

        //     showWinner(player);

        //     return;
        // }

        if (winner)
        {
            turnManager.setWinner(player);

            turnLabel->setString("");

            playWinnerGlow();

            showWinner(player);

            return;
        }

        bool draw = boardManager.isBoardFull();

        // if (draw)
        // {
        //     showWinner(0);

        //     return;
        // }

        if (draw)
        {
            turnLabel->setString("");

            showWinner(0);

            return;
        }

        turnManager.switchTurn();
        updateTurnIndicator();

        if (currentMode == GameMode::PLAYER_VS_BOT && turnManager.getCurrentPlayer() == 2)
        {
            auto delay = DelayTime::create(0.6f);

            auto botMove = CallFunc::create([=]() { performBotTurn(); });

            this->runAction(Sequence::create(delay, botMove, nullptr));
        }
    });

    auto sequence = Sequence::create(moveAction, finishCallback, nullptr);

    token->runAction(sequence);
}

void GameScene::setBotDifficulty(BotDifficulty difficulty)
{
    botDifficulty = difficulty;
}
void GameScene::performBotTurn()
{
    if (currentMode != GameMode::PLAYER_VS_BOT)
    {
        return;
    }

    if (turnManager.isGameOver())
    {
        return;
    }

    // Serialize board to 42-character string
    std::string boardStr = "";
    for (int r = 0; r < BoardManager::ROWS; r++)
    {
        for (int c = 0; c < BoardManager::COLS; c++)
        {
            boardStr += std::to_string(boardManager.getCell(r, c));
        }
    }

    std::string diffStr = "MEDIUM";
    if (botDifficulty == BotDifficulty::EASY)
    {
        diffStr = "EASY";
    }
    else if (botDifficulty == BotDifficulty::HARD)
    {
        diffStr = "HARD";
    }

    std::string message =
        "{\"type\":\"GET_BOT_MOVE\",\"content\":\"" + boardStr + "\",\"difficulty\":\"" + diffStr + "\"}";
    NetworkManager::getInstance().sendMessage(message);
}

void GameScene::executeBotMove(int botColumn)
{
    if (currentMode != GameMode::PLAYER_VS_BOT)
    {
        return;
    }

    if (turnManager.isGameOver())
    {
        return;
    }

    if (botColumn == -1)
    {
        return;
    }

    int placedRow;

    bool success = boardManager.placeToken(botColumn, 2, placedRow);

    if (!success)
    {
        return;
    }

    dropToken(placedRow, botColumn, 2);
}
void GameScene::createRestartButton()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();

    auto createBtnNode = [](const std::string& textStr, const Color3B& color) {
        float width  = 80.0f;
        float height = 80.0f;
        auto node    = ax::Node::create();
        node->setContentSize(ax::Size(width, height));
        node->setAnchorPoint(ax::Vec2(0.5f, 0.5f));

        // Outer white border
        auto outerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
        if (outerSprite)
        {
            outerSprite->setCapInsets(ax::Rect(40, 40, 120, 120));
            outerSprite->setContentSize(ax::Size(width, height));
            outerSprite->setPosition(width / 2.0f, height / 2.0f);
            outerSprite->setColor(ax::Color3B::WHITE);

            // Drop shadow effect
            auto shadow = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
            shadow->setCapInsets(ax::Rect(40, 40, 120, 120));
            shadow->setContentSize(ax::Size(width, height));
            shadow->setPosition(width / 2.0f, (height / 2.0f) - 6.0f);
            shadow->setColor(ax::Color3B(50, 50, 50));
            shadow->setOpacity(150);
            node->addChild(shadow);

            node->addChild(outerSprite);
        }

        // Inner fill
        float innerWidth  = width - 16.0f;  // 8px border on each side
        float innerHeight = height - 16.0f;
        auto innerSprite  = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
        if (innerSprite)
        {
            innerSprite->setCapInsets(ax::Rect(40, 40, 120, 120));
            innerSprite->setContentSize(ax::Size(innerWidth, innerHeight));
            innerSprite->setPosition(width / 2.0f, height / 2.0f);
            innerSprite->setColor(color);
            node->addChild(innerSprite);
        }

        auto label = ax::Label::createWithSystemFont(textStr, "Arial Black", 22);
        label->setTextColor(ax::Color4B::WHITE);
        label->enableOutline(ax::Color4B::BLACK, 2);
        label->setPosition(width / 2.0f, height / 2.0f);
        node->addChild(label);

        return node;
    };

    auto rstNormal  = createBtnNode("RST", ax::Color3B(0, 120, 255));
    auto rstPressed = createBtnNode("RST", ax::Color3B(0, 120, 255));
    rstPressed->setScale(0.9f);

    auto restartItem = MenuItemSprite::create(rstNormal, rstPressed, nullptr, [this](ax::Object* sender) {
        ax::AudioEngine::play2d("audio/click.wav");
        auto btn = static_cast<ax::Node*>(sender);
        if (!btn)
            return;
        auto scaleDown = ax::ScaleTo::create(0.1f, 0.85f);
        auto scaleUp   = ax::ScaleTo::create(0.1f, 1.0f);
        auto callF     = ax::CallFunc::create([this, sender]() { this->restartGame(sender); });
        btn->runAction(ax::Sequence::create(scaleDown, scaleUp, callF, nullptr));
    });

    restartItem->setPosition(80, visibleSize.height - 80);

    auto extNormal  = createBtnNode("EXT", ax::Color3B(220, 50, 50));
    auto extPressed = createBtnNode("EXT", ax::Color3B(220, 50, 50));
    extPressed->setScale(0.9f);

    auto exitItem = MenuItemSprite::create(extNormal, extPressed, nullptr, [](ax::Object* sender) {
        ax::AudioEngine::play2d("audio/click.wav");
        auto btn = static_cast<ax::Node*>(sender);
        if (!btn)
            return;
        auto scaleDown = ax::ScaleTo::create(0.1f, 0.85f);
        auto scaleUp   = ax::ScaleTo::create(0.1f, 1.0f);
        auto callF =
            ax::CallFunc::create([]() { Director::getInstance()->replaceScene(MainMenuScene::createScene()); });
        btn->runAction(ax::Sequence::create(scaleDown, scaleUp, callF, nullptr));
    });

    exitItem->setPosition(170, visibleSize.height - 80);

    // Single menu hosting both header buttons
    auto menu = Menu::create(restartItem, exitItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 200);
}

void GameScene::performLocalReset()
{
    boardManager.resetBoard();

    turnManager.reset();

    isAnimating = false;

    tokenLayer->removeAllChildren();

    for (int row = 0; row < BoardManager::ROWS; row++)
    {
        for (int col = 0; col < BoardManager::COLS; col++)
        {
            tokenSprites[row][col] = nullptr;
        }
    }

    if (resultOverlay != nullptr)
    {
        resultOverlay->removeFromParent();

        resultOverlay = nullptr;
    }

    turnLabel->setString("Player 1 Turn");
}

void GameScene::restartGame(ax::Object* sender)
{
    if (currentMode == GameMode::ONLINE_MULTIPLAYER)
    {
        if (opponentDisconnected)
        {
            opponentDisconnected = false;

            // Clear old WebSocket callbacks & close connection
            NetworkManager::getInstance().onMessageReceived = nullptr;
            NetworkManager::getInstance().disconnect();

            // Clear board state and remove win popups/overlays
            performLocalReset();

            // Re-start matchmaking connection
            setGameMode(GameMode::ONLINE_MULTIPLAYER);
            return;
        }

        std::string restartMsg = "{ \"type\": \"RESTART_REQUEST\" }";
        NetworkManager::getInstance().sendMessage(restartMsg);
        return;
    }

    performLocalReset();
}

void GameScene::showWinner(int player)
{
    Size visibleSize = Director::getInstance()->getVisibleSize();

    // 1. Create a dark backdrop overlay (z-order 250 to cover top-left buttons!)
    resultOverlay = LayerColor::create(Color4B(0, 0, 0, 180));

    this->addChild(resultOverlay, 250);

    std::string text;

    if (player == 1)
    {
        text = "PLAYER 1 WINS!";
    }
    else if (player == 2)
    {
        text = "PLAYER 2 WINS!";
    }
    else
    {
        text = "IT'S A DRAW!";
    }

    // Popup container (Rounded & Shadowed)
    auto popup = Node::create();
    popup->setPosition(visibleSize.width / 2, visibleSize.height / 2);
    resultOverlay->addChild(popup, 10);

    float popupW = 540.0f;
    float popupH = 290.0f;  // Taller to fit buttons beautifully!

    // 1. Shadow
    auto shadow = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
    if (shadow)
    {
        shadow->setCapInsets(Rect(40, 40, 120, 120));
        shadow->setContentSize(Size(popupW, popupH));
        shadow->setPosition(0.0f, -8.0f);
        shadow->setColor(Color3B(20, 20, 30));
        shadow->setOpacity(180);
        popup->addChild(shadow, 1);
    }

    // 2. White Border (Outer Sprite)
    auto outerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
    if (outerSprite)
    {
        outerSprite->setCapInsets(Rect(40, 40, 120, 120));
        outerSprite->setContentSize(Size(popupW, popupH));
        outerSprite->setPosition(0.0f, 0.0f);
        outerSprite->setColor(Color3B::WHITE);
        popup->addChild(outerSprite, 2);
    }

    // 3. Main Card Background (Inner Sprite)
    auto innerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
    if (innerSprite)
    {
        innerSprite->setCapInsets(Rect(40, 40, 120, 120));
        innerSprite->setContentSize(Size(popupW - 16.0f, popupH - 16.0f));
        innerSprite->setPosition(0.0f, 0.0f);
        innerSprite->setColor(Color3B(35, 35, 60));  // Premium dark indigo

        // Pulsing glow action
        innerSprite->runAction(
            RepeatForever::create(Sequence::create(FadeTo::create(0.8f, 220), FadeTo::create(0.8f, 255), nullptr)));

        popup->addChild(innerSprite, 3);
    }

    // 4. Winner Text (using our SuperJoyful font!)
    winnerLabel = Label::createWithTTF(text, "fonts/SuperJoyful.ttf", 54);

    winnerLabel->setTextColor(Color4B::YELLOW);
    winnerLabel->enableOutline(Color4B::BLACK, 3);
    winnerLabel->setPosition(0.0f, 40.0f);  // Shifted up to make space for buttons
    popup->addChild(winnerLabel, 4);

    // 5. Add Highlighted Action Buttons (Restart & Exit) directly inside the popup!
    auto createPopupBtnNode = [](const std::string& textStr, const Color3B& bgColor) {
        float btnW   = 160.0f;
        float btnH   = 50.0f;
        auto btnNode = Node::create();
        btnNode->setContentSize(Size(btnW, btnH));
        btnNode->setAnchorPoint(Vec2(0.5f, 0.5f));

        auto drawNode = DrawNode::create();

        // Helper lambda to draw rounded rect
        auto drawRoundedRect = [](DrawNode* dn, const Vec2& origin, const Size& sz, float r, const Color4F& col) {
            float w = sz.width;
            float h = sz.height;
            // Center horizontal block
            dn->drawSolidRect(origin + Vec2(r, 0), origin + Vec2(w - r, h), col);
            // Center vertical block
            dn->drawSolidRect(origin + Vec2(0, r), origin + Vec2(w, h - r), col);

            // Four corners
            dn->drawSolidCircle(origin + Vec2(r, r), r, 0, 30, col);
            dn->drawSolidCircle(origin + Vec2(w - r, r), r, 0, 30, col);
            dn->drawSolidCircle(origin + Vec2(r, h - r), r, 0, 30, col);
            dn->drawSolidCircle(origin + Vec2(w - r, h - r), r, 0, 30, col);
        };

        float radius = 10.0f;
        // 1. Drop shadow (dark gray-blue, shifted down by 4px)
        drawRoundedRect(drawNode, Vec2(0.0f, -4.0f), Size(btnW, btnH), radius, Color4F(0.05f, 0.05f, 0.1f, 0.4f));

        // 2. Outer white rounded rectangle
        drawRoundedRect(drawNode, Vec2::ZERO, Size(btnW, btnH), radius, Color4F::WHITE);

        // 3. Inner fill rounded rectangle (Blue/Red)
        float border = 4.0f;
        Color4F innerCol(bgColor.r / 255.0f, bgColor.g / 255.0f, bgColor.b / 255.0f, 1.0f);
        drawRoundedRect(drawNode, Vec2(border, border), Size(btnW - border * 2.0f, btnH - border * 2.0f), radius - 2.0f,
                        innerCol);

        btnNode->addChild(drawNode, 1);

        auto lbl = Label::createWithSystemFont(textStr, "Arial Black", 18);
        lbl->setTextColor(Color4B::WHITE);
        lbl->enableOutline(Color4B::BLACK, 2);
        lbl->setPosition(btnW / 2.0f, btnH / 2.0f);
        btnNode->addChild(lbl, 3);

        return btnNode;
    };

    auto rstNormal  = createPopupBtnNode("RESTART", Color3B(0, 120, 255));
    auto rstPressed = createPopupBtnNode("RESTART", Color3B(0, 120, 255));
    rstPressed->setScale(0.9f);

    auto restartItem = MenuItemSprite::create(rstNormal, rstPressed, nullptr, [this](Object* sender) {
        AudioEngine::play2d("audio/click.wav");
        auto btn = static_cast<Node*>(sender);
        if (!btn)
            return;
        auto scaleDown = ScaleTo::create(0.1f, 0.85f);
        auto scaleUp   = ScaleTo::create(0.1f, 1.0f);
        auto callF     = CallFunc::create([this, sender]() { this->restartGame(sender); });
        btn->runAction(Sequence::create(scaleDown, scaleUp, callF, nullptr));
    });

    auto extNormal  = createPopupBtnNode("EXIT", Color3B(220, 50, 50));
    auto extPressed = createPopupBtnNode("EXIT", Color3B(220, 50, 50));
    extPressed->setScale(0.9f);

    auto exitItem = MenuItemSprite::create(extNormal, extPressed, nullptr, [](Object* sender) {
        AudioEngine::play2d("audio/click.wav");
        auto btn = static_cast<Node*>(sender);
        if (!btn)
            return;
        auto scaleDown = ScaleTo::create(0.1f, 0.85f);
        auto scaleUp   = ScaleTo::create(0.1f, 1.0f);
        auto callF = CallFunc::create([]() { Director::getInstance()->replaceScene(MainMenuScene::createScene()); });
        btn->runAction(Sequence::create(scaleDown, scaleUp, callF, nullptr));
    });

    // Place the buttons in absolute screen coordinates relative to the screen center!
    // This makes the touch detection 100% robust and unaffected by local parent transformations/scaling!
    restartItem->setPosition(Vec2(visibleSize.width / 2.0f - 105.0f, visibleSize.height / 2.0f - 60.0f));
    exitItem->setPosition(Vec2(visibleSize.width / 2.0f + 105.0f, visibleSize.height / 2.0f - 60.0f));

    auto popupMenu = Menu::create(restartItem, exitItem, nullptr);
    popupMenu->setPosition(Vec2::ZERO);
    resultOverlay->addChild(popupMenu, 15);  // Add to resultOverlay (z-order 15) so it registers touch perfectly!

    // Initial scale is 0 for pop-in effect of the whole popup card
    popup->setScale(0.0f);
    auto popIn = EaseBounceOut::create(ScaleTo::create(0.8f, 1.0f));
    popup->runAction(popIn);

    // Bounce in the buttons perfectly synchronized with the card!
    popupMenu->setScale(0.0f);
    auto popMenuIn = EaseBounceOut::create(ScaleTo::create(0.8f, 1.0f));
    popupMenu->runAction(popMenuIn);

    // 6. Add Fireworks Particles (built-in, lightweight, no file downloads needed!)
    auto fireworksLeft = ParticleFireworks::create();
    if (fireworksLeft)
    {
        fireworksLeft->setPosition(visibleSize.width / 2 - 250, visibleSize.height / 2 + 100);
        resultOverlay->addChild(fireworksLeft, 5);
    }

    auto fireworksCenter = ParticleFireworks::create();
    if (fireworksCenter)
    {
        fireworksCenter->setPosition(visibleSize.width / 2, visibleSize.height / 2 + 100);
        resultOverlay->addChild(fireworksCenter, 5);
    }

    auto fireworksRight = ParticleFireworks::create();
    if (fireworksRight)
    {
        fireworksRight->setPosition(visibleSize.width / 2 + 250, visibleSize.height / 2 + 100);
        resultOverlay->addChild(fireworksRight, 5);
    }

    // 7. Camera Screen Shake
    this->runAction(Sequence::create(MoveBy::create(0.03f, Vec2(8, 0)), MoveBy::create(0.03f, Vec2(-16, 0)),
                                     MoveBy::create(0.03f, Vec2(8, 0)), nullptr));

    // Play the win sound
    ax::AudioEngine::play2d("audio/win.wav");
}

void GameScene::playWinnerGlow()
{
    const auto& winningCells = boardManager.getWinningCells();

    if (winningCells.empty())
    {
        return;
    }

    for (const auto& cell : winningCells)
    {
        int row = cell.first;
        int col = cell.second;

        if (row < 0 || row >= BoardManager::ROWS || col < 0 || col >= BoardManager::COLS)
        {
            continue;
        }

        auto token = tokenSprites[row][col];

        if (token == nullptr)
        {
            continue;
        }

        auto scaleUp = ScaleTo::create(0.4f, 1.2f);

        auto scaleDown = ScaleTo::create(0.4f, 1.0f);

        auto sequence = Sequence::create(scaleUp, scaleDown, nullptr);

        auto repeat = RepeatForever::create(sequence);

        token->runAction(repeat);
    }
}

void GameScene::createExitButton() {}