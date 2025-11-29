#ifndef OBJECT_H
#define OBJECT_H

#include <SDL.h>
#include <vector>
#include <map>
#include <string>

// 游戏设置
#define ENEMY_SCORE 10
#define ITEM_SCORE 5
#define ENEMY_MAX 5
#define STONE_MAX 3
#define ITEM_MAX 5

// 背景相关
#define NEAR_STAR_BG_FILE "assets/image/Stars-A.png"
#define FAR_STAR_BG_FILE  "assets/image/Stars-B.png"

// 字体相关
#define SMALL_FONT_FILE "assets/font/VonwaonBitmap-12px.ttf"
#define LARGE_FONT_FILE "assets/font/VonwaonBitmap-16px.ttf"


// 音乐相关
#define LOOP_MUSIC "assets/music/03_Racing_Through_Asteroids_Loop.ogg"

// 主要对象相关
#define PLAYER_FILE "assets/image/SpaceShip.png"
#define EXPLOSION_FILE "assets/effect/explosion.png"

// UI相关
#define UI_HEALTH_FILE "assets/image/Health UI Black.png"
#define UI_SHIELD_FILE "assets/image/shield.png"

// 音效相关
#define PLAYER_SHOOT "player_shoot"
#define ENEMY_SHOOT "enemy_shoot"
#define ENEMY_EXPLODE "enemy_explode"
#define PLAYER_EXPLODE "player_explode"
#define HIT "hit"
#define ITEM_GET "item_get"



enum class ItemType{
    Life,
    Shield,
    Time
};



struct Player{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0;
    int speed = 400;
    int maxHealth = 4;
    int currentHealth = maxHealth;
    int maxShield = 3;
    int currentShield = 0;
    Uint32 coolDown = 200;
    Uint32 lastShootTime = 0;
};

struct Enemy{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0;
    int speed = 150;
    int currentHealth = 2;
    Uint32 coolDown = 2000;
    Uint32 lastShootTime = 0;
};

struct ProjectilePlayer{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0;
    int speed = 600;
    int damage = 1;
};

struct ProjectileEnemy{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    SDL_FPoint direction = {0, 0};
    int width = 0;
    int height = 0;
    int speed = 400;
    int damage = 1;
};

struct Explosion{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0;
    int currentFrame = 0;
    int totalFrame = 0;
    Uint32 startTime = 0;
    Uint32 FPS = 10;
};

struct Item{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    SDL_FPoint direction = {0, 0};
    int width = 0;
    int height = 0;
    int speed = 200;
    int bounceCount = 3;
    ItemType type = ItemType::Life;
};

struct Background{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    float offset = 0;
    int width = 0;
    int height = 0;
    int speed = 30;
};

struct Stone{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int damage = 1;
    int width = 0;
    int height = 0;
    int speed = 100;
};

extern std::map<std::string, std::string> SoundFiles;
extern const std::vector<std::string> PlayerBulletFiles;
extern const std::vector<std::string> EnemyFiles;
extern const std::vector<std::string> EnemyBulletFiles;
extern std::map<ItemType, std::string> ItemFiles;
extern const std::vector<std::string> StoneFiles;

#endif // OBJECT_H
