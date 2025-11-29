#include "Object.h"

std::map<std::string, std::string> SoundFiles{
    {PLAYER_SHOOT, "assets/sound/laser_shoot4.wav"},
    {ENEMY_SHOOT, "assets/sound/xs_laser.wav"},
    {ENEMY_EXPLODE, "assets/sound/explosion1.wav"},
    {PLAYER_EXPLODE, "assets/sound/explosion3.wav"},
    {HIT, "assets/sound/eff11.wav"},
    {ITEM_GET, "assets/sound/eff5.wav"}
};

const std::vector<std::string> PlayerBulletFiles ={
    // "assets/image/bullet.png",
    "assets/image/laser-1.png",
    "assets/image/laser-2.png",
    "assets/image/laser-3.png"
};

const std::vector<std::string> EnemyFiles ={
    "assets/image/insect-1.png",
    "assets/image/insect-2.png"
};

const std::vector<std::string> EnemyBulletFiles ={
    "assets/image/bullet-1.png",
    "assets/image/bullet-2.png"
};

std::map<ItemType, std::string> ItemFiles{
    {ItemType::Life, "assets/image/bonus_life.png"},
    {ItemType::Shield, "assets/image/bonus_shield.png"},
    {ItemType::Time, "assets/image/bonus_time.png"}
};

const std::vector<std::string> StoneFiles{
    "assets/image/small-A.png",
    "assets/image/small-B.png",
    "assets/image/medium-A.png",
    "assets/image/medium-B.png",
    "assets/image/large-A.png",
    "assets/image/large-B.png"
};
