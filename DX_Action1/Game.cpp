#include "Game.h"
#include "Background.h"
#include "Player.h"
#include "DxLib.h"



// ‰Šú‰»‚·‚éŠÖ”
void	game_init(void)
{
	background_init();
	player_init();
}


// •\¦‚·‚éŠÖ”
void	game_view(void)
{
	background_view();
	player_view();
}


// ˆ—‚·‚éŠÖ”
bool	game_update(void)
{
	background_update();
	player_update();

	return false;
}

