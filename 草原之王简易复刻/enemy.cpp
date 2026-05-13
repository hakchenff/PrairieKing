#include "game.h"
// 敌人中弹闪白计时器
float enemyHitFlash[200] = { 0.0f };
int spawned = 0;

struct EnemyDeathAnim
{
    bool playing;
    int frame;
};
EnemyDeathAnim deathAnims[200] = { 0 };

int GetAliveEnemyCount()
{
    int count = 0;
    for (int i = 0; i < maxEnemies; i++)
        if (enemies[i].alive || deathAnims[i].playing) count++;
    return count;
}

void GoNextLevelOrWave()
{
    // 升级期间直接拦截，彻底不执行
    if (inUpgrade) return;

    int nextLv = currentLevel;
    int nextWv = currentWave;
    if (nextLv == 1) {
        if (nextWv < 4) nextWv++;
        else { nextLv = 2; nextWv = 1; }
    } else if (nextLv == 2) {
        if (nextWv < 4) nextWv++;
        else { nextLv = 3; nextWv = 1; }
    } else if (nextLv == 3) {
        if (nextWv < 5) nextWv++;
        else { gameWin = true; return; }
    }

    int stage = nextLv * 10 + nextWv;
    bool needUpgrade = (stage == 14 || stage == 22 || stage == 24 || stage == 32 || stage == 34);

    if (needUpgrade) {
        // 只开升级，绝对不跳关
        inUpgrade = true;
        waitUpgrade = true;
        upgradeSelect = 0;
    }
else
{
    // 不升级 → 打开确认界面，等待按Enter
    waitConfirmNextLevel = true;
}
}

int GetEnemyCountForCurrentWave()
{
    int base = 8 + currentWave * 2;
    if (currentLevel == 2) base += 4;
    if (currentLevel == 3) base += 8;
    return base * 3;
}

bool GetSafeSpawnPos(float& x, float& y, bool ignoreWall)
{
    float W = (float)GAME_AREA_W;
    float H = (float)GAME_AREA_H;

    // 如果是无视墙体的敌人（type3/5）
    if (ignoreWall)
    {
        // 随机选一条边：0=上 1=下 2=左 3=右
        int side = GetRandomValue(0, 3);
        float r = GetRandomValue(0, 1000) / 1000.0f; // 0~1 的随机位置

        if (side == 0) {
            // 上边界，x 在整个宽度随机，y 在墙线位置
            x = OFFSET_X + r * W;
            y = OFFSET_Y;
        } else if (side == 1) {
            // 下边界
            x = OFFSET_X + r * W;
            y = OFFSET_Y + H;
        } else if (side == 2) {
            // 左边界
            x = OFFSET_X;
            y = OFFSET_Y + r * H;
        } else {
            // 右边界
            x = OFFSET_X + W;
            y = OFFSET_Y + r * H;
        }
        return true;
    }

    // 普通敌人，按你原来的逻辑生成（不变）
    int openW = 120;
    int side = GetRandomValue(0, 3);
    float offset = GetRandomValue(0, 2) * (openW / 4.0f);
    float start = (openW / 2.0f) * -1;
    float t = WALL_THICK;

    if (side == 0) {
        x = OFFSET_X + W/2 + start + offset;
        y = OFFSET_Y + t + 24.0f;
    } else if (side == 1) {
        x = OFFSET_X + W/2 + start + offset;
        y = OFFSET_Y + H - t - 24.0f;
    } else if (side == 2) {
        x = OFFSET_X + t + 24.0f;
        y = OFFSET_Y + H/2 + start + offset;
    } else {
        x = OFFSET_X + W - t - 24.0f;
        y = OFFSET_Y + H/2 + start + offset;
    }

    Rectangle r = { x - 32, y - 32, 64, 64 };
    return !CheckCollisionWithWalls_Enemy(r);
}
void SpawnEnemy()
{
    int totalEnemies = GetEnemyCountForCurrentWave();
    if (waveProgress >= 1.0f || spawned >= totalEnemies)
    {
        if (GetAliveEnemyCount() == 0)
            GoNextLevelOrWave();
        return;
    }
    int shouldSpawn = (int)(waveProgress * totalEnemies);
    int needSpawn = shouldSpawn - spawned;
    if (needSpawn <= 0) return;

    for (int i = 0; i < needSpawn; i++)
    {
        for (int j = 0; j < maxEnemies; j++)
        {
            if (!enemies[j].alive && !deathAnims[j].playing)
            {
                float x = 0, y = 0;
                int type = 0;
                bool ignoreWall = false;

if (currentLevel == 1)
{
    int rnd = GetRandomValue(0, 10);
    type = (rnd <= 9) ? 0 : 1;
}
else if (currentLevel == 2)
{
    // 比例 1 : 8 : 1 → 总权重10
    int rnd = GetRandomValue(0, 9);
    if (rnd == 0)      type = 1;   // 1/10
    else if (rnd <= 8) type = 2;   // 8/10
    else               type = 3;   // 1/10
}
else if (currentLevel == 3)
{
    // 比例 8 : 1 → 总权重9
    int rnd = GetRandomValue(0, 8);
    type = (rnd <= 7) ? 4 : 5;     // 8/10 改为 8/9
}

                ignoreWall = (type == 3 || type == 5);
                if (!GetSafeSpawnPos(x, y, ignoreWall)) continue;

                enemies[j].x = x;
                enemies[j].y = y;
                enemies[j].type = type;
                enemies[j].alive = true;
                deathAnims[j].playing = false;
                deathAnims[j].frame = 0;

                float baseSpeed = 90.0f + currentLevel * 12.0f + currentWave * 2.0f;

                switch (type)
                {
                    case 0: enemies[j].hp = 10; enemies[j].speed = baseSpeed; break;
                    case 1: enemies[j].hp = 30; enemies[j].speed = baseSpeed * 0.5f; break;
                    case 2: enemies[j].hp = 20; enemies[j].speed = baseSpeed * 1.5f; break;
                    case 3: enemies[j].hp = 10; enemies[j].speed = baseSpeed * 0.5f; break;
                    case 4: enemies[j].hp = 40; enemies[j].speed = baseSpeed * 0.4f; break;
                    case 5: enemies[j].hp = 20; enemies[j].speed = baseSpeed * 1.1f; break;
                }

                spawned++;
                break;
            }
        }
    }
}

void UpdateEnemies(float dt)
{
    if (playerDead || gameOver)
    {
        for (int i = 0; i < maxEnemies; i++)
        {
            enemies[i].alive = false;
            deathAnims[i].playing = false;
            deathAnims[i].frame = 0;
        }
        return;
    }

    for (int i = 0; i < maxEnemies; i++)
    {
        if (deathAnims[i].playing)
        {
            deathAnims[i].frame++;
            if (deathAnims[i].frame >= 50)
            {
                deathAnims[i].playing = false;
                deathAnims[i].frame = 0;
            }
        }
    }

    // ==============================
    // 敌人互相碰撞（不会重叠穿过）
    // ==============================
    for (int i = 0; i < maxEnemies; i++)
    {
        if (!enemies[i].alive || deathAnims[i].playing) continue;

        float ex = enemies[i].x;
        float ey = enemies[i].y;
        float dx = px - ex;
        float dy = py - ey;
        float len = sqrtf(dx*dx + dy*dy);
        if (len > 0) { dx /= len; dy /= len; }

        float step = enemies[i].speed * dt;
        float nx = ex + dx * step;
        float ny = ey + dy * step;
        bool ignoreWall = (enemies[i].type == 3 || enemies[i].type == 5);

        // 先处理墙体碰撞
// ====================== 修复：防止被挤进墙里 ======================
// ====================== 修复：防止被挤进墙里 ======================
if (!ignoreWall)
{
    // 第一步：先做安全移动，只走不会撞墙的路
    Rectangle fut = { nx - 32, ny - 32, 64, 64 };
    bool canMoveForward = !CheckCollisionWithWalls_Enemy(fut);

    if (canMoveForward)
    {
        enemies[i].x = nx;
        enemies[i].y = ny;
    }
    else
    {
        // 第二步：撞墙就强行滑墙，不往墙里钻
        float lx = ex - dy * step;
        float ly = ey + dx * step;
        Rectangle lr = { lx - 32, ly - 32, 64, 64 };
        if (!CheckCollisionWithWalls_Enemy(lr)) {
            enemies[i].x = lx;
            enemies[i].y = ly;
        } else {
            float rx = ex + dy * step;
            float ry = ey - dx * step;
            Rectangle rr = { rx - 32, ry - 32, 64, 64 };
            if (!CheckCollisionWithWalls_Enemy(rr)) {
                enemies[i].x = rx;
                enemies[i].y = ry;
            } else {
                // 第三步：终极保险——完全不让进墙！停在原地
                enemies[i].x = ex;
                enemies[i].y = ey;
            }
        }
    }

    // 第四步：最后再强制拉回安全区（防止被挤入墙）
    Rectangle current = { enemies[i].x - 32, enemies[i].y - 32, 64, 64 };
    if (CheckCollisionWithWalls_Enemy(current)) {
        enemies[i].x = ex;
        enemies[i].y = ey;
    }
}
else
{
    enemies[i].x = nx;
    enemies[i].y = ny;
}

        // 处理玩家碰撞
        Rectangle er = { enemies[i].x - 32, enemies[i].y - 32, 64, 64 };
        Rectangle pr = { px, py, 24, 24 };
        if (CheckCollisionRecs(er, pr))
        {
            enemies[i].alive = false;
            deathAnims[i].playing = true;
            deathAnims[i].frame = 0;
            if (!playerDead)
            {
                lives--;
score -= 100;
if (score < 0) score = 0; // 不扣成负数
                waveProgress = waveProgress * 0.9f;
                if (lives <= 0) {
                    gameOver = true;
                }
                playerDead = true;
                deathAnimFrame = 0;
            }
        }
    }

// 敌人互相推开（防挤墙 + 防出圈）
const float pushRange = 50.0f;
const float pushForce = 0.3f;
// 场地边界（和外墙一致）
const float LEFT = OFFSET_X + WALL_THICK;
const float RIGHT = OFFSET_X + GAME_AREA_W - WALL_THICK;
const float TOP = OFFSET_Y + WALL_THICK;
const float BOTTOM = OFFSET_Y + GAME_AREA_H - WALL_THICK;

for (int i = 0; i < maxEnemies; i++)
{
    if (!enemies[i].alive || deathAnims[i].playing) continue;

    for (int j = i + 1; j < maxEnemies; j++)
    {
        if (!enemies[j].alive || deathAnims[j].playing) continue;

        float dx = enemies[j].x - enemies[i].x;
        float dy = enemies[j].y - enemies[i].y;
        float dist = sqrtf(dx*dx + dy*dy);

        if (dist < pushRange && dist > 0.0f)
        {
            float push = (pushRange - dist) / pushRange * pushForce;

            float ix = enemies[i].x - dx * push;
            float iy = enemies[i].y - dy * push;
            float jx = enemies[j].x + dx * push;
            float jy = enemies[j].y + dy * push;

            // 1. 先防墙
            Rectangle ir = { ix - 32, iy - 32, 64, 64 };
            Rectangle jr = { jx - 32, jy - 32, 64, 64 };
            bool iSafe = !CheckCollisionWithWalls_Enemy(ir);
            bool jSafe = !CheckCollisionWithWalls_Enemy(jr);
            if (!iSafe || !jSafe) continue;

            // 2. 再锁场地边界（防出圈）
            ix = fmax(LEFT, fmin(RIGHT, ix));
            iy = fmax(TOP, fmin(BOTTOM, iy));
            jx = fmax(LEFT, fmin(RIGHT, jx));
            jy = fmax(TOP, fmin(BOTTOM, jy));

            enemies[i].x = ix;
            enemies[i].y = iy;
            enemies[j].x = jx;
            enemies[j].y = jy;
        }
    }

    // 3. 移动后再锁一遍（防止移动+推挤叠加出圈）
    enemies[i].x = fmax(LEFT, fmin(RIGHT, enemies[i].x));
    enemies[i].y = fmax(TOP, fmin(BOTTOM, enemies[i].y));
}
int dmg = 10;
if (bulletLevel >= 2) dmg = 20;
if (bulletLevel >= 3) dmg = 30;
    // 子弹伤害
    for (int i = 0; i < 150; i++)
    {
        if (!bullets[i].alive) continue;
        Rectangle br = { bullets[i].x-4, bullets[i].y-4, 8, 8 };
        for (int j = 0; j < maxEnemies; j++)
        {
            if (!enemies[j].alive || deathAnims[j].playing) continue;
            Rectangle er = { enemies[j].x - 32, enemies[j].y - 32, 64, 64 };
            if (CheckCollisionRecs(br, er))
            {
                bullets[i].alive = false;
                enemies[j].hp -= dmg;
                enemyHitFlash[j] = 0.1f;

if (enemies[j].hp <= 0)
{
    enemies[j].alive = false;
    deathAnims[j].playing = true;
    deathAnims[j].frame = 0;
    TryDropItem(enemies[j].x, enemies[j].y);

    // ======================================
    // 得分：中心区域 1.5 倍（15 分），否则 10 分
    // ======================================
    bool inCenter = (enemies[j].x >= 300 && enemies[j].x <= 1300 &&
                     enemies[j].y >= 250 && enemies[j].y <= 650);
    if (inCenter) score += 15;
    else score += 10;

    if (score < 0) score = 0;
}
                break;
            }
        }
    }
}

void DrawEnemies()
{
    if (playerDead || gameOver) return;
    static int tick = 0;
    tick++;
    int frame = (tick / 10) % 2;

    const float SCALE = 4.0f;
    const float SIZE = 16 * SCALE;

    // 正常贴图
    Rectangle e0_0 = { 224,64,15,16 };
    Rectangle e0_1 = { 240,64,15,16 };
    Rectangle e1_0 = { 287,64,16,16 };
    Rectangle e1_1 = { 303,64,16,16 };
    Rectangle e2_0 = { 383,64,15,16 };
    Rectangle e2_1 = { 399,64,15,16 };
    Rectangle e3_0 = { 255,64,16,16 };
    Rectangle e3_1 = { 271,64,16,16 };
    Rectangle e4_0 = { 320,64,15,16 };
    Rectangle e4_1 = { 336,64,15,16 };
    Rectangle e5_0 = { 351,64,16,16 };
    Rectangle e5_1 = { 367,64,16,16 };

    // 受击变白专用素材
    Rectangle e0_flash = { 224, 48, 15, 16 };
    Rectangle e1_flash = { 255, 48, 16, 16 };
    Rectangle e2_flash = { 303, 48, 15, 16 };
    Rectangle e3_flash = { 239, 48, 16, 16 };
    Rectangle e4_flash = { 272, 48, 15, 16 };
    Rectangle e5_flash = { 287, 48, 16, 16 };

    // 普通敌人死亡动画
    Rectangle deathFrames[5] = {
        {399,48,16,16},{415,48,16,16},{431,48,16,16},{447,48,16,16},{463,48,16,16}
    };

    // ✅ 主角死亡动画（给第5、6种敌人用）
    Rectangle playerDeathFrames[5] = {
        { 335, 144, 17, 17 },
        { 352, 144, 15, 16 },
        { 367, 144, 17, 16 },
        { 384, 144, 15, 16 },
        { 399, 144, 16, 16 }
    };

    for (int i = 0; i < maxEnemies; i++)
    {
        bool dead = deathAnims[i].playing;
        bool alive = enemies[i].alive;
        if (!alive && !dead) continue;

        float dx = enemies[i].x - SIZE * 0.5f;
        float dy = enemies[i].y - SIZE * 0.5f;

        bool flashing = (enemyHitFlash[i] > 0.0f);
        if (flashing) {
            enemyHitFlash[i] -= GetFrameTime();
        }

        if (dead)
        {
            int f = deathAnims[i].frame / 10;
            if (f >= 5) f = 4;

            // ==============================
            // 第5、6号敌人 → 播主角死亡动画
            // ==============================
            if (enemies[i].type == 4 || enemies[i].type == 5)
            {
                DrawTexturePro(backgroundTileset, playerDeathFrames[f],
                    {dx, dy, SIZE, SIZE}, {0,0}, 0, WHITE);
            }
            else
            {
                DrawTexturePro(backgroundTileset, deathFrames[f],
                    {dx, dy, SIZE, SIZE}, {0,0}, 0, WHITE);
            }
            continue;
        }

        Rectangle tex;
        if (flashing)
        {
            switch (enemies[i].type)
            {
                case 0: tex = e0_flash; break;
                case 1: tex = e1_flash; break;
                case 2: tex = e2_flash; break;
                case 3: tex = e3_flash; break;
                case 4: tex = e4_flash; break;
                case 5:tex = e5_flash;break;
                default: tex = e0_flash; break;
            }
        }
        else
        {
            switch (enemies[i].type)
            {
                case 0: tex = frame ? e0_1 : e0_0; break;
                case 1: tex = frame ? e1_1 : e1_0; break;
                case 2: tex = frame ? e2_1 : e2_0; break;
                case 3: tex = frame ? e3_1 : e3_0; break;
                case 4: tex = frame ? e4_1 : e4_0; break;
                case 5: tex = frame ? e5_1 : e5_0; break;
                default: tex = e0_0; break;
            }
        }

        DrawTexturePro(backgroundTileset, tex, {dx,dy,SIZE,SIZE}, {0,0},0, WHITE);
    }
}

void DrawHUD()
{
    DrawText(TextFormat("LEVEL %d - %d", currentLevel, currentWave), 20, 920, 30, WHITE);
    DrawText(TextFormat("LIVES: %d", lives), 20, 960, 30, RED);
    Rectangle srcRect = { 165, 134, 22, 22 };
    Rectangle dstRect = { 240, 904, 88, 88 };
    DrawTexturePro(backgroundTileset, srcRect, dstRect, {0,0}, 0.0f, WHITE);
}
void DrawScore()
{
    DrawText(TextFormat("Your score : %05d", score), 1250, 930, 30, WHITE);
}