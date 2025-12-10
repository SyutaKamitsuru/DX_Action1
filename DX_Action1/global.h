#pragma once


// 画面サイズの定義
#define	SCREEN_X_SIZE	(640)
#define	SCREEN_Y_SIZE	(480)


// 全体の時間
#define	SEC(a)			((int)(a*60))



// ONされたキーを返す
char	CheckHitKeyOn(int idx);


// 当たり判定
bool	HitCheck(int ax, int ay, int asx, int asy,
				 int bx, int by, int bsx, int bsy );

