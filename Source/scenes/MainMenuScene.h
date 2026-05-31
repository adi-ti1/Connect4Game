#ifndef MAIN_MENU_SCENE_H
#define MAIN_MENU_SCENE_H

#include "axmol.h"

class MainMenuScene : public ax::Scene
{
public:
    static ax::Scene* createScene();

    virtual bool init();

    CREATE_FUNC(MainMenuScene);

private:
    void createTitle();

    void createMenuButtons();

    void showBotDifficultyMenu();

    ax::MenuItemSprite* createSquareButton(const std::string& text, const std::function<void(ax::Object*)>& callback, float size);
};

#endif