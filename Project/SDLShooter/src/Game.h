#ifndef GAME_H
#define GAME_H

#include "Scene.h"
#include "Object.h"
#include "SDL_ttf.h"

#include <string>
#include <map>

#define SAVE_FILE "assets/save.dat"

class Game{
public:
    static Game& getInstance();
    void run();
    void init();
    void clean();
    void changeScene(Scene* scene);

    void handleEvent(SDL_Event* event);
    void update(float deltaTime);
    void render();
    void quit();

    // 渲染工具函数
    SDL_Point renderTextCentered(std::string text, float posY, bool isTitle);
    void renderTextPos(std::string text, int posX, int posY, bool isLeft=true);

    // setters
    void setFinalScore(int score) { finalScore = score; }

    // getters
    SDL_Window* getWindow() { return window; }
    SDL_Renderer* getRenderer() { return renderer; }
    int getWindowWidth() const { return windowWidth; }
    int getWindowHeight() const { return windowHeight; }
    int getFinalScore() const { return finalScore; }
    std::multimap<int, std::string, std::greater<int>>& getLeaderBoard() { return leaderBoard; }
    void insertLeaderBoard(int score, std::string name);
private:
    Game();
    Game(const Game& other) = delete;
    Game& operator=(const Game& other) = delete;
    ~Game();

    TTF_Font* titleFont;
    TTF_Font* textFont;

    bool isRunning = true;
    bool isFullScreen = false;
    Scene* currentScene = nullptr;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int windowWidth = 600;
    int windowHeight = 800;
    int FPS = 60;
    Uint32 frameTime;
    float deltaTime;
    int finalScore = 0;

    Background nearStars;  // 近处的星星
    Background farStars;   // 远处的星星

    std::multimap<int, std::string, std::greater<int>> leaderBoard;

    void backgroundUpdate(float deltaTime);
    void renderBackground();
    void saveData();
    void loadData();
};


#endif // GAME_H