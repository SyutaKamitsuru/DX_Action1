#pragma once
#include "Player.h"
#include "DxLib.h"
#include "global.h"



// 自キャラパーツのサイズ
#define    CHAR01_X_SIZE    40
#define    CHAR01_Y_SIZE    40

#define    DECIMAL            1000    // 固定小数の桁数？

#define DEF_X_SPEED      2500       // 移動速度
#define DEF_Y_SPEED      1000

#define DEF_DECELERATION    200

#define LIMIT_LEFT      (CHAR01_X_SIZE/2) * DECIMAL
#define LIMIT_RIGHT     (SCREEN_X_SIZE-(CHAR01_X_SIZE/2)) * DECIMAL

enum
{
    ID_CHAR01_STOP,        // 正面待機        #define ID_CHAR01_STOP        0
    ID_CHAR01_ATTACK,      // 攻撃            #define ID_CHAR01_ATTACK    1
    ID_CHAR01_WIN,         // 勝ち
    ID_CHAR01_LOSE,        // 負け
    ID_CHAR01_JUMP,        // 正面ジャンプ
    ID_CHAR01_S_JUMP,      // 横ジャンプ
    ID_CHAR01_FALL,        // 正面落下
    ID_CHAR01_S_FALL,      // 横落下
    ID_CHAR01_WALK_01,     // 横歩き1
    ID_CHAR01_WALK_02,     // 横歩き2
    ID_CHAR01_WALK_03,     // 横歩き3
    ID_CHAR01_WALK_04,     // 横歩き4
    ID_CHAR01_MAX          //                #define ID_CHAR01_MAX        12
};

// ステータス
enum
{
    ID_STATUS_STOP,     // 何もできない
    ID_STATUS_MOVE,     // 通常移動
    ID_STATUS_JUMP      // ジャンプ
};

enum
{
    KEY_NONE,
    KEY_A,
    KEY_D
};

static int handle_char01[ID_CHAR01_MAX];

// 変数
static int status;
static int x_position;  // X座標
static int y_position;  // Y座標
static int x_speed;     // Xの移動速度
static int y_speed;     // Yの移動速度
static int lastKey = KEY_NONE;
static int prevKeyA = 0;            // 前フレームのAキー状態
static int prevKeyD = 0;            // 前フレームのDキー状態


void	player_init(void)
{
	LoadDivGraph("tile_char01_40x40.png", ID_CHAR01_MAX, 4, 3,
        CHAR01_X_SIZE, CHAR01_Y_SIZE, handle_char01);

    // 初期設定
    status = ID_STATUS_STOP;
    x_position = (SCREEN_X_SIZE / 2) * DECIMAL;
    y_position = (SCREEN_Y_SIZE - (CHAR01_Y_SIZE * 2)) * DECIMAL;
    x_speed = 0;
    y_speed = 0;
}

void	player_view(void)
{
    DrawGraph((x_position / DECIMAL) -(CHAR01_X_SIZE/2), y_position / DECIMAL, handle_char01[ID_CHAR01_WALK_01], true);
}

void	player_update(void)
{
    int currentKeyA = CheckHitKey(KEY_INPUT_A);
    int currentKeyD = CheckHitKey(KEY_INPUT_D);

    // 新しくキーが押された瞬間を検出
    if (currentKeyA && !prevKeyA)
    {
        lastKey = KEY_A;
    }
    if (currentKeyD && !prevKeyD)
    {
        lastKey = KEY_D;
    }

    // キー入力処理
    switch (status)
    {
    case ID_STATUS_STOP:
        // キーが押されたら移動状態へ
        if (currentKeyA || currentKeyD)
        {
            status = ID_STATUS_MOVE;
        }
        else if (x_speed != 0)
        {
            if (x_speed > 0)
            {
                x_speed -= DEF_DECELERATION;
                if (x_speed < 0)
                {
                    x_speed = 0;
                }
            }
            else
            {
                x_speed += DEF_DECELERATION;
                if (x_speed > 0)
                {
                    x_speed = 0;
                }
            }
        }
        break;

    case ID_STATUS_MOVE:
        // 両方のキーが離されたら停止
        if (!currentKeyA && !currentKeyD)
        {
            status = ID_STATUS_STOP;
            //x_speed = 0;
            lastKey = KEY_NONE;
        }
        break;

    case ID_STATUS_JUMP:
        break;
    }

    // 移動速度の計算
    if (status == ID_STATUS_MOVE)
    {
        // 両方押されている場合は最後に押されたキーを優先
        if (currentKeyA && currentKeyD)
        {
            x_speed = (lastKey == KEY_A) ? -DEF_X_SPEED : DEF_X_SPEED;
        }
        // Aキーのみ
        else if (currentKeyA)
        {
            x_speed = -DEF_X_SPEED;
        }
        // Dキーのみ
        else if (currentKeyD)
        {
            x_speed = DEF_X_SPEED;
        }
    }

    // 前フレームのキー状態を保存
    prevKeyA = currentKeyA;
    prevKeyD = currentKeyD;



    // 移動処理
    switch (status)
    {
        case ID_STATUS_STOP:
            x_position += x_speed;
            break;
        case ID_STATUS_MOVE:
            x_position += x_speed;
            break;
        case ID_STATUS_JUMP:
            break;
    }
    if (x_position < LIMIT_LEFT)
    {
        x_position = LIMIT_LEFT;
    }
    if (x_position > LIMIT_RIGHT)
    {
        x_position = LIMIT_RIGHT;
    }

}




