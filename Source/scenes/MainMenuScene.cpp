// #include "MainMenuScene.h"
// #include "GameScene.h"
// #include "../game/GameMode.h"

// using namespace ax;

// Scene* MainMenuScene::createScene()
// {
//     return MainMenuScene::create();
// }

// bool MainMenuScene::init()
// {
//     if (!Scene::init())
//     {
//         return false;
//     }

//     createTitle();

//     createMenuButtons();

//     return true;
// }

// void MainMenuScene::createTitle()
// {
//     Size visibleSize =
//         Director::getInstance()->getVisibleSize();

//     auto title =
//         Label::createWithSystemFont(
//             "CONNECT 4",
//             "Arial",
//             64
//         );

//     title->setPosition(
//         visibleSize.width / 2,
//         visibleSize.height - 200
//     );

//     this->addChild(title);
// }

// void MainMenuScene::createMenuButtons()
// {
//     Size visibleSize =
//         Director::getInstance()->getVisibleSize();

//     auto pvpLabel =
//         Label::createWithSystemFont(
//             "Player vs Player",
//             "Arial",
//             36
//         );

//     auto pvpButton =
//         MenuItemLabel::create(
//             pvpLabel,
//             [](Object* sender)
//             {
//                 auto scene =
//                     GameScene::create();

//                 scene->setGameMode(
//                     GameMode::PLAYER_VS_PLAYER
//                 );

//                 Director::getInstance()
//                     ->replaceScene(scene);
//             }
//         );

//     pvpButton->setPosition(
//         visibleSize.width / 2,
//         visibleSize.height / 2 + 50
//     );

//     auto botLabel =
//         Label::createWithSystemFont(
//             "Player vs Bot",
//             "Arial",
//             36
//         );

//     auto botButton =
//         MenuItemLabel::create(
//             botLabel,
//             [](Object* sender)
//             {
//                 auto scene =
//                     GameScene::create();

//                 scene->setGameMode(
//                     GameMode::PLAYER_VS_BOT
//                 );

//                 Director::getInstance()
//                     ->replaceScene(scene);
//             }
//         );

//     botButton->setPosition(
//         visibleSize.width / 2,
//         visibleSize.height / 2 - 50
//     );

//     auto menu =
//         Menu::create(
//             pvpButton,
//             botButton,
//             nullptr
//         );

//     menu->setPosition(Vec2::ZERO);

//     this->addChild(menu);
// }

#include "MainMenuScene.h"
#include "GameScene.h"
#include "../game/GameMode.h"
#include "../networking/NetworkManager.h"
#include "audio/AudioEngine.h"


using namespace ax;

Scene* MainMenuScene::createScene()
{
    return MainMenuScene::create();
}

bool MainMenuScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    Size visibleSize =
        Director::getInstance()->getVisibleSize();

    ax::AudioEngine::preload("audio/click.wav");
    ax::AudioEngine::preload("audio/drop.wav");
    ax::AudioEngine::preload("audio/win.wav");

    // Background
    // auto background =
    //     LayerColor::create(
    //         Color4B(25, 35, 120, 255)
    //     );

    // this->addChild(background);


    auto background =
    Sprite::create(
        "images/bg_main.jpg"
    );

    if (background != nullptr)
    {
        background->setPosition(
            visibleSize.width / 2,
            visibleSize.height / 2
        );

        background->setScaleX(
            visibleSize.width /
            background->getContentSize().width
        );

        background->setScaleY(
            visibleSize.height /
            background->getContentSize().height
        );

        this->addChild(background);
    }
    else
    {
        AXLOG("Failed to load background image: images/bg_selection.jpg");
    }

    createTitle();

    createMenuButtons();

    return true;
}

void MainMenuScene::createTitle()
{
    Size visibleSize =
        Director::getInstance()->getVisibleSize();

    auto title =
        Label::createWithTTF(
            "Connect4 Game",
            "fonts/SuperJoyful.ttf",
            100
        );

    title->setPosition(
        visibleSize.width / 2,
        visibleSize.height - 120
    );

    title->setTextColor(
        Color4B::YELLOW
    );

    title->enableOutline(
        Color4B::BLACK,
        3
    );

    this->addChild(title);

    // Subtitle
    // auto subtitle =
    //     Label::createWithSystemFont(
    //         "Classic Strategy Game",
    //         "Arial",
    //         28
    //     );

    // subtitle->setPosition(
    //     visibleSize.width / 2,
    //     visibleSize.height - 250
    // );

    // subtitle->setTextColor(
    //     Color4B::WHITE
    // );

    // this->addChild(subtitle);
}

#include "ui/CocosGUI.h"

ax::MenuItemSprite* MainMenuScene::createSquareButton(const std::string& textStr, const std::function<void(ax::Object*)>& callback, float size)
{
    auto createNode = [size](const std::string& text) {
        auto node = ax::Node::create();
        node->setContentSize(ax::Size(size, size));
        node->setAnchorPoint(ax::Vec2(0.5f, 0.5f));

        // Outer white border
        auto outerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
        if (outerSprite) {
            outerSprite->setCapInsets(ax::Rect(40, 40, 120, 120));
            outerSprite->setContentSize(ax::Size(size, size));
            outerSprite->setPosition(size / 2.0f, size / 2.0f);
            outerSprite->setColor(ax::Color3B::WHITE);
            
            // Drop shadow effect by adding a slightly offset darker layer behind
            auto shadow = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
            shadow->setCapInsets(ax::Rect(40, 40, 120, 120));
            shadow->setContentSize(ax::Size(size, size));
            shadow->setPosition(size / 2.0f, (size / 2.0f) - 6.0f);
            shadow->setColor(ax::Color3B(50, 50, 50));
            shadow->setOpacity(150);
            node->addChild(shadow);
            
            node->addChild(outerSprite);
        }

        // Inner blue fill
        float innerSize = size - 24.0f; // 12px border on each side
        auto innerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
        if (innerSprite) {
            innerSprite->setCapInsets(ax::Rect(40, 40, 120, 120));
            innerSprite->setContentSize(ax::Size(innerSize, innerSize));
            innerSprite->setPosition(size / 2.0f, size / 2.0f);
            innerSprite->setColor(ax::Color3B(0, 120, 255)); // Vibrant blue
            node->addChild(innerSprite);
        }

        auto label = ax::Label::createWithSystemFont(text, "Arial Black", size * 0.16f);
        label->setTextColor(ax::Color4B::WHITE);
        label->enableOutline(ax::Color4B::BLACK, 2);
        label->setPosition(size / 2.0f, size / 2.0f);
        label->setDimensions(innerSize - 20, 0); // Wrap text
        label->setAlignment(ax::TextHAlignment::CENTER);
        node->addChild(label);

        return node;
    };

    auto normalNode = createNode(textStr);
    auto pressedNode = createNode(textStr);
    
    // Scale down for pressed state
    pressedNode->setScale(0.92f);

    return ax::MenuItemSprite::create(normalNode, pressedNode, nullptr, [callback](ax::Object* sender) {
        ax::AudioEngine::play2d("audio/click.wav");
        auto btn = static_cast<ax::Node*>(sender);
        if (!btn) return;
        auto scaleDown = ax::ScaleTo::create(0.1f, 0.85f);
        auto scaleUp = ax::ScaleTo::create(0.1f, 1.0f);
        auto callF = ax::CallFunc::create([callback, sender]() {
            if (callback) callback(sender);
        });
        btn->runAction(ax::Sequence::create(scaleDown, scaleUp, callF, nullptr));
    });
}

void MainMenuScene::createMenuButtons()
{
    Size visibleSize =
        Director::getInstance()->getVisibleSize();

    float centerX = visibleSize.width / 2;
    float centerY = visibleSize.height / 2 - 40;
    float buttonSize = 220.0f;
    float gap = 260.0f;

    auto pvpButton =
        createSquareButton(
            "PLAYER VS\nPLAYER",
            [](Object* sender)
            {
                auto scene =
                    GameScene::create();

                scene->setGameMode(
                    GameMode::PLAYER_VS_PLAYER
                );

                Director::getInstance()
                    ->replaceScene(
                        TransitionFade::create(
                            0.4f,
                            scene
                        )
                    );
            }, buttonSize
        );

    pvpButton->setPosition(centerX - gap, centerY);

    auto botButton =
        createSquareButton(
            "PLAYER VS\nBOT",
            [this](Object* sender)
            {
                this->showBotDifficultyMenu();
            }, buttonSize
        );

    botButton->setPosition(centerX, centerY);

    auto onlineButton =
        createSquareButton(
            "ONLINE\nMULTI\nPLAYER",
            [](Object* sender)
            {
                auto scene =
                    GameScene::create();

                scene->setGameMode(
                    GameMode::ONLINE_MULTIPLAYER
                );

                Director::getInstance()
                    ->replaceScene(scene);
            }, buttonSize
        );

    onlineButton->setPosition(centerX + gap, centerY);





    // Menu
    auto menu =
        Menu::create(
            pvpButton,
            botButton,
            onlineButton,
            nullptr
        );

    menu->setPosition(Vec2::ZERO);

    this->addChild(menu);

    // Footer text
    auto footer =
        Label::createWithSystemFont(
            "Powered by Axmol",
            "Arial",
            20
        );

    footer->setPosition(
        visibleSize.width / 2,
        40
    );

    footer->setOpacity(120);

    this->addChild(footer);
}

void MainMenuScene::showBotDifficultyMenu()
{
    Size visibleSize =
        Director::getInstance()
            ->getVisibleSize();

    // Dark overlay
    auto overlay =
        LayerColor::create(
            Color4B(
                0,
                0,
                0,
                180
            )
        );

    this->addChild(
        overlay,
        500
    );

    // Popup background (Rounded & Shadowed)
    auto popup = Node::create();
    popup->setPosition(
        visibleSize.width/2,
        visibleSize.height/2
    );
    overlay->addChild(popup, 501);

    float popupW = 440.0f;
    float popupH = 360.0f;

    // 1. Shadow
    auto shadow = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
    if (shadow) {
        shadow->setCapInsets(Rect(40, 40, 120, 120));
        shadow->setContentSize(Size(popupW, popupH));
        shadow->setPosition(0.0f, -8.0f);
        shadow->setColor(Color3B(20, 20, 30));
        shadow->setOpacity(180);
        popup->addChild(shadow, 1);
    }

    // 2. White Border (Outer Sprite)
    auto outerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
    if (outerSprite) {
        outerSprite->setCapInsets(Rect(40, 40, 120, 120));
        outerSprite->setContentSize(Size(popupW, popupH));
        outerSprite->setPosition(0.0f, 0.0f);
        outerSprite->setColor(Color3B::WHITE);
        popup->addChild(outerSprite, 2);
    }

    // 3. Main Card Background (Inner Sprite)
    auto innerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
    if (innerSprite) {
        innerSprite->setCapInsets(Rect(40, 40, 120, 120));
        innerSprite->setContentSize(Size(popupW - 16.0f, popupH - 16.0f));
        innerSprite->setPosition(0.0f, 0.0f);
        innerSprite->setColor(Color3B(35, 35, 60)); // Premium dark indigo
        popup->addChild(innerSprite, 3);
    }

    auto title =
        Label::createWithSystemFont(
            "Select Difficulty",
            "Arial Black",
            40
        );

    title->setPosition(
        0,
        110
    );

    title->setTextColor(
        Color4B::WHITE
    );

    title->enableOutline(
        Color4B::BLACK,
        2
    );

    popup->addChild(
        title,
        4
    );

    auto createDifficultyButton =
    [this,overlay,visibleSize]
    (
        std::string text,
        BotDifficulty difficulty,
        float x,
        float y
    )
    {
        auto createBtnNode = [](const std::string& textStr) {
            float width = 120.0f;
            float height = 120.0f;
            auto node = ax::Node::create();
            node->setContentSize(ax::Size(width, height));
            node->setAnchorPoint(ax::Vec2(0.5f, 0.5f));

            auto outerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
            if (outerSprite) {
                outerSprite->setCapInsets(ax::Rect(40, 40, 120, 120));
                outerSprite->setContentSize(ax::Size(width, height));
                outerSprite->setPosition(width / 2.0f, height / 2.0f);
                outerSprite->setColor(ax::Color3B::WHITE);
                
                auto shadow = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
                shadow->setCapInsets(ax::Rect(40, 40, 120, 120));
                shadow->setContentSize(ax::Size(width, height));
                shadow->setPosition(width / 2.0f, (height / 2.0f) - 6.0f);
                shadow->setColor(ax::Color3B(50, 50, 50));
                shadow->setOpacity(150);
                node->addChild(shadow);
                
                node->addChild(outerSprite);
            }

            float innerWidth = width - 16.0f;
            float innerHeight = height - 16.0f;
            auto innerSprite = ax::ui::Scale9Sprite::create("images/bg_rounded.png");
            if (innerSprite) {
                innerSprite->setCapInsets(ax::Rect(40, 40, 120, 120));
                innerSprite->setContentSize(ax::Size(innerWidth, innerHeight));
                innerSprite->setPosition(width / 2.0f, height / 2.0f);
                innerSprite->setColor(ax::Color3B(0, 120, 255));
                node->addChild(innerSprite);
            }

            auto label = ax::Label::createWithSystemFont(textStr, "Arial Black", 24);
            label->setTextColor(ax::Color4B::WHITE);
            label->enableBold();
            label->enableOutline(ax::Color4B::BLACK, 2);
            label->setPosition(width / 2.0f, height / 2.0f);
            node->addChild(label);
            
            return node;
        };

        auto normalNode = createBtnNode(text);
        auto pressedNode = createBtnNode(text);
        pressedNode->setScale(0.95f);

        auto button =
            MenuItemSprite::create(
                normalNode,
                pressedNode,
                nullptr,
                [difficulty,overlay]
                (Object* sender)
        {
            ax::AudioEngine::play2d("audio/click.wav");
            auto btn = static_cast<ax::Node*>(sender);
            if (!btn) return;
            auto scaleDown = ax::ScaleTo::create(0.1f, 0.85f);
            auto scaleUp = ax::ScaleTo::create(0.1f, 1.0f);
            auto callF = ax::CallFunc::create([difficulty]() {
                auto scene = GameScene::create();
                scene->setGameMode(GameMode::PLAYER_VS_BOT);
                scene->setBotDifficulty(difficulty);
                Director::getInstance()->replaceScene(scene);
            });
            btn->runAction(ax::Sequence::create(scaleDown, scaleUp, callF, nullptr));
        });

        button->setPosition(
            x,
            y
        );

        return button;
    };

    auto easy =
        createDifficultyButton(
            "EASY",
            BotDifficulty::EASY,
            -140,
            -20
        );

    auto medium =
        createDifficultyButton(
            "MEDIUM",
            BotDifficulty::MEDIUM,
            0,
            -20
        );

    auto hard =
        createDifficultyButton(
            "HARD",
            BotDifficulty::HARD,
            140,
            -20
        );

    auto menu =
        Menu::create(
            easy,
            medium,
            hard,
            nullptr
        );

    menu->setPosition(
        Vec2::ZERO
    );

    popup->addChild(
        menu,
        4
    );

    popup->setScale(0);

    popup->runAction(
        EaseBackOut::create(
            ScaleTo::create(
                0.25f,
                1
            )
        )
    );
}