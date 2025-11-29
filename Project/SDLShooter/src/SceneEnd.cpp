#include "SceneEnd.h"
#include "Game.h"
#include "SceneMain.h"


void SceneEnd::init()
{
    bgm = Mix_LoadMUS(END_MUSIC);
    if (bgm == nullptr){
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "SDL", "Failed to load music: %s", SDL_GetError());
    }
    
    Mix_PlayMusic(bgm, -1);

    if (!SDL_IsTextInputActive()){
        SDL_StartTextInput();
        if (!SDL_IsTextInputActive()){
            SDL_LogError(SDL_LOG_PRIORITY_ERROR, "SDL", "Failed to start text input: %s", SDL_GetError());
        }
    }
}

void SceneEnd::update(float deltaTime)
{
    blinkTime -= deltaTime;
    if (blinkTime < 0){
        blinkTime += 1.0f;
    }
}

void SceneEnd::render()
{
    if (isTyping){
        renderPhase1();
    }else{
        renderPhase2();
    }
}

void SceneEnd::clean()
{
    if (bgm != nullptr){
        Mix_HaltMusic();
        Mix_FreeMusic(bgm);
        bgm = nullptr;
    }
}

void SceneEnd::handleEvent(SDL_Event *event)
{
    if (isTyping){
        if (event->type == SDL_TEXTINPUT){
            name += event->text.text;
        }
        if (event->type == SDL_KEYDOWN){
            if (event->key.keysym.scancode == SDL_SCANCODE_RETURN){
                isTyping = false;
                SDL_StopTextInput();
                if (name == ""){
                    name = "无名氏";
                }
                game.insertLeaderBoard(game.getFinalScore(), name);
            }
            if (event->key.keysym.scancode == SDL_SCANCODE_BACKSPACE){
                removeLastUTF8Char(name);
            }
        }
    }else{
        if (event->type == SDL_KEYDOWN){
            if (event->key.keysym.scancode == SDL_SCANCODE_J){
                auto sceneMain = new SceneMain();
                game.changeScene(sceneMain);
            }
            if (event->key.keysym.scancode == SDL_SCANCODE_ESCAPE){
                game.quit();
            }
        }
    }
}

void SceneEnd::renderPhase1()
{
    int score = game.getFinalScore();
    std::string scoreText = "你的得分是：" + std::to_string(score);
    std::string gameOver = "Game Over";
    std::string instrutionText = "请输入你的名字，按回车键确认：";
    game.renderTextCentered(scoreText, 0.4, false);
    game.renderTextCentered(gameOver, 0.2, true);
    game.renderTextCentered(instrutionText, 0.6, false);

    if (name != ""){
        if (name.length() > 6){
            name = name.substr(0, 6);
        }
        SDL_Point p =  game.renderTextCentered(name, 0.8, false);
        if (blinkTime < 0.5){
            game.renderTextPos("_", p.x, p.y);
        }
    }else{
        if (blinkTime < 0.5){
            game.renderTextCentered("_", 0.8, false);
        }
    }
}

void SceneEnd::renderPhase2()
{
    game.renderTextCentered("得分排行榜", 0.1, true);
    float posY = 0.2 * game.getWindowHeight();
    int index = 1;
    for (auto item : game.getLeaderBoard()){
        std::string score = std::to_string(item.first);
        std::string name = std::to_string(index) + "." + item.second;
        game.renderTextPos(name, 100, posY);
        game.renderTextPos(score, 100, posY, false);
        posY += 50;
        index++;
    }
    if (blinkTime < 0.5){
        game.renderTextCentered("按J键重新开始", 0.8, false);
    }
    game.renderTextCentered("按ESC键退出", 0.9, false);
}

void SceneEnd::removeLastUTF8Char(std::string &str)
{
    if (str.empty()) return;
    if ((str.back() & 0b10000000) == 0b10000000){
        while ((str.back() & 0b11000000) != 0b11000000){
            str.pop_back();
        }
    }
    str.pop_back();
}
