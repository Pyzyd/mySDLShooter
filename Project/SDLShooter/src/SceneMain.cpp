#include "SceneMain.h"
#include "Game.h"
#include "SceneTitle.h"
#include "SceneEnd.h"

#include <SDL_image.h>
#include <SDL_ttf.h>
#include <random>

SceneMain::SceneMain() : Scene()
{
}

SceneMain::~SceneMain()
{

}

void SceneMain::update(float deltaTime)
{
    keyboardControl(deltaTime);
    // 更新玩家子弹
    updatePlayerProjectiles(deltaTime);
    // 更新敌机子弹
    updateEnemyProjectiles(deltaTime);
    // 生成敌机
    spawnEnemy();
    updateEnemies(deltaTime);
    updatePlayer(deltaTime);
    // 生成石头
    spawnStone();
    updateStones(deltaTime);
    updateExplosions(deltaTime);
    updateItems(deltaTime);

    if (isDead){
        changeSceneDelay(deltaTime, 3.0f);
    }
}

void SceneMain::render()
{
    // 渲染玩家子弹
    renderPlayerProjectiles();
    // 渲染敌机子弹
    renderEnemyProjectiles();
    // 渲染玩家飞机
    if (!isDead){
        SDL_Rect playerRect = { static_cast<int>(player.position.x), 
                            static_cast<int>(player.position.y),
                            player.width,
                            player.height};
        SDL_RenderCopy(game.getRenderer(), player.texture, NULL, &playerRect);
    }
    // 渲染石头
    renderStones();
    // 渲染敌机
    renderEnemies();
    // 渲染补给
    renderItems();

    // 渲染爆炸
    renderExplosions();
    
    // 渲染血条和字体
    renderUI();
}

void SceneMain::handleEvent(SDL_Event *event)
{
    if (event->type == SDL_KEYDOWN){
        if (event->key.keysym.scancode == SDL_SCANCODE_ESCAPE){
            auto sceneTitle = new SceneTitle();
            game.changeScene(sceneTitle);
        }
    }
}

void SceneMain::init()
{
    // 读取并播放背景音乐
    bgm = Mix_LoadMUS(LOOP_MUSIC);
    if (bgm == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load music: %s", Mix_GetError());
    }
    Mix_PlayMusic(bgm, -1);

    // 读取uiHealth
    uiHealth = IMG_LoadTexture(game.getRenderer(), UI_HEALTH_FILE);

    // 读取uiShield
    uiShield = IMG_LoadTexture(game.getRenderer(), UI_SHIELD_FILE);

    // 载入字体
    scoreFont = TTF_OpenFont(SMALL_FONT_FILE, 24);

    // 读取音效资源
    sounds[PLAYER_SHOOT] = Mix_LoadWAV(SoundFiles[PLAYER_SHOOT].c_str());
    sounds[ENEMY_SHOOT] = Mix_LoadWAV(SoundFiles[ENEMY_SHOOT].c_str());
    sounds[PLAYER_EXPLODE] = Mix_LoadWAV(SoundFiles[PLAYER_EXPLODE].c_str());
    sounds[ENEMY_EXPLODE] = Mix_LoadWAV(SoundFiles[ENEMY_EXPLODE].c_str());
    sounds[HIT] = Mix_LoadWAV(SoundFiles[HIT].c_str());
    sounds[ITEM_GET] = Mix_LoadWAV(SoundFiles[ITEM_GET].c_str());
    if (sounds[PLAYER_SHOOT] == nullptr || sounds[ENEMY_SHOOT] == nullptr || sounds[PLAYER_EXPLODE] == nullptr || sounds[ENEMY_EXPLODE] == nullptr || sounds[HIT] == nullptr || sounds[ITEM_GET] == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load sound: %s", Mix_GetError());
    }

    // 初始化随机数生成器
    std::random_device rd;
    gen = std::mt19937(rd());
    dis = std::uniform_real_distribution<float>(0, 1);

    // 初始化玩家飞机
    player.texture = IMG_LoadTexture(game.getRenderer(), PLAYER_FILE);
    SDL_QueryTexture(player.texture, NULL, NULL, &player.width, &player.height);
    player.width /= 5;
    player.height /= 5;
    player.position.x = game.getWindowWidth() / 2 - player.width / 2;
    player.position.y = game.getWindowHeight() - player.height;
    
    // 初始化玩家子弹模版
    for (auto &f : PlayerBulletFiles){
        ProjectilePlayer templat;
        templat.texture = IMG_LoadTexture(game.getRenderer(), f.c_str());
        SDL_QueryTexture(templat.texture, NULL, NULL, &templat.width, &templat.height);
        templat.width /= 4;
        templat.height /= 4;
        projectilePlayerTemplates.push_back(templat);
    }

    // 初始化敌机模版
    for (auto &f : EnemyFiles){
        Enemy templat;
        templat.texture = IMG_LoadTexture(game.getRenderer(), f.c_str());
        SDL_QueryTexture(templat.texture, NULL, NULL, &templat.width, &templat.height);
        templat.width /= 4;
        templat.height /= 4;
        enemyTemplates.push_back(templat);
    }

    // 初始化敌机子弹
    for (auto &f : EnemyBulletFiles){
        ProjectileEnemy templat;
        templat.texture = IMG_LoadTexture(game.getRenderer(), f.c_str());
        SDL_QueryTexture(templat.texture, NULL, NULL, &templat.width, &templat.height);
        templat.width /= 2;
        templat.height /= 2;
        projectileEnemyTemplates.push_back(templat);
    }

    // 初始化石头
    for (auto &f : StoneFiles){
        Stone templat;
        templat.texture = IMG_LoadTexture(game.getRenderer(), f.c_str());
        SDL_QueryTexture(templat.texture, NULL, NULL, &templat.width, &templat.height);
        templat.width /= 4;
        templat.height /= 4;
        stoneTemplates.push_back(templat);
    }

    // 初始化爆炸
    explosionTemplate.texture = IMG_LoadTexture(game.getRenderer(), EXPLOSION_FILE);
    SDL_QueryTexture(explosionTemplate.texture, NULL, NULL, &explosionTemplate.width, &explosionTemplate.height);
    explosionTemplate.totalFrame = explosionTemplate.width / explosionTemplate.height;
    explosionTemplate.height *= 2;
    explosionTemplate.width = explosionTemplate.height;

    // 初始化生命补给
    itemLifeTemplate.texture = IMG_LoadTexture(game.getRenderer(), ItemFiles[ItemType::Life].c_str());
    SDL_QueryTexture(itemLifeTemplate.texture, NULL, NULL, &itemLifeTemplate.width, &itemLifeTemplate.height);
    itemLifeTemplate.width /= 4;
    itemLifeTemplate.height /= 4;

    // 初始化防御补给
    itemShieldTemplate.texture = IMG_LoadTexture(game.getRenderer(), ItemFiles[ItemType::Shield].c_str());
    SDL_QueryTexture(itemShieldTemplate.texture, NULL, NULL, &itemShieldTemplate.width, &itemShieldTemplate.height);
    itemShieldTemplate.width /= 4;
    itemShieldTemplate.height /= 4;
    itemShieldTemplate.type = ItemType::Shield;
}

void SceneMain::clean()
{
    // 清理容器
    // 清理音效
    for (auto &sound : sounds){
        if (sound.second != nullptr){
            Mix_FreeChunk(sound.second);
        }
    }
    sounds.clear();

    // 清理玩家子弹
    for (auto &projectile : projectilesPlayer){
        if (projectile != nullptr){
            delete projectile;
        }
    }
    projectilesPlayer.clear();
    // 清理敌机
    for (auto &enemy : enemies){
        if (enemy != nullptr){
            delete enemy;
        }
    }
    enemies.clear();
    // 清理敌机子弹
    for (auto &projectile : projectilesEnemy){
        if (projectile != nullptr){
            delete projectile;
        }
    }
    projectilesEnemy.clear();
    // 清理爆炸
    for (auto &explosion : explosions){
        if (explosion != nullptr){
            delete explosion;
        }
    }
    explosions.clear();
    // 清理补给
    for (auto &item : items){
        if (item != nullptr){
            delete item;
        }
    }
    items.clear();

    // 清理纹理
    if (uiHealth != nullptr){
        SDL_DestroyTexture(uiHealth);
    }
    // 清理字体
    if (scoreFont != nullptr){
        TTF_CloseFont(scoreFont);
    }

    // 清理玩家飞机
    if (player.texture != nullptr){
        SDL_DestroyTexture(player.texture);
    }
    // 清理子弹模版
    for (auto &templat : projectilePlayerTemplates){
        if (templat.texture != nullptr){
            SDL_DestroyTexture(templat.texture);
        }
    }
    projectilePlayerTemplates.clear();
    // 清理敌机模版
    for (auto &templat : enemyTemplates){
        if (templat.texture != nullptr){
            SDL_DestroyTexture(templat.texture);
        }
    }
    // 清理敌机子弹模版
    for (auto &templat : projectileEnemyTemplates){
        if (templat.texture != nullptr){
            SDL_DestroyTexture(templat.texture);
        }
    }
    // 清理爆炸模版
    if (explosionTemplate.texture != nullptr){
        SDL_DestroyTexture(explosionTemplate.texture);
    }
    // 清理生命补给模版
    if (itemLifeTemplate.texture != nullptr){
        SDL_DestroyTexture(itemLifeTemplate.texture);
    }
    
    // 清理音乐资源
    if (bgm != nullptr){
        Mix_HaltMusic();
        Mix_FreeMusic(bgm);
    }
}



void SceneMain::renderPlayerProjectiles()
{
    for (auto projectile : projectilesPlayer){
        SDL_Rect projectileRect = { static_cast<int>(projectile->position.x), 
                                    static_cast<int>(projectile->position.y),
                                    projectile->width,
                                    projectile->height};
        SDL_RenderCopy(game.getRenderer(), projectile->texture, NULL, &projectileRect);
    }
}

void SceneMain::renderEnemyProjectiles()
{
    for (auto projectile : projectilesEnemy){
        SDL_Rect projectileRect = { static_cast<int>(projectile->position.x), 
                                    static_cast<int>(projectile->position.y),
                                    projectile->width,
                                    projectile->height};
        SDL_RenderCopy(game.getRenderer(), projectile->texture, NULL, &projectileRect);
        float angle = atan2(projectile->direction.y, projectile->direction.x) * 180 / M_PI - 90;
        SDL_RenderCopyEx(game.getRenderer(), projectile->texture, NULL, &projectileRect, angle, NULL, SDL_FLIP_NONE);
    }
}

void SceneMain::renderEnemies()
{
    for (auto enemy : enemies){
        SDL_Rect enemyRect = { static_cast<int>(enemy->position.x), 
                                static_cast<int>(enemy->position.y),
                                enemy->width,
                                enemy->height};
        SDL_RenderCopy(game.getRenderer(), enemy->texture, NULL, &enemyRect);
    }
}

void SceneMain::renderStones()
{
    for (auto stone : stones){
        SDL_Rect stoneRect = { static_cast<int>(stone->position.x), 
                                static_cast<int>(stone->position.y),
                                stone->width,
                                stone->height};
        SDL_RenderCopy(game.getRenderer(), stone->texture, NULL, &stoneRect);
    }
}

void SceneMain::renderExplosions()
{
    for (auto explosion : explosions){
        SDL_Rect src = { static_cast<int>(explosion->currentFrame * explosion->width),
                        0,
                        explosion->width / 2,
                        explosion->height / 2};
        SDL_Rect dst = { static_cast<int>(explosion->position.x),
                        static_cast<int>(explosion->position.y),
                        explosion->width,
                        explosion->height};
        SDL_RenderCopy(game.getRenderer(), explosion->texture, &src, &dst);
    }
}

void SceneMain::renderItems()
{
    for (auto item : items){
        SDL_Rect itemRect = { 
            static_cast<int>(item->position.x),
            static_cast<int>(item->position.y),
            item->width,
            item->height
        };
        SDL_RenderCopy(game.getRenderer(), item->texture, nullptr, &itemRect);
    }
}

void SceneMain::renderUI()
{
    // 绘制血条
    int x = 10;
    int y = 10;
    int size = 32;
    int offset = 40;
    SDL_SetTextureColorMod(uiHealth, 100, 100, 100); // 设置纹理颜色浓淡 100/255
    for (int i = 0; i < player.maxHealth; i++){
        SDL_Rect dst = { x + i * offset, y, size, size };
        SDL_RenderCopy(game.getRenderer(), uiHealth, nullptr, &dst);
    }
    SDL_SetTextureColorMod(uiHealth, 255, 255, 255); // 设置纹理颜色浓淡 255/255
    for (int i = 0; i < player.currentHealth; i++){
        SDL_Rect dst = { x + i * offset, y, size, size };
        SDL_RenderCopy(game.getRenderer(), uiHealth, nullptr, &dst);
    }
    SDL_SetTextureColorMod(uiShield, 255, 255, 0);
    for (int i = player.maxHealth; i < player.maxHealth + player.currentShield; i++){
        SDL_Rect dst = { x + i * offset, y, size, size };
        SDL_RenderCopy(game.getRenderer(), uiShield, nullptr, &dst);
    }
    SDL_SetTextureColorMod(uiShield, 255, 255, 255);

    // 绘制护盾
    if (player.currentShield > 0){
        SDL_Rect dst = {
            static_cast<int>(player.position.x),
            static_cast<int>(player.position.y - player.height),
            player.width,
            player.height
        };
        SDL_RenderCopy(game.getRenderer(), uiShield, nullptr, &dst);
    }

    // 绘制分数
    auto text = "SCORE: " + std::to_string(score);
    SDL_Color color = { 255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderUTF8_Blended(scoreFont, text.c_str(), color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
    SDL_Rect dst = { game.getWindowWidth() - surface->w - 10, 10, surface->w, surface->h };
    SDL_RenderCopy(game.getRenderer(), texture, nullptr, &dst);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}


void SceneMain::updatePlayerProjectiles(float deltaTime)
{
    int margin = 32;
    for (auto it = projectilesPlayer.begin(); it != projectilesPlayer.end();){
        auto projectile = *it;
        projectile->position.y -= deltaTime * projectile->speed;
        if (projectile->position.y + margin < 0){
            delete projectile;
            it = projectilesPlayer.erase(it);
            
        } else {
            bool hit = false;
            SDL_Rect projectileRect = { static_cast<int>(projectile->position.x),
                                    static_cast<int>(projectile->position.y),
                                    projectile->width,
                                    projectile->height};
            for (auto enemy : enemies){
                SDL_Rect enemyRect = { static_cast<int>(enemy->position.x),
                                    static_cast<int>(enemy->position.y),
                                    enemy->width,
                                    enemy->height};
                if (SDL_HasIntersection(&projectileRect, &enemyRect)){
                    enemy->currentHealth -= projectile->damage;
                    delete projectile;
                    it = projectilesPlayer.erase(it);
                    hit = true;
                    Mix_PlayChannel(-1, sounds[HIT], 0);
                    break;
                }
            }
            if (!hit){
                it++;
            }
        }
    }
}

void SceneMain::updateEnemies(float deltaTime)
{
    auto currentTime = SDL_GetTicks();
    for (auto it = enemies.begin(); it != enemies.end();){
        auto enemy = *it;
        enemy->position.y += deltaTime * enemy->speed;
        if (enemy->position.y > game.getWindowHeight()){
            delete enemy;
            it = enemies.erase(it);
        }else if (isDead){
            it++;
        } else {
            if (currentTime - enemy->lastShootTime > enemy->coolDown){
                shootEnemy(enemy);
                enemy->lastShootTime = currentTime;
            }
            if (enemy->currentHealth <= 0){
                enemyExplode(enemy);
                it = enemies.erase(it);
            }else{
                ++it;
            }
        }
    }
}

void SceneMain::updatePlayer(float)
{
    if (isDead) return;
    if (player.currentHealth <= 0){
        isDead = true;
        auto currentTime = SDL_GetTicks();
        auto explosion = new Explosion(explosionTemplate);
        explosion->position.x = player.position.x + player.width / 2 - explosion->width / 2;
        explosion->position.y = player.position.y + player.height / 2 - explosion->height / 2;
        explosion->startTime = currentTime;
        explosions.push_back(explosion);
        Mix_PlayChannel(-1, sounds[PLAYER_EXPLODE], 0);
        game.setFinalScore(score);
        return;
    }
    SDL_Rect playerRect = { static_cast<int>(player.position.x),
                            static_cast<int>(player.position.y),
                            player.width,
                            player.height};
    for (auto enemy : enemies){
        SDL_Rect enemyRect = { static_cast<int>(enemy->position.x),
                                static_cast<int>(enemy->position.y),
                                enemy->width,
                                enemy->height};
        if (SDL_HasIntersection(&playerRect, &enemyRect)){
            if (player.currentShield > 0){
                player.currentShield -= 1;
            }else{
                player.currentHealth -= 1;
            }
            enemy->currentHealth = 0;
        }
    }
    for (auto it = stones.begin(); it != stones.end();){
        auto stone = *it;
        SDL_Rect stoneRect = { static_cast<int>(stone->position.x),
                                static_cast<int>(stone->position.y),
                                stone->width,
                                stone->height};
        if (SDL_HasIntersection(&playerRect, &stoneRect)){
            if (player.currentShield > 0){
                player.currentShield -= 1;
            }else{
                player.currentHealth -= 1;
            }
            delete stone;
            it = stones.erase(it);
        }else{
            ++it;
        }
    }
}

void SceneMain::updateEnemyProjectiles(float deltaTime)
{
    auto margin = 32;
    for (auto it = projectilesEnemy.begin(); it != projectilesEnemy.end();){
        auto projectile = *it;
        projectile->position.x += deltaTime * projectile->speed * projectile->direction.x;
        projectile->position.y += deltaTime * projectile->speed * projectile->direction.y;
        if (projectile->position.y > game.getWindowHeight() + margin ||
            projectile->position.y < - margin ||
            projectile->position.x < - margin ||
            projectile->position.x > game.getWindowWidth() + margin){
            delete projectile;
            it = projectilesEnemy.erase(it);
        } else {
            SDL_Rect projectileRect = { static_cast<int>(projectile->position.x),
                                    static_cast<int>(projectile->position.y),
                                    projectile->width,
                                    projectile->height};
            SDL_Rect playerRect = { static_cast<int>(player.position.x),
                                    static_cast<int>(player.position.y),
                                    player.width,
                                    player.height};
            if (!isDead && SDL_HasIntersection(&projectileRect, &playerRect)){
                if (player.currentShield > 0){
                    player.currentShield -= projectile->damage;
                }else{
                    player.currentHealth -= projectile->damage;
                }
                delete projectile;
                it = projectilesEnemy.erase(it);
                Mix_PlayChannel(-1, sounds[HIT], 0);
            }else{
                ++it;
            }
        }
    }
}

void SceneMain::updateStones(float deltaTime)
{
    for (auto it = stones.begin(); it != stones.end();){
        auto stone = *it;
        stone->position.y += deltaTime * stone->speed;
        if (stone->position.y > game.getWindowHeight()){
            delete stone;
            it = stones.erase(it);
        }else{
            SDL_Rect stoneRect = { static_cast<int>(stone->position.x),
                                    static_cast<int>(stone->position.y),
                                    stone->width,
                                    stone->height};
            for (auto enemy : enemies){
                SDL_Rect enemyRect = { static_cast<int>(enemy->position.x),
                                        static_cast<int>(enemy->position.y),
                                        enemy->width,
                                        enemy->height};
                if (SDL_HasIntersection(&stoneRect, &enemyRect)){
                    enemy->currentHealth -= stone->damage;
                }
            }
            ++it;
        }
    }

}

void SceneMain::updateExplosions(float deltaTime)
{
    auto currentTime = SDL_GetTicks();
    for (auto it = explosions.begin(); it != explosions.end();){
        auto explosion = *it;
        explosion->currentFrame = explosion->FPS * (currentTime - explosion->startTime) / 1000;
        if (explosion->currentFrame >= explosion->totalFrame){
            delete explosion;
            it = explosions.erase(it);
        }else{
            ++it;
        }
    }
}

void SceneMain::updateItems(float deltaTime)
{
    for (auto it = items.begin(); it != items.end();){
        auto item = *it;
        item->position.x += deltaTime * item->speed * item->direction.x;
        item->position.y += deltaTime * item->speed * item->direction.y;
        // 处理边缘反弹
        if (item->bounceCount > 0){
            if (item->position.x < 0 || item->position.x + item->width > game.getWindowWidth()){
                item->direction.x *= -1;
                item->bounceCount--;
            }
            if (item->position.y < 0 || item->position.y + item->height > game.getWindowHeight()){
                item->direction.y *= -1;
                item->bounceCount--;
            }
        }
        if (item->position.x > game.getWindowWidth() || item->position.x + item->width < 0 ||
            item->position.y > game.getWindowHeight() || item->position.y + item->height < 0){
            delete item;
            it = items.erase(it);
        }else if (!isDead){
            SDL_Rect itemRect = { static_cast<int>(item->position.x),
                                    static_cast<int>(item->position.y),
                                    item->width,
                                    item->height};
            SDL_Rect playerRect = { static_cast<int>(player.position.x),
                                    static_cast<int>(player.position.y),
                                    player.width,
                                    player.height};
            if (SDL_HasIntersection(&itemRect, &playerRect)){
                playerGetItem(item);
                delete item;
                it = items.erase(it);
            }else{
                ++it;
            }
        }else{
            ++it;
        }
    }
}

void SceneMain::changeSceneDelay(float deltaTime, float delay)
{
    timerEnd += deltaTime;
    if (timerEnd > delay){
        auto sceneEnd = new SceneEnd();
        game.changeScene(sceneEnd);
    }
}

void SceneMain::keyboardControl(float deltaTime)
{
    if (isDead) return;
    auto keyboardState = SDL_GetKeyboardState(NULL);
    if (keyboardState[SDL_SCANCODE_W]){
        player.position.y -= deltaTime * player.speed;
    }
    if (keyboardState[SDL_SCANCODE_S]){
        player.position.y += deltaTime * player.speed;
    }
    if (keyboardState[SDL_SCANCODE_A]){
        player.position.x -= deltaTime * player.speed;
    }
    if (keyboardState[SDL_SCANCODE_D]){
        player.position.x += deltaTime * player.speed;
    }
    if (player.position.x < 0){
        player.position.x = 0;
    }
    if (player.position.x > game.getWindowWidth() - player.width){
        player.position.x = game.getWindowWidth() - player.width;
    }
    if (player.position.y < 0){
        player.position.y = 0;
    }
    if (player.position.y > game.getWindowHeight() - player.height){
        player.position.y = game.getWindowHeight() - player.height;
    }

    // 发射子弹
    if (keyboardState[SDL_SCANCODE_J]){
        auto currentTime = SDL_GetTicks();
        if (currentTime - player.lastShootTime > player.coolDown){
            shootPlayer();
            player.lastShootTime = currentTime;
        }
    }
}

void SceneMain::shootPlayer()
{
    auto projectile = new ProjectilePlayer(projectilePlayerTemplates[0]);
    projectile->position.x = player.position.x + player.width / 2 - projectile->width / 2;
    projectile->position.y = player.position.y;
    projectilesPlayer.push_back(projectile);
    Mix_PlayChannel(0, sounds[PLAYER_SHOOT], 0);
}

void SceneMain::spawnEnemy()
{
    if (dis(gen) > 1 / 60.0f){
        return;
    }
    if (enemies.size() >= ENEMY_MAX){
        return;
    }
    int index = floor(dis(gen) * enemyTemplates.size());
    auto enemy = new Enemy(enemyTemplates[index]);
    enemy->position.x = dis(gen) * (game.getWindowWidth() - enemy->width);
    enemy->position.y = - enemy->height;
    enemies.push_back(enemy);
}

void SceneMain::spawnStone()
{
    if (dis(gen) > 2 / 3.0f){
        return;
    }
    if (stones.size() >= STONE_MAX){
        return;
    }
    int index = floor(dis(gen) * stoneTemplates.size());
    auto stone = new Stone(stoneTemplates[index]);
    stone->position.x = dis(gen) * (game.getWindowWidth() - stone->width);
    stone->position.y = - stone->height;
    stones.push_back(stone);

}

SDL_FPoint SceneMain::getDirection(Enemy *enemy)
{
    auto x = player.position.x + player.width / 2 - (enemy->position.x + enemy->width / 2);
    auto y = player.position.y + player.height / 2 - (enemy->position.y + enemy->height / 2);
    auto length = sqrt(x * x + y * y);
    x /= length;
    y /= length;
    return SDL_FPoint{ x, y };
}

void SceneMain::shootEnemy(Enemy* enemy)
{
    int index = std::find_if(enemyTemplates.begin(), enemyTemplates.end(), [enemy](auto &e){return e.texture == enemy->texture;}) - enemyTemplates.begin();
    auto projectile = new ProjectileEnemy(projectileEnemyTemplates[index]);
    projectile->position.x = enemy->position.x + enemy->width / 2 - projectile->width / 2;
    projectile->position.y = enemy->position.y + enemy->height / 2 - projectile->height / 2;
    projectile->direction = getDirection(enemy);
    projectilesEnemy.push_back(projectile);
    Mix_PlayChannel(-1, sounds[ENEMY_SHOOT], 0);
}

void SceneMain::enemyExplode(Enemy *enemy)
{
    auto currentTime = SDL_GetTicks();
    auto explosion = new Explosion(explosionTemplate);
    explosion->position.x = enemy->position.x + enemy->width / 2 - explosion->width / 2;
    explosion->position.y = enemy->position.y + enemy->height / 2 - explosion->height / 2;
    explosion->startTime = currentTime;
    explosions.push_back(explosion);
    Mix_PlayChannel(-1, sounds[ENEMY_EXPLODE], 0);
    if (dis(gen) < 0.5f){
        dropItem(enemy);
    }
    score += ENEMY_SCORE;
    delete enemy;
}

void SceneMain::dropItem(Enemy *enemy)
{
    Item* item;
    float r = dis(gen);
    if (r > 0.5f){
        item = new Item(itemLifeTemplate);
    }else{
        item = new Item(itemShieldTemplate);
    }
    if (items.size() >= ITEM_MAX){
        return;
    }
    item->position.x = enemy->position.x + enemy->width / 2 - item->width / 2;
    item->position.y = enemy->position.y + enemy->height / 2 - item->height / 2;
    float angle = dis(gen) * 2 * M_PI;
    item->direction.x = cos(angle);
    item->direction.y = sin(angle);
    items.push_back(item);
}

void SceneMain::playerGetItem(Item *item)
{
    score += ITEM_SCORE;
    if (item->type == ItemType::Life){
        player.currentHealth += 1;
        if (player.currentHealth > player.maxHealth){
            player.currentHealth = player.maxHealth;
        }
    }else if (item->type == ItemType::Shield){
        player.currentShield += 1;
        if (player.currentShield > player.maxShield){
            player.currentShield = player.maxShield;
        }
    }
    Mix_PlayChannel(-1, sounds[ITEM_GET], 0);
}
