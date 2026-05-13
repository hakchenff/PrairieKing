#include "game.h"
Music bgm;
Texture2D backgroundTileset;

float px = 800.0f;
float py = 450.0f;
int lives = 3;
bool gameOver = false;
bool gameWin = false;
int currentLevel = 1;
int currentWave = 1;
int score = 0;
bool waitConfirmNextLevel = false; // 新增：等待确认进入下一关
// 装备升级界面
bool inUpgrade = false;
int upgradeSelect = 0;
bool waitUpgrade = false;
bool levelCompleted = false;
Enemy enemies[200];
int maxEnemies = 200;
Bullet bullets[150];

float waveProgress = 0.0f;
float waveDuration = 16.0f;

void ResetGame()
{
    currentLevel = 1;
    currentWave = 1;
    lives = 3;
    gameOver = false;
    gameWin = false;
    px = 800.0f;
    py = 450.0f;

    waveProgress = 0.0f;
    spawned = 0;
    score = 0;
    InitItems();
    heldItem = ITEM_NONE;
    InitWallsBySubLevel(1);
    for(int i = 0; i < maxEnemies; i++) enemies[i].alive = false;
    for(int i = 0; i < 150; i++) bullets[i].alive = false;
}

void UpdateWaveProgress(float dt)
{
    if (playerDead) return;
    if (waveProgress < 1.0f)
    {
        waveProgress += dt / waveDuration;
        if (waveProgress > 1.0f) waveProgress = 1.0f;
    }
}
void CheckUpgrade()
{
int stage = currentLevel * 10 + currentWave;
if (stage == 14 || stage == 22 || stage == 24 || stage == 32 || stage == 34) {
    inUpgrade = true;
    upgradeSelect = 0;
    waitUpgrade = true;
}
}
int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(screenWidth, screenHeight, "Prairie King");
    InitAudioDevice();
    SetTargetFPS(60);

    backgroundTileset = LoadTexture("82481.png");
    ResetGame();
    bgm = LoadMusicStream("music.mp3");
    PlayMusicStream(bgm);
    SetMusicVolume(bgm, 0.6f);

    while (!WindowShouldClose())
    {
        
        // ==============================================
        // 升级界面（独占显示，不闪退、不闪烁）
        // ==============================================
        if (inUpgrade) {
            UpdateMusicStream(bgm);
            BeginDrawing();
            ClearBackground(BLACK);

            const char* txt0 = (gunLevel>=4) ? "Upgrade completed." : "Upgrade your firing rate.";
            const char* txt1 = (bulletLevel>=3) ? "Upgrade completed." : "Upgrade your bullet.";
            const char* txt2 = (shoeLevel>=2) ? "Upgrade completed." : "Upgrade your speed.";

            DrawText(txt0, 600, 300, 30, (upgradeSelect==0)?YELLOW:WHITE);
            DrawText(txt1, 600, 380, 30, (upgradeSelect==1)?YELLOW:WHITE);
            DrawText(txt2, 600, 460, 30, (upgradeSelect==2)?YELLOW:WHITE);

            if (IsKeyPressed(KEY_UP)) upgradeSelect--;
            if (IsKeyPressed(KEY_DOWN)) upgradeSelect++;
            if (upgradeSelect < 0) upgradeSelect = 0;
            if (upgradeSelect > 2) upgradeSelect = 2;

            if (IsKeyPressed(KEY_ENTER)) {
                UpgradeEquip((EquipType)upgradeSelect);
                inUpgrade = false;

                if (waitUpgrade) {
                    waitUpgrade = false;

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
                        else { gameWin = true; }
                    }

                    currentLevel = nextLv;
                    currentWave = nextWv;
                    int globalSub = 0;
                    if (currentLevel == 1) globalSub = currentWave;
                    else if (currentLevel == 2) globalSub = 4 + currentWave;
                    else globalSub = 8 + currentWave;
                    InitWallsBySubLevel(globalSub);
                    spawned = 0;
                    waveProgress = 0.0f;
                            px = 800.0f;
                            py = 450.0f;
                    for (int i = 0; i < maxEnemies; i++) { enemies[i].alive = false; }
                    for (int i = 0; i < 150; i++) bullets[i].alive = false;
                }
            }
            EndDrawing();

            // 【核心修复】跳过本帧剩下所有游戏逻辑，不闪退！
            continue;
        }
// ==============================================
// 新增：下一关确认界面
// ==============================================
if (waitConfirmNextLevel)
{
    UpdateMusicStream(bgm);
    BeginDrawing();
    ClearBackground(BLACK);
    DrawWallsAndFillBackground(backgroundTileset);

    // 居中文字
    const char* text = "Press Enter to proceed to the next level";
    int textW = MeasureText(text, 40);
    DrawText(text, screenWidth/2 - textW/2, screenHeight/2 - 20, 40, YELLOW);

    // 按 Enter 确认进下一关
    if (IsKeyPressed(KEY_ENTER))
    {
        waitConfirmNextLevel = false;

        // 正式跳关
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
            else { gameWin = true; }
        }
        currentLevel = nextLv;
        currentWave = nextWv;

        int globalSub = 0;
        if (currentLevel == 1) globalSub = currentWave;
        else if (currentLevel == 2) globalSub = 4 + currentWave;
        else globalSub = 8 + currentWave;
        InitWallsBySubLevel(globalSub);
        spawned = 0;
        waveProgress = 0.0f;

        // 玩家回到地图正中心
        px = 800.0f;
        py = 450.0f;

        // 清空敌人 + 子弹（无报错版本）
        for (int i = 0; i < maxEnemies; i++) { enemies[i].alive = false; }
        for (int i = 0; i < 150; i++) bullets[i].alive = false;
    }
    EndDrawing();
    continue;
}
        UpdateMusicStream(bgm);
        float dt = GetFrameTime();
        bool allowShowGameOver = false;
        if (playerDead && deathAnimFrame >= 50)
        {
            allowShowGameOver = true;
        }

        if (gameOver && allowShowGameOver)
        {
            if (IsKeyPressed(KEY_R)) ResetGame();
            BeginDrawing();
            ClearBackground(BLACK);
            DrawWallsAndFillBackground(backgroundTileset);
            DrawText("GAME OVER", screenWidth/2-200, screenHeight/2-50, 60, RED);
            DrawText("Press R to Restart", screenWidth/2-120, screenHeight/2+30, 30, WHITE);
            EndDrawing();
            continue;
        }

        if (gameOver)
        {
            if (playerDead && deathAnimFrame < 50)
            {

            }
            else
            {
                if (IsKeyPressed(KEY_R)) {
                    heldItem = ITEM_NONE;
                    ResetGame();
                }
                BeginDrawing();
                ClearBackground(BLACK);
                DrawText("GAME OVER", screenWidth/2-200, screenHeight/2-50, 60, RED);
                DrawText("Press R to Restart", screenWidth/2-165, screenHeight/2+30, 30, WHITE);
                EndDrawing();
                continue;
            }
        }

        if (gameWin)
        {
            if (IsKeyPressed(KEY_R)) {
                heldItem = ITEM_NONE;
                ResetGame();
            }
            BeginDrawing();
            ClearBackground(BLACK);
            DrawWallsAndFillBackground(backgroundTileset);
            DrawText("YOU WIN!", screenWidth/2-180, screenHeight/2-50, 60, GREEN);
            DrawText("Press R to Restart", screenWidth/2-120, screenHeight/2+30, 30, WHITE);
            EndDrawing();
            continue;
        }

        UpdateWaveProgress(dt);
        UpdatePlayer(dt);
        UpdateBullets(dt);
        UpdateDropItems(dt);
        UpdateBuffs(dt);
        SpawnEnemy();
        UpdateEnemies(dt);
        if (IsKeyPressed(KEY_SPACE)) UseItemBySpace();
        BeginDrawing();
        ClearBackground(BLACK);

        DrawWallsAndFillBackground(backgroundTileset);

        DrawRectangle(0, 0, screenWidth, 10, DARKGRAY);
        DrawRectangle(0, 0, screenWidth * waveProgress, 10, YELLOW);

        DrawPlayer();
        DrawBullets();
        DrawEnemies();
        DrawRectangle(0, screenHeight - 100, screenWidth, 100, BLACK);
        DrawHUD();
        DrawDropItems();
        DrawHeldItemUI();
        DrawScore();
        DrawEquipUI();
        EndDrawing();
    }

    UnloadMusicStream(bgm);
    CloseAudioDevice();
    UnloadTexture(backgroundTileset);
    CloseWindow();

    return 0;
}