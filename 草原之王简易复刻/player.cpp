#include "game.h"

float lastFire = 0.0f;
// 装备等级
int gunLevel = 1;
int bulletLevel = 1;
int shoeLevel = 1;

// 枪械素材（1～4级）
Rectangle gunTex[4] = {
    {191,128,16,16},
    {207,128,16,16},
    {223,128,16,16},
    {335,128,16,16}
};
// 子弹素材（1～3级）
Rectangle bulletTex[3] = {
    {287,128,16,16},
    {303,128,16,16},
    {319,128,16,16}
};
// 鞋子素材（1～2级）
Rectangle shoeTex[2] = {
    {239,128,16,16},
    {255,128,16,16}
};

// 绘制装备UI
void DrawEquipUI() {
    // 枪械：550,910
    DrawTexturePro(backgroundTileset, gunTex[gunLevel-1],
        {550,910,64,64}, {0,0},0,WHITE);
    DrawText(TextFormat("%d", gunLevel), 570, 970, 20, WHITE);

    // 子弹：630,910
    DrawTexturePro(backgroundTileset, bulletTex[bulletLevel-1],
        {630,910,56,56}, {0,0},0,WHITE);
    DrawText(TextFormat("%d", bulletLevel), 650, 970, 20, WHITE);

    // 鞋子：710,910
    DrawTexturePro(backgroundTileset, shoeTex[shoeLevel-1],
        {710,910,56,56}, {0,0},0,WHITE);
    DrawText(TextFormat("%d", shoeLevel), 730, 970, 20, WHITE);
}
// ====================== 道具系统实现 ======================
DropItem dropItems[MAX_DROP_ITEMS];
ItemType heldItem = ITEM_NONE;
ActiveBuff buffs = { 0 };

Rectangle itemTex[5] = {
    { 94, 160, 16, 16 },
    { 175, 160, 16, 16 },
    { 191, 160, 16, 16 },
    { 239, 160, 16, 16 },
    { 255, 160, 16, 16 }
};

void InitItems() {
    for (int i = 0; i < MAX_DROP_ITEMS; i++) dropItems[i].active = false;
    heldItem = ITEM_NONE;
    buffs = { 0 };
}

void TryDropItem(float x, float y) {
    if (GetRandomValue(0, 99) >= 7) return;
    for (int i = 0; i < MAX_DROP_ITEMS; i++) {
        if (!dropItems[i].active) {
            dropItems[i].active = true;
            dropItems[i].type = (ItemType)GetRandomValue(1, 5);
            dropItems[i].x = x;
            dropItems[i].y = y;
            dropItems[i].timer = 0.0f;
            break;
        }
    }
}

void UpdateDropItems(float dt) {
    for (int i = 0; i < MAX_DROP_ITEMS; i++) {
        if (!dropItems[i].active) continue;
        dropItems[i].timer += dt;
        if (dropItems[i].timer >= 10.0f) { dropItems[i].active = false; continue; }

        // 碰撞箱放大4倍
        Rectangle ir = { dropItems[i].x - 24, dropItems[i].y - 24, 80, 80 };
        Rectangle pr = { px, py, 24, 24 };

        if (CheckCollisionRecs(ir, pr)) {
            ItemType t = dropItems[i].type;
            dropItems[i].active = false;

            if (t == ITEM_HEAL) {
                lives++;
            } else {
                if (heldItem == ITEM_NONE) {
                    heldItem = t;
                } else {
                    if (t == ITEM_8WAY)      { buffs.eightWay = true; buffs.eightWayTimer = 10.0f; }
                    if (t == ITEM_FAST_FIRE) { buffs.fastFire = true; buffs.fastFireTimer = 10.0f; }
                    if (t == ITEM_FAST_MOVE) { buffs.fastMove = true; buffs.fastMoveTimer = 10.0f; }
                    if (t == ITEM_SPREAD)    { buffs.spread = true; buffs.spreadTimer = 10.0f; }
                }
            }
        }
    }
}

void DrawDropItems() {
    for (int i = 0; i < MAX_DROP_ITEMS; i++) {
        if (!dropItems[i].active) continue;

        // ======================
        // 最后2秒闪烁逻辑
        // ======================
        bool isLast2Sec = (10.0f - dropItems[i].timer) <= 2.0f;
        bool show = true;
        if (isLast2Sec) {
            // 每0.2秒闪一次
            show = ((int)(GetTime() * 5) % 2 == 0);
        }
        if (!show) continue;

        int idx = dropItems[i].type - 1;
        // 道具放大4倍、居中
        DrawTexturePro(backgroundTileset, itemTex[idx],
            { dropItems[i].x - 24, dropItems[i].y - 24, 64, 64 },
            { 0,0 }, 0.0f, WHITE);
    }
}

void DrawHeldItemUI()
{
    // 显示道具图标（保留不动）
    if (heldItem != ITEM_NONE) {
        int idx = heldItem - 1;
        DrawTexturePro(backgroundTileset,
            itemTex[idx],
            { 252, 916, 64, 64 },
            { 0,0 }, 0.0f, WHITE);
    }

    // ==============================
    // 显示【正在生效的道具剩余时间】
    // 位置：360, 920
    // ==============================
    float max_time = 0.0f;

    if (buffs.fastFire && buffs.fastFireTimer > max_time)
        max_time = buffs.fastFireTimer;
    if (buffs.fastMove && buffs.fastMoveTimer > max_time)
        max_time = buffs.fastMoveTimer;
    if (buffs.eightWay && buffs.eightWayTimer > max_time)
        max_time = buffs.eightWayTimer;
    if (buffs.spread && buffs.spreadTimer > max_time)
        max_time = buffs.spreadTimer;

    // 输出：Item time: XX.X
    DrawText(TextFormat("Item time: %.1f", max_time), 350, 920, 30, WHITE);
}

void UseItemBySpace() {
    if (heldItem == ITEM_NONE) return;
    if (heldItem == ITEM_8WAY)       { buffs.eightWay = true; buffs.eightWayTimer = 10.0f; }
    if (heldItem == ITEM_FAST_FIRE)  { buffs.fastFire = true; buffs.fastFireTimer = 10.0f; }
    if (heldItem == ITEM_FAST_MOVE)  { buffs.fastMove = true; buffs.fastMoveTimer = 10.0f; }
    if (heldItem == ITEM_SPREAD)     { buffs.spread = true; buffs.spreadTimer = 10.0f; }
    heldItem = ITEM_NONE;
}

void UpdateBuffs(float dt) {
    if (buffs.eightWay) { buffs.eightWayTimer -= dt; if (buffs.eightWayTimer <= 0) buffs.eightWay = false; }
    if (buffs.fastFire) { buffs.fastFireTimer -= dt; if (buffs.fastFireTimer <= 0) buffs.fastFire = false; }
    if (buffs.fastMove) { buffs.fastMoveTimer -= dt; if (buffs.fastMoveTimer <= 0) buffs.fastMove = false; }
    if (buffs.spread)   { buffs.spreadTimer -= dt; if (buffs.spreadTimer <= 0) buffs.spread = false; }
}
Rectangle playerDeathFrames[5] = {
    { 335, 144, 17, 17 },
    { 352, 144, 15, 16 },
    { 367, 144, 17, 16 },
    { 384, 144, 15, 16 },
    { 399, 144, 16, 16 }
};

bool playerDead = false;
int deathAnimFrame = 0;
float deathTimer = 0.0f;

Rectangle upperFrames[4] = {
    { 335, 96, 16, 16 },
    { 351, 96, 16, 16 },
    { 367, 96, 16, 16 },
    { 383, 96, 16, 16 }
};

Rectangle lowerIdle  = { 354, 116, 11, 4 };
Rectangle lowerMove1 = { 354, 112, 11, 4 };
Rectangle lowerMove2 = { 354, 121, 11, 4 };

const float PLAYER_SCALE = 2.0f;
const float PLAYER_SIZE = 24.0f * PLAYER_SCALE;
const float LEG_W = 16.0f * PLAYER_SCALE;
const float LEG_H = 6.0f * PLAYER_SCALE;

static int GetUpperFrame()
{
    if (playerDead) return 2;
    bool firing = false;
    float aimX = 0, aimY = 0;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_RIGHT))
    {
        firing = true;
        if (IsKeyDown(KEY_UP))    aimY -= 1.0f;
        if (IsKeyDown(KEY_DOWN))  aimY += 1.0f;
        if (IsKeyDown(KEY_LEFT))  aimX -= 1.0f;
        if (IsKeyDown(KEY_RIGHT)) aimX += 1.0f;
    }
    if (firing)
    {
        float len = sqrtf(aimX*aimX + aimY*aimY);
        if (len > 0.001f) { aimX /= len; aimY /= len; }
        if (aimY < -0.2f) return 0;
        if (aimX > 0.0f && aimY >= -0.2f) return 1;
        if (aimX < 0.0f && aimY >= -0.2f) return 3;
        if (aimY > 0.0f) return 2;
    }
    float mx = 0, my = 0;
    if (IsKeyDown(KEY_W)) my -= 1.0f;
    if (IsKeyDown(KEY_S)) my += 1.0f;
    if (IsKeyDown(KEY_A)) mx -= 1.0f;
    if (IsKeyDown(KEY_D)) mx += 1.0f;
    bool moving = (fabs(mx) + fabs(my)) > 0.1f;
    if (!moving) return 2;
    if (my < -0.5f) return 0;
    if (my >  0.5f) return 2;
    if (mx >  0.5f) return 1;
    if (mx < -0.5f) return 3;
    return 2;
}

static Rectangle GetLowerFrame()
{
    if (playerDead) return lowerIdle;
    bool moving = IsKeyDown(KEY_W) || IsKeyDown(KEY_S) || IsKeyDown(KEY_A) || IsKeyDown(KEY_D);
    if (!moving) return lowerIdle;
    static int tick = 0;
    tick++;
    if (tick > 20) tick = 0;
    return (tick < 10) ? lowerMove1 : lowerMove2;
}

void UpdatePlayer(float dt)
{
    // ====================== 修复：gameOver 直接退出，不跑任何逻辑 ======================
    if (gameOver || gameWin) {
        playerDead = false;
        return;
    }

    if (playerDead)
    {
        if (deathAnimFrame < 50) {
            deathAnimFrame++;
        }
        else {
            // ====================== 关键修复：只有有命才复活 ======================
            if (lives > 0) {
                deathTimer += dt;
                if (deathTimer >= 3.0f) {
                    playerDead = false;
                    deathAnimFrame = 0;
                    deathTimer = 0;
                    px = 800.0f;
                    py = 450.0f;
                }
            }
        }
        return;
    }

    // 下面完全不动
    float moveX = 0.0f, moveY = 0.0f;
    if (IsKeyDown(KEY_W)) moveY -= 1.0f;
    if (IsKeyDown(KEY_S)) moveY += 1.0f;
    if (IsKeyDown(KEY_A)) moveX -= 1.0f;
    if (IsKeyDown(KEY_D)) moveX += 1.0f;
    if (moveX != 0.0f && moveY != 0.0f)
    {
        moveX *= 0.7071f;
        moveY *= 0.7071f;
    }
    float speed = 220.0f;
    if (buffs.fastMove) speed *= 2.0f; // 叠加2倍移速
    if (shoeLevel >= 2) speed *= 1.25f; // 鞋子2级 → 1.25倍
    float nx = px + moveX * speed * dt;
    float ny = py + moveY * speed * dt;
    Rectangle playerRec = { nx - 20, ny - 20, 40, 40 };
    if (!CheckCollisionWithWalls_Player(playerRec))
    {
        px = nx;
        py = ny;
    }
    float aimX = 0.0f, aimY = 0.0f;
    if (IsKeyDown(KEY_UP))    aimY -= 1.0f;
    if (IsKeyDown(KEY_DOWN))  aimY += 1.0f;
    if (IsKeyDown(KEY_LEFT))  aimX -= 1.0f;
    if (IsKeyDown(KEY_RIGHT)) aimX += 1.0f;
    if (aimX != 0.0f || aimY != 0.0f)
    {
        float len = sqrtf(aimX * aimX + aimY * aimY);
        if (len > 0.01f)
        {
            aimX /= len;
            aimY /= len;
        }

        // ====================== 射速加成（3倍） ======================
        float cooldown = 0.3f;
        if (buffs.fastFire) cooldown /= 3.0f;
        if (gunLevel >= 2) cooldown *= 0.8f;   // 1.25倍
        if (gunLevel >= 3) cooldown *= 0.75f;  // 1.5倍
        if (gunLevel >= 4) cooldown *= 0.5f;   // 3倍
        if (GetTime() - lastFire > cooldown)
        {
            // ==============================================
            // 👇 道具效果全部加在这里！完美叠加！
            // ==============================================

            // 1. 发射主方向子弹
            for (int i = 0; i < 150; i++) {
                if (!bullets[i].alive) {
                    bullets[i].x = px + 12.0f;
                    bullets[i].y = py + 12.0f;
                    bullets[i].dx = aimX * 450.0f;
                    bullets[i].dy = aimY * 450.0f;
                    bullets[i].alive = true;
                    break;
                }
            }

            // 2. 八向子弹（可叠加）
            if (buffs.eightWay) {
                float dirs[8][2] = {
                    {-1,0},{1,0},{0,-1},{0,1},
                    {-1,-1},{-1,1},{1,-1},{1,1}
                };
                for (int d = 0; d < 8; d++) {
                    float dx = dirs[d][0];
                    float dy = dirs[d][1];
                    float ilen = sqrtf(dx*dx + dy*dy);
                    if (ilen > 0) { dx /= ilen; dy /= ilen; }
                    for (int i = 0; i < 150; i++) {
                        if (!bullets[i].alive) {
                            bullets[i].x = px + 12;
                            bullets[i].y = py + 12;
                            bullets[i].dx = dx * 450;
                            bullets[i].dy = dy * 450;
                            bullets[i].alive = true;
                            break;
                        }
                    }
                }
            }

            // 3. 15度散射（可叠加）
            if (buffs.spread) {
                float angle = atan2(aimY, aimX);
                float l = angle - DEG2RAD * 15.0f;
                float r = angle + DEG2RAD * 15.0f;

                // 左15度
                for (int i = 0; i < 150; i++) {
                    if (!bullets[i].alive) {
                        bullets[i].x = px + 12;
                        bullets[i].y = py + 12;
                        bullets[i].dx = cos(l) * 450;
                        bullets[i].dy = sin(l) * 450;
                        bullets[i].alive = true;
                        break;
                    }
                }
                // 右15度
                for (int i = 0; i < 150; i++) {
                    if (!bullets[i].alive) {
                        bullets[i].x = px + 12;
                        bullets[i].y = py + 12;
                        bullets[i].dx = cos(r) * 450;
                        bullets[i].dy = sin(r) * 450;
                        bullets[i].alive = true;
                        break;
                    }
                }
            }

            lastFire = GetTime();
        }
    }
}

void DrawPlayer()
{
    if (gameOver) return;
    if (playerDead && deathAnimFrame >= 50) return;

    // ======================
    // 和敌人一样：放大 4 倍
    // ======================
    const float PLAYER_SCALE = 4.0f;
    const float PLAYER_SIZE = 16.0f * PLAYER_SCALE;
    const float LEG_SCALE = 4.0f;

    float cx = px - PLAYER_SIZE * 0.5f;
    float cy = py - PLAYER_SIZE * 0.5f;

    if (playerDead)
    {
        int frame = deathAnimFrame / 10;
        if (frame >= 5) frame = 4;
        DrawTexturePro(backgroundTileset, playerDeathFrames[frame],
            { cx, cy, PLAYER_SIZE, PLAYER_SIZE }, {0,0}, 0.0f, WHITE);
        return;
    }

    Rectangle leg = GetLowerFrame();
    float lx = px - (leg.width * LEG_SCALE) * 0.5f;
    float ly = cy + PLAYER_SIZE * 0.85f-4.0f;

    DrawTexturePro(backgroundTileset, leg,
        { lx, ly, leg.width * LEG_SCALE, leg.height * LEG_SCALE },
        { 0,0 }, 0.0f, WHITE);

    int upIdx = GetUpperFrame();
    DrawTexturePro(backgroundTileset, upperFrames[upIdx],
        { cx, cy, PLAYER_SIZE, PLAYER_SIZE },
        { 0,0 }, 0.0f, WHITE);
}

void UpdateBullets(float dt)
{
    for (int i = 0; i < 150; i++)
    {
        if (!bullets[i].alive) continue;
        bullets[i].x += bullets[i].dx * dt;
        bullets[i].y += bullets[i].dy * dt;
        Rectangle bulletRec = { bullets[i].x - 6.0f, bullets[i].y - 6.0f, 12.0f, 12.0f };
        bool outBound = (bullets[i].x < 0 || bullets[i].x > 1600.0f || bullets[i].y < 0 || bullets[i].y > 900.0f);
        if (CheckCollisionWithWalls_Player(bulletRec) || outBound)
        {
            bullets[i].alive = false;
        }
    }
}

void DrawBullets()
{
    Rectangle bulletTex = { 383, 112, 6, 6 };
    for (int i = 0; i < 150; i++)
    {
        if (!bullets[i].alive) continue;
        DrawTexturePro(backgroundTileset, bulletTex,
            { bullets[i].x - 6, bullets[i].y - 6, 12, 12 }, {0,0}, 0.0f, WHITE);
    }
}
void UpgradeEquip(EquipType type) {
    if (type == EQUIP_GUN && gunLevel < 4) gunLevel++;
    if (type == EQUIP_BULLET && bulletLevel < 3) bulletLevel++;
    if (type == EQUIP_SHOE && shoeLevel < 2) shoeLevel++;
}