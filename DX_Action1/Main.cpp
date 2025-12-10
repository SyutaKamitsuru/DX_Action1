#include "DxLib.h"
#include <iostream>

#include "global.h"
#include "Game.h"



static	char	keyBufOn[256];
// ステート
enum
{
	ID_TITLE,	// タイトル画面
	ID_GAME,	// ゲーム画面
	ID_OVER,	// ゲームオーバー画面
};

static	int		stateID;



// タイトル画面に切り替える処理
static	void	main_StartTitle()
{
	stateID = ID_TITLE;
//	title_init();
}


// ゲーム画面に切り替える処理
static	void	main_StartGame()
{
	stateID = ID_GAME;
	game_init();
}






int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	char	keyBufNew[256] = { 0 };		// 今のバッファの状態
	char	keyBufOld[256] = { 0 };		// ひとつ前のバッファの状態

	srand(time(NULL));

	SetGraphMode(SCREEN_X_SIZE, SCREEN_Y_SIZE, 32);
	ChangeWindowMode(TRUE);
	SetWaitVSyncFlag(FALSE);

	if (DxLib_Init() == -1)			// ＤＸライブラリ初期化処理
	{
		return -1;					// エラーが起きたら直ちに終了
	}

	SetFontSize(40);

	SetDrawScreen(DX_SCREEN_BACK);


	// 初期化
	main_StartTitle();
	main_StartGame();

	while (1)
	{
		LONGLONG	lastTime = GetNowHiPerformanceCount();

		ProcessMessage();
		if (CheckHitKey(KEY_INPUT_ESCAPE) != 0)
		{
			break;
		}

		ClearDrawScreen();

		// キー入力のチェック
		GetHitKeyStateAll(keyBufNew);
		for (int i = 0; i < 256; i++)
		{
			if ((keyBufNew[i] != 0) && (keyBufOld[i] == 0))
			{
				keyBufOn[i] = 1;
			}
			else
			{
				keyBufOn[i] = 0;
			}
			keyBufOld[i] = keyBufNew[i];
		}



		switch (stateID)
		{
		case ID_TITLE:
#if 0
			if (title_update() == true)
			{
				main_StartGame();
			}
			title_view();
#endif
			break;

		case ID_GAME:
			if (game_update() == true)
			{
				main_StartTitle();
			}
			game_view();
			break;
		}


		// 32 640x480
		//DrawBox(300, 300, 300 + 32, 300 + 32, GetColor(255, 255, 255), TRUE);
		// 40 800x600
		//DrawBox(300, 300, 300 + 40, 300 + 40, GetColor(255, 255, 255), true);

		ScreenFlip();

		LONGLONG nowTime = GetNowHiPerformanceCount();

		do
		{
			lastTime += 16666;
		}while (lastTime < nowTime);

		int waitTime = (int)((lastTime - nowTime) / 1000);
		if (waitTime > 0)
		{
			WaitTimer(waitTime);
		}
	}



	DxLib_End();                // ＤＸライブラリ使用の終了処理

	return 0;                // ソフトの終了 

}



// ONされたキーを返す
char	CheckHitKeyOn(int idx)
{
	if (idx < 256)
	{
		return	keyBufOn[idx];
	}

	return	0;
}


// 当たり判定
bool	HitCheck(int ax,		// キャラAのX座標
	int ay,		// キャラAのY座標
	int asx,	// キャラAのXサイズ
	int asy,	// キャラAのYサイズ
	int bx, int by, int bsx, int bsy)
{
	// AXの右 が BXの左 より小さければfalseで抜ける
	if ((ax + asx / 2) < (bx - bsx / 2))
	{
		return	false;	// 偽（当たってない）
	}

	// AXの左 が BXの右 より大きければfalseで抜ける
	if ((ax - asx / 2) > (bx + bsx / 2))
	{
		return	false;	// 偽（当たってない）
	}


	if ((ay + asy / 2) < (by - bsy / 2))
	{
		return	false;	// 偽（当たってない）
	}


	if ((ay - asy / 2) > (by + bsy / 2))
	{
		return	false;	// 偽（当たってない）
	}


	return	true;	// 真（当たった）
}


