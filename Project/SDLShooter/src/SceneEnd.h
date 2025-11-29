#ifndef SCENEEND_H
#define SCENEEND_H

#include "Scene.h"
#include <string>
#include <SDL_mixer.h>

#define END_MUSIC "assets/music/06_Battle_in_Space_Intro.ogg"

class SceneEnd : public Scene{
public:
    virtual void init() override;
    virtual void update(float deltaTime) override;
    virtual void render() override;
    virtual void clean() override;
    virtual void handleEvent(SDL_Event* event) override;
private:
    bool isTyping = true;
    std::string name = "";
    float blinkTime = 1.0f;
    Mix_Music* bgm;

    void renderPhase1();
    void renderPhase2();
    void removeLastUTF8Char(std::string& str);
};

#endif // SCENEEND_H