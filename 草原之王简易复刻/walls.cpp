#include "game.h"

Rectangle allWalls[200];
int totalWalls = 0;
Rectangle doorColliders[4];
int doorCount = 0;
int groundTileMap[60][30] = { 0 };
bool groundInited = false;
Rectangle customObstacles[10];
int customObsCount = 0; // 独立障碍物，不进 allWalls
const float OFFSET_X = 40.0f;
const float OFFSET_Y = 40.0f;

// 👇 核心修复：游戏区域只到 900，底部 100px 留黑不绘制
const int GAME_AREA_W = screenWidth - 80;
const int GAME_AREA_H = 900 - 80; // 固定原游戏高度，不延伸到黑边

const int TILE_SIZE = 64;
const int TEX_TILE = 16;

void ClearWalls()
{
    totalWalls = 0;
    doorCount = 0;
}

void InitOuterWalls()
{
    ClearWalls();
    float W = (float)GAME_AREA_W;
    float H = (float)GAME_AREA_H;
    float t = TILE_SIZE;
    int openW = TILE_SIZE * 2;

    allWalls[totalWalls++] = { OFFSET_X, OFFSET_Y, (W - openW)/2, t };
    allWalls[totalWalls++] = { OFFSET_X + (W + openW)/2, OFFSET_Y, (W - openW)/2, t };
    allWalls[totalWalls++] = { OFFSET_X, OFFSET_Y + H - t, (W - openW)/2, t };
    allWalls[totalWalls++] = { OFFSET_X + (W + openW)/2, OFFSET_Y + H - t, (W - openW)/2, t };

    allWalls[totalWalls++] = { OFFSET_X, OFFSET_Y + t, t, (H - openW)/2 - t };
    allWalls[totalWalls++] = { OFFSET_X, OFFSET_Y + (H + openW)/2, t, (H - openW)/2 - t };
    allWalls[totalWalls++] = { OFFSET_X + W - t, OFFSET_Y + t, t, (H - openW)/2 - t };
    allWalls[totalWalls++] = { OFFSET_X + W - t, OFFSET_Y + (H + openW)/2, t, (H - openW)/2 - t };

    doorColliders[doorCount++] = { OFFSET_X + (W - openW)/2, OFFSET_Y, (float)openW, t };
    doorColliders[doorCount++] = { OFFSET_X + (W - openW)/2, OFFSET_Y + H - t, (float)openW, t };
    doorColliders[doorCount++] = { OFFSET_X, OFFSET_Y + (H - openW)/2, t, (float)openW };
    doorColliders[doorCount++] = { OFFSET_X + W - t, OFFSET_Y + (H - openW)/2, t, (float)openW };
}

void InitGroundTileMap()
{
    if (groundInited) return;
    for (int y = 0; y < 30; y++)
        for (int x = 0; x < 60; x++)
            groundTileMap[x][y] = GetRandomValue(1, 2);
    groundInited = true;
}

void InitWallsBySubLevel(int sub)
{
    InitOuterWalls();
    InitGroundTileMap();
    customObsCount = 0; // 清空独立障碍物

    const float cx = 800.0f;
    const float cy = 450.0f;
    const float block = 64.0f;
    const float dist = 192.0f;

    float W = (float)GAME_AREA_W;
    float H = (float)GAME_AREA_H;
    float t = TILE_SIZE;

    const float safeLeft   = OFFSET_X + 800 - 60;
    const float safeRight  = OFFSET_X + 800 + 60;
    const float safeTop    = OFFSET_Y + 450 - 60;
    const float safeBottom = OFFSET_Y + 450 + 60;

    auto IsInSafeArea = [&](float x, float y, float w, float h)
    {
        return !(x + w < safeLeft || x > safeRight || y + h < safeTop || y > safeBottom);
    };

    if (currentLevel == 1)
    {
        Rectangle vert = { OFFSET_X + W/2 - t/2, OFFSET_Y + H*0.1f, t, H*0.8f };
        if (!IsInSafeArea(vert.x, vert.y, vert.width, vert.height))
            allWalls[totalWalls++] = vert;

        Rectangle hori = { OFFSET_X + W*0.1f, OFFSET_Y + H/2 - t/2, W*0.8f, t };
        if (!IsInSafeArea(hori.x, hori.y, hori.width, hori.height))
            allWalls[totalWalls++] = hori;

        if (sub == 2)
        {
            customObstacles[customObsCount++] = { cx - dist, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy + dist-64.0f, block-8, block-8 };
        }
        if (sub == 3)
        {
            customObstacles[customObsCount++] = { cx-32.0f, cy - dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy + dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy, block-8, block-8 };
        }
        if (sub == 4)
        {
            customObstacles[customObsCount++] = { cx - dist, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy - dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy + dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + 2*dist-64.0f, cy, block, block };
            customObstacles[customObsCount++] = { cx - 2*dist, cy, block, block };
        }
    }
    else if (currentLevel == 2)
    {
        Rectangle vert = { OFFSET_X + W/2 - t/2, OFFSET_Y + H*0.1f, t, H*0.8f };
        if (!IsInSafeArea(vert.x, vert.y, vert.width, vert.height))
            allWalls[totalWalls++] = vert;

        Rectangle hori = { OFFSET_X + W*0.1f, OFFSET_Y + H/2 - t/2, W*0.8f, t };
        if (!IsInSafeArea(hori.x, hori.y, hori.width, hori.height))
            allWalls[totalWalls++] = hori;
        if (sub == 6)
        {
            customObstacles[customObsCount++] = { cx - dist, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy + dist-64.0f, block-8, block-8 };
        }
        if (sub == 7)
        {
            customObstacles[customObsCount++] = { cx-32.0f, cy - dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy + dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy, block-8, block-8 };
        }
        if (sub == 8)
        {
            customObstacles[customObsCount++] = { cx - dist, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy - dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy + dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + 2*dist-64.0f, cy, block, block };
            customObstacles[customObsCount++] = { cx - 2*dist, cy, block, block };
        }
    }
    else if (currentLevel == 3)
    {
        Rectangle vert = { OFFSET_X + W/2 - t/2, OFFSET_Y + H*0.1f, t, H*0.8f };
        if (!IsInSafeArea(vert.x, vert.y, vert.width, vert.height))
            allWalls[totalWalls++] = vert;

        Rectangle hori = { OFFSET_X + W*0.1f, OFFSET_Y + H/2 - t/2, W*0.8f, t };
        if (!IsInSafeArea(hori.x, hori.y, hori.width, hori.height))
            allWalls[totalWalls++] = hori;
                if (sub == 10)
        {
            customObstacles[customObsCount++] = { cx - dist, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy + dist-64.0f, block-8, block-8 };
        }
        if (sub == 11)
        {
            customObstacles[customObsCount++] = { cx-32.0f, cy - dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy + dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy, block-8, block-8 };
        }
        if (sub == 13)
        {
            customObstacles[customObsCount++] = { cx - dist, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy - dist+64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy + dist-64.0f, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy - dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx-32.0f, cy + dist, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + dist-64.0f, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx - dist, cy, block-8, block-8 };
            customObstacles[customObsCount++] = { cx + 2*dist-64.0f, cy, block, block };
            customObstacles[customObsCount++] = { cx - 2*dist, cy, block, block };
        }
    }
}

bool CheckCollisionWithWalls_Player(Rectangle rec)
{
    for (int i = 0; i < totalWalls; i++)
        if (CheckCollisionRecs(rec, allWalls[i])) return true;
    for (int i = 0; i < customObsCount; i++)
        if (CheckCollisionRecs(rec, customObstacles[i])) return true;
    return false;
}

bool CheckCollisionWithWalls_Enemy(Rectangle rec)
{
    for (int i = 0; i < totalWalls; i++)
        if (CheckCollisionRecs(rec, allWalls[i])) return true;
    for (int i = 0; i < customObsCount; i++)
        if (CheckCollisionRecs(rec, customObstacles[i])) return true;
    return false;
}

void DrawWallsAndFillBackground(Texture2D tileset)
{
    Rectangle groundTiles[3];
    Rectangle wallTile;
    Rectangle doorTile;
    if (currentLevel == 2) {
        groundTiles[1] = { 383, 0, TEX_TILE, TEX_TILE };
        groundTiles[2] = { 399, 0, TEX_TILE, TEX_TILE };
        wallTile      = { 415, 0, TEX_TILE, TEX_TILE };
        doorTile      = { 383, 0, TEX_TILE, TEX_TILE };
    } 
    else if(currentLevel == 3) {
        groundTiles[1] = { 383, 16, TEX_TILE, TEX_TILE };
        groundTiles[2] = { 399, 16, TEX_TILE, TEX_TILE };
        wallTile      = { 415, 16, TEX_TILE, TEX_TILE };
        doorTile      = { 383, 16, TEX_TILE, TEX_TILE };
    }
    else {
        groundTiles[1] = { 383, 32, TEX_TILE, TEX_TILE };
        groundTiles[2] = { 399, 32, TEX_TILE, TEX_TILE };
        wallTile      = { 415, 32, TEX_TILE, TEX_TILE };
        doorTile      = { 383, 32, TEX_TILE, TEX_TILE };
    }
    groundTiles[0] = { 0,0,0,0 };

    // 地面绘制
    for (int y = OFFSET_Y; y < GAME_AREA_H + OFFSET_Y; y += TILE_SIZE)
    {
        for (int x = OFFSET_X; x < GAME_AREA_W + OFFSET_X; x += TILE_SIZE)
        {
            int ix = (x - OFFSET_X) / TILE_SIZE;
            int iy = (y - OFFSET_Y) / TILE_SIZE;
            if (ix < 0) ix = 0;
            if (iy < 0) iy = 0;
            if (ix >= 60) ix = 59;
            if (iy >= 30) iy = 29;
            int idx = groundTileMap[ix][iy];
            DrawTexturePro(tileset, groundTiles[idx],
                {(float)x,(float)y,(float)TILE_SIZE,(float)TILE_SIZE},{0,0},0,WHITE);
        }
    }

    // 内外墙绘制
    for (int i = 0; i < totalWalls; i++)
    {
        Rectangle r = allWalls[i];
        float sx = floorf(r.x / TILE_SIZE) * TILE_SIZE;
        float sy = floorf(r.y / TILE_SIZE) * TILE_SIZE;
        float ex = ceilf((r.x + r.width) / TILE_SIZE) * TILE_SIZE;
        float ey = ceilf((r.y + r.height) / TILE_SIZE) * TILE_SIZE;
        for (float y = sy; y < ey; y += TILE_SIZE)
            for (float x = sx; x < ex; x += TILE_SIZE)
                DrawTexturePro(tileset, wallTile, {x,y,(float)TILE_SIZE,(float)TILE_SIZE},{0,0},0,WHITE);
    }

    // 门绘制
    float W = (float)GAME_AREA_W;
    float H = (float)GAME_AREA_H;
    float t = TILE_SIZE;
    int openW = TILE_SIZE * 2;
    Rectangle doors[4] = {
        { OFFSET_X + (W-openW)/2, OFFSET_Y, (float)openW, t },
        { OFFSET_X + (W-openW)/2, OFFSET_Y + H - t, (float)openW, t },
        { OFFSET_X, OFFSET_Y + (H-openW)/2, t, (float)openW },
        { OFFSET_X + W - t, OFFSET_Y + (H-openW)/2, t, (float)openW }
    };
    for (int d=0; d<4; d++) {
        Rectangle r = doors[d];
        float sx = floorf(r.x / TILE_SIZE) * TILE_SIZE;
        float sy = floorf(r.y / TILE_SIZE) * TILE_SIZE;
        float ex = ceilf((r.x + r.width) / TILE_SIZE) * TILE_SIZE;
        float ey = ceilf((r.y + r.height) / TILE_SIZE) * TILE_SIZE;
        for (float y = sy; y < ey; y += TILE_SIZE)
            for (float x = sx; x < ex; x += TILE_SIZE)
                DrawTexturePro(tileset, doorTile, {x,y,(float)TILE_SIZE,(float)TILE_SIZE},{0,0},0,WHITE);
    }

    // 自定义障碍物绘制（完全保留你的设计）
    Rectangle obsTex;
    if (currentLevel == 1) obsTex = { 447, 32, 16, 16 };
    if (currentLevel == 2) obsTex = { 447, 0, 16, 16 };
    if (currentLevel == 3) obsTex = { 447, 16, 16, 16 };

    for (int i = 0; i < customObsCount; i++)
    {
        DrawTexturePro(
            tileset,
            obsTex,
            customObstacles[i],
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }
}