#include "Game.h"
#include "SceneMain.h"
#include "SceneTitle.h"
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <fstream>

Game::Game()
{
}

Game::~Game()
{
    quit();
}

Game &Game::getInstance()
{
    static Game instance;
    return instance;
}

void Game::run()
{
    while (isRunning){
        auto frameStart = SDL_GetTicks();

        SDL_Event event;
        handleEvent(&event);

        update(deltaTime);

        render();
        auto frameEnd = SDL_GetTicks();
        auto diff = frameEnd - frameStart;
        if (diff < frameTime){
            // 如果时间差小于帧时间，则等待剩余时间
            SDL_Delay(frameTime - diff);
            deltaTime = frameTime / 1000.0f; // 计算帧时间差
        }else{
            deltaTime = diff / 1000.0f; // 计算帧时间差
        }
    }
}

void Game::init()
{
    frameTime = 1000 / FPS;
    // SDL 初始化
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_Init Error: %s\n", SDL_GetError());
        isRunning = false;
    }
    // 创建窗口
    window = SDL_CreateWindow("Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_SHOWN);
    if (window == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_CreateWindow Error: %s\n", SDL_GetError());
        isRunning = false;
    }
    // 创建渲染器
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_CreateRenderer Error: %s\n", SDL_GetError());
        isRunning = false;
    }

    // 设置逻辑分辨率
    SDL_RenderSetLogicalSize(renderer, windowWidth, windowHeight);

    // 初始化SDL_image
    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"IMG_Init Error: %s\n", IMG_GetError());
        isRunning = false;
    }

    // 初始化SDL_mixer
    if (Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) != (MIX_INIT_MP3 | MIX_INIT_OGG)){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Mix_Init Error: %s\n", Mix_GetError());
        isRunning = false;
    }

    // 打开音频设备
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Mix_OpenAudio Error: %s\n", Mix_GetError());
        isRunning = false;
    }
    // 设置音效channel数量
    Mix_AllocateChannels(32);

    // 设置音乐音量
    Mix_VolumeMusic(MIX_MAX_VOLUME / 2);
    Mix_Volume(-1, MIX_MAX_VOLUME / 4);

    // 初始化SDL_ttf
    if (TTF_Init() != 0){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"TTF_Init Error: %s\n", TTF_GetError());
        isRunning = false;
    }

    // 初始化背景卷轴
    nearStars.texture = IMG_LoadTexture(renderer, NEAR_STAR_BG_FILE);
    if (nearStars.texture == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"IMG_LoadTexture Error: %s\n", IMG_GetError());
        isRunning = false;
    }
    SDL_QueryTexture(nearStars.texture, NULL, NULL, &nearStars.width, &nearStars.height);   
    nearStars.height /= 2;
    nearStars.width /= 2;

    farStars.texture = IMG_LoadTexture(renderer, FAR_STAR_BG_FILE);
    if (farStars.texture == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"IMG_LoadTexture Error: %s\n", IMG_GetError());
        isRunning = false;
    }
    SDL_QueryTexture(farStars.texture, NULL, NULL, &farStars.width, &farStars.height);
    farStars.height /= 2;
    farStars.width /= 2;
    farStars.speed = 20;  // 远处的星星移动速度较慢

    // 载入字体
    titleFont = TTF_OpenFont(LARGE_FONT_FILE, 64);
    textFont = TTF_OpenFont(LARGE_FONT_FILE, 32);
    if (titleFont == nullptr || textFont == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"TTF_OpenFont Error: %s\n", TTF_GetError());
        isRunning = false;
    }
    // 载入数据
    loadData();
    // 初始化场景
    currentScene = new SceneTitle();
    if (currentScene == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SceneMain Error: %s\n", SDL_GetError());
        isRunning = false;
    }
    currentScene->init();
}

void Game::clean()
{
    if (currentScene != nullptr){
        currentScene->clean();
        delete currentScene;
    }
    // 清理背景卷轴
    if (nearStars.texture != nullptr){
        SDL_DestroyTexture(nearStars.texture);
    }
    if (farStars.texture != nullptr){
        SDL_DestroyTexture(farStars.texture);
    }

    // 清理SDL_image
    IMG_Quit();

    // 清理SDL_mixer
    Mix_CloseAudio();
    Mix_Quit();

    // 清理SDL_ttf
    TTF_Quit();

    // 清理窗口和渲染器
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
}

void Game::changeScene(Scene *scene)
{
    if (currentScene != nullptr)
    {
        currentScene->clean();
        delete currentScene;
    }
    currentScene = scene;
    currentScene->init();
}

void Game::handleEvent(SDL_Event *event)
{
    while (SDL_PollEvent(event)){
        if (event->type == SDL_QUIT){
            isRunning = false;
        }
        if (event->type == SDL_KEYDOWN){
            if (event->key.keysym.scancode == SDL_SCANCODE_F4){
                isFullScreen = !isFullScreen;
                if (!isFullScreen){
                    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                }else{
                    SDL_SetWindowFullscreen(window, 0);
                }
            }
            if (event->key.keysym.scancode == SDL_SCANCODE_F8){
                isRunning = false;
            }
        }
        currentScene->handleEvent(event);
    }
}

void Game::update(float deltaTime)
{
    backgroundUpdate(deltaTime);
    currentScene->update(deltaTime);
}

void Game::render()
{
    // 清屏
    SDL_RenderClear(renderer);
    // 渲染星空背景
    renderBackground();
    // 渲染当前场景
    currentScene->render();
    // 更新屏幕
    SDL_RenderPresent(renderer);
}

void Game::quit()
{
    saveData();
    clean();
}

SDL_Point Game::renderTextCentered(std::string text, float posY, bool isTitle)
{
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surface;
    if (isTitle){
        surface = TTF_RenderUTF8_Solid(titleFont, text.c_str(), color);
    }else{
        surface = TTF_RenderUTF8_Solid(textFont, text.c_str(), color);
    }
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = {
        getWindowWidth() / 2 - surface->w / 2,
        static_cast<int>((getWindowHeight() - surface->h) * posY),
        surface->w,
        surface->h
    };
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
    return {rect.x + rect.w, rect.y};
}

void Game::renderTextPos(std::string text, int posX, int posY, bool isLeft)
{
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderUTF8_Solid(textFont, text.c_str(), color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect;
    if (isLeft){
        rect = {posX, posY, surface->w, surface->h};
    }else{
        rect = {getWindowWidth() - surface->w - posX, posY, surface->w, surface->h};
    }
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void Game::backgroundUpdate(float deltaTime)
{
    nearStars.offset += nearStars.speed * deltaTime;
    if (nearStars.offset >= 0)
    {
        nearStars.offset -= nearStars.height;
    }

    farStars.offset += farStars.speed * deltaTime;
    if (farStars.offset >= 0){
        farStars.offset -= farStars.height;
    }
}

void Game::renderBackground()
{
    // 渲染远处的星星
    for (int posY = static_cast<int>(farStars.offset); posY < getWindowHeight(); posY += farStars.height){
        for (int posX = 0; posX < getWindowWidth(); posX += farStars.width){
            SDL_Rect ds = {posX, posY, farStars.width, farStars.height};
            SDL_RenderCopy(renderer, farStars.texture, NULL, &ds);
        }
    }
    // 渲染近处的星星
    for (int posY = static_cast<int>(nearStars.offset); posY < getWindowHeight(); posY += nearStars.height)
    {
        for (int posX = 0; posX < getWindowWidth(); posX += nearStars.width)
        {
            SDL_Rect dstRect = {posX, posY, nearStars.width, nearStars.height};
            SDL_RenderCopy(renderer, nearStars.texture, nullptr, &dstRect);
        }   
    }
}

void Game::saveData()
{
    // TODO: 保存数据
    std::ofstream file(SAVE_FILE);
    if (!file.is_open()){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to open save file");
        return;
    }
    for (const auto &entry : leaderBoard)
    {
        file << entry.first << " " << entry.second << std::endl;
    }
    file.close();
}

void Game::loadData()
{
    std::ifstream file(SAVE_FILE);
    if (!file.is_open()){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to open save file");
        return;
    }
    leaderBoard.clear();
    int score;
    std::string name;
    while (file >> score >> name){
        leaderBoard.insert({score, name});
    }
}

void Game::insertLeaderBoard(int score, std::string name)
{
    leaderBoard.insert({score, name});
    if (leaderBoard.size() > 8){
        leaderBoard.erase(--leaderBoard.end());
    }
}
