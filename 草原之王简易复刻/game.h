#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include <cmath>
#include <cstdlib>
extern const float OFFSET_X;
extern const float OFFSET_Y;
extern const int GAME_AREA_W;
extern const int GAME_AREA_H;
const int screenWidth   = 1600;
const int screenHeight  = 1000;
const int WALL_THICK    = 20;
// 子弹伤害
#define BULLET_DAMAGE 10
struct Bullet
{
    float x, y;
    float dx, dy;
    bool alive;
};
enum EquipType {
    EQUIP_GUN,
    EQUIP_BULLET,
    EQUIP_SHOE
};

extern int gunLevel;
extern int bulletLevel;
extern int shoeLevel;

void DrawEquipUI();
void UpgradeEquip(EquipType type);
struct Enemy
{
    float x, y;
    float speed;
    bool alive;
    int type;
    int hp;  
};
extern Music bgm;
extern Rectangle allWalls[];
extern int totalWalls;
extern float px, py;
extern int lives;
extern bool gameOver;
extern bool gameWin;
extern int currentLevel;
extern int currentWave;
extern Enemy enemies[];
extern int maxEnemies;
extern Bullet bullets[];
extern bool waitConfirmNextLevel;
extern float waveProgress;
extern float waveDuration;
extern Texture2D backgroundTileset;

extern bool playerDead;
extern int deathAnimFrame;
extern float deathFreezeTimer;

void InitWallsBySubLevel(int sub);
void UpdatePlayer(float dt);
void DrawPlayer();
void UpdateEnemies(float dt);
void DrawEnemies();
void SpawnEnemy();
void UpdateBullets(float dt);
void DrawBullets();

bool CheckCollisionWithWalls_Player(Rectangle rec);
bool CheckCollisionWithWalls_Enemy(Rectangle rec);
void DrawWallsAndFillBackground(Texture2D tileset);

void DrawHUD();
void UpdateWaveProgress(float dt);
extern int spawned;
// ====================== 道具系统（支持叠加） ======================
enum ItemType {
    ITEM_NONE,
    ITEM_HEAL,
    ITEM_8WAY,
    ITEM_FAST_FIRE,
    ITEM_FAST_MOVE,
    ITEM_SPREAD
};

struct DropItem {
    bool active;
    ItemType type;
    float x, y;
    float timer;
};

struct ActiveBuff {
    bool eightWay;       // 8向子弹
    bool fastFire;       // 3倍射速
    bool fastMove;       // 2倍移速
    bool spread;         // 15°散射
    float eightWayTimer;
    float fastFireTimer;
    float fastMoveTimer;
    float spreadTimer;
};

#define MAX_DROP_ITEMS 10
extern DropItem dropItems[MAX_DROP_ITEMS];
extern ItemType heldItem;
extern ActiveBuff buffs;

void InitItems();
void TryDropItem(float x, float y);
void UpdateDropItems(float dt);
void DrawDropItems();
void DrawHeldItemUI();
void UseItemBySpace();
void UpdateBuffs(float dt);
// 积分系统
extern int score;
void DrawScore();
// 升级界面变量
extern bool inUpgrade;        // 是否在升级界面
extern bool waitUpgrade;      // 是否等待升级完成
extern bool levelCompleted;   // 标记：当前关卡已打完，等待处理
extern int upgradeSelect;

void CheckUpgrade();
void GoNextLevelOrWave();
#endif