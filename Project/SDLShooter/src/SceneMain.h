#ifndef SCENE_MAIN_H
#define SCENE_MAIN_H

#include "Scene.h"
#include "Object.h"

#include <list>
#include <random>
#include <string>
#include <map>
#include <vector>
#include <SDL.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>


class SceneMain : public Scene {
public:
    SceneMain();
    ~SceneMain();

    void update(float deltaTime) override;
    void render() override;
    void handleEvent(SDL_Event* event) override;
    void init() override;
    void clean() override;

private:
    Player player;
    Mix_Music* bgm;
    SDL_Texture* uiHealth;
    SDL_Texture* uiShield;
    TTF_Font* scoreFont;
    int score = 0;
    float timerEnd = 0.0f;

    bool isDead = false;
    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
    // 创建模板
    std::vector<Enemy> enemyTemplates;
    std::vector<ProjectilePlayer> projectilePlayerTemplates;
    std::vector<ProjectileEnemy> projectileEnemyTemplates;
    std::vector<Stone> stoneTemplates;
    Explosion explosionTemplate;
    Item itemLifeTemplate;
    Item itemShieldTemplate;
    // 创建容器
    std::list<Enemy*> enemies;
    std::list<ProjectilePlayer*> projectilesPlayer;
    std::list<ProjectileEnemy*> projectilesEnemy;
    std::list<Stone*> stones;
    std::list<Explosion*> explosions;
    std::list<Item*> items;
    std::map<std::string, Mix_Chunk*> sounds;

    // 渲染相关
    void renderPlayerProjectiles();
    void renderEnemyProjectiles();
    void renderEnemies();
    void renderStones();
    void renderExplosions();
    void renderItems();
    void renderUI();
    // 更新相关
    void updatePlayerProjectiles(float deltaTime);
    void updateEnemies(float deltaTime);
    void updatePlayer(float deltaTime);
    void updateEnemyProjectiles(float deltaTime);
    void updateStones(float deltaTime);
    void updateExplosions(float deltaTime);
    void updateItems(float deltaTime);
    void changeSceneDelay(float deltaTime, float delay);
    // 其他
    void keyboardControl(float deltaTime);
    void shootPlayer();
    void spawnEnemy();
    void spawnStone();
    SDL_FPoint getDirection(Enemy* enemy);
    void shootEnemy(Enemy* enemy);
    void enemyExplode(Enemy* enemy);
    void dropItem(Enemy* enemy);
    void playerGetItem(Item* item);
    
};

#endif // SCENE_MAIN_H