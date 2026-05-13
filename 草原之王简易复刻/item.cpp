#include "game.h"

DropItem dropItems[MAX_DROP_ITEMS];
ItemType heldItem = ITEM_NONE;
ActiveBuff buffs = { 0 };

// 5个道具素材：x,y,16,16
Rectangle itemTex[5] = {
    { 94, 160, 16, 16 },    // 1.加血
    { 175, 160, 16, 16 },   // 2.八向
    { 191, 160, 16, 16 },   // 3.射速
    { 239, 160, 16, 16 },   // 4.移速
    { 255, 160, 16, 16 }    // 5.散射
};

void InitItems() {
    for (int i = 0; i < MAX_DROP_ITEMS; i++) {
        dropItems[i].active = false;
    }
    heldItem = ITEM_NONE;
    buffs = { 0 };
}

// 敌人死亡 7% 掉落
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

// 更新掉落道具
void UpdateDropItems(float dt) {
    for (int i = 0; i < MAX_DROP_ITEMS; i++) {
        if (!dropItems[i].active) continue;
        dropItems[i].timer += dt;
        if (dropItems[i].timer >= 10.0f) {
            dropItems[i].active = false;
            continue;
        }
        // 拾取判定
        Rectangle itemRec = { dropItems[i].x, dropItems[i].y, 16, 16 };
        Rectangle playerRec = { px, py, 24, 24 };
        if (CheckCollisionRecs(itemRec, playerRec)) {
            ItemType t = dropItems[i].type;
            dropItems[i].active = false;

            if (t == ITEM_HEAL) {
                lives++; // 自动加血
            } else {
                if (heldItem == ITEM_NONE) heldItem = t;
            }
        }
    }
}

// 绘制掉落道具
void DrawDropItems() {
    for (int i = 0; i < MAX_DROP_ITEMS; i++) {
        if (!dropItems[i].active) continue;

        // 最后2秒闪烁
        bool isLast2Sec = (10.0f - dropItems[i].timer) <= 2.0f;
        bool show = true;
        if (isLast2Sec) {
            show = ((int)(GetTime() * 5) % 2 == 0);
        }
        if (!show) continue;

        // ✅ 这里现在 100% 用上面正确的 itemTex 显示
        int idx = dropItems[i].type - 1;
        DrawTexturePro(backgroundTileset,
            itemTex[idx],  // 已统一！不再错
            { dropItems[i].x - 24, dropItems[i].y - 24, 64, 64 },
            { 0, 0 }, 0.0f, WHITE);
    }
}

// 绘制手持道具（240,920 放大4倍）
void DrawHeldItemUI() {
    if (heldItem == ITEM_NONE) return;
    int idx = heldItem - 1;
    DrawTexturePro(backgroundTileset,
        itemTex[idx],
        { 240, 920, 64, 64 }, // 放大4倍
        { 0,0 }, 0.0f, WHITE
    );
}

// 空格使用（支持叠加）
void UseItemBySpace() {
    if (heldItem == ITEM_NONE) return;

    if (heldItem == ITEM_8WAY) {
        buffs.eightWay = true;
        buffs.eightWayTimer = 10.0f;
    }
    else if (heldItem == ITEM_FAST_FIRE) {
        buffs.fastFire = true;
        buffs.fastFireTimer = 10.0f;
    }
    else if (heldItem == ITEM_FAST_MOVE) {
        buffs.fastMove = true;
        buffs.fastMoveTimer = 10.0f;
    }
    else if (heldItem == ITEM_SPREAD) {
        buffs.spread = true;
        buffs.spreadTimer = 10.0f;
    }
    heldItem = ITEM_NONE;
}

// 更新所有buff时长（叠加互不影响）
void UpdateBuffs(float dt) {
    if (buffs.eightWay) {
        buffs.eightWayTimer -= dt;
        if (buffs.eightWayTimer <= 0) buffs.eightWay = false;
    }
    if (buffs.fastFire) {
        buffs.fastFireTimer -= dt;
        if (buffs.fastFireTimer <= 0) buffs.fastFire = false;
    }
    if (buffs.fastMove) {
        buffs.fastMoveTimer -= dt;
        if (buffs.fastMoveTimer <= 0) buffs.fastMove = false;
    }
    if (buffs.spread) {
        buffs.spreadTimer -= dt;
        if (buffs.spreadTimer <= 0) buffs.spread = false;
    }
}