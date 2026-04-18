#include <stdio.h>
#include "raylib.h"
#include <math.h>
#include <stdlib.h>
//宏定义区
#define WINDOW_WIDTH  1280
#define WINDOW_HEIGHT 1024
#define R 21.5
#define MAX_CHESS 19//行和列的最大棋子数
#define SMALL_LIMIT 51.2
#define BIG_LIMIT 972.8
//数据结构定义区
typedef struct
{
	Vector2 pos;
	char color;//'b'代表黑色，'w'代表白色
}Chess;
//全局变量定义区
bool is_game_over = false;
int m = 0, n = 0;//数组中与棋盘对应位置的索引
char current_round = '\0';//当前回合，'b'代表黑色，'w'代表白色
//函数声明区
void board_init(Texture2D boardtex);
void chess_init(Chess chess[][MAX_CHESS]);
void collect_pos(Chess chess[][MAX_CHESS], char c1, char c2);
void chess_collect(Chess chess[][MAX_CHESS], Sound sound);
void chess_set(Chess chess[][MAX_CHESS], Texture2D black_tex, Texture2D white_tex);
bool is_win(Chess chess[][MAX_CHESS], char c);
void start(Texture2D tex1, Texture2D tex2);
void restart(Chess chess[][MAX_CHESS], Texture2D tex1, Texture2D tex2);
void regret(Chess chess[][MAX_CHESS], Texture2D tex1, Texture2D tex2);
void Exit(Texture2D tex1, Texture2D tex2);
//主函数
int main()
{
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "pentagone");
	InitAudioDevice();
	SetTargetFPS(90);
	Chess chess[MAX_CHESS][MAX_CHESS];
	chess_init(chess);//初始化棋子数组
	current_round = 'b';
	Image whiteimg = LoadImage("white.png");
	Image blackimg = LoadImage("black.png");
	Image boardimg = LoadImage("ChessBoard.png");
	Image Bwinimg = LoadImage("blackWin.jpg");
	Image WHwinimg = LoadImage("whiteWin.jpg");
	Image startimg = LoadImage("start.jpg");
	Image restartimg = LoadImage("restart.jpg");
	Image regretimg = LoadImage("regret.jpg");
	Image exitimg = LoadImage("exit.jpg");
	Image swimg = LoadImage("s1.jpg");
	Image rswimg = LoadImage("rs1.jpg");
	Image rgwimg = LoadImage("rg1.jpg");
	Image ewimg = LoadImage("e1.jpg");
	Image soimg = LoadImage("s2.jpg");
	Image rsoimg = LoadImage("rs2.jpg");
	Image rgoimg = LoadImage("rg2.jpg");
	Image eoimg = LoadImage("e2.jpg");
	Sound SetSound = LoadSound("SetSound.mp3");
	Texture2D boardtex = LoadTextureFromImage(boardimg);
	Texture2D blacktex = LoadTextureFromImage(blackimg);
	Texture2D whitetex = LoadTextureFromImage(whiteimg);
	Texture2D Bwintex = LoadTextureFromImage(Bwinimg);
	Texture2D WHwintex = LoadTextureFromImage(WHwinimg);
	Texture2D starttex = LoadTextureFromImage(startimg);
	Texture2D restarttex = LoadTextureFromImage(restartimg);
	Texture2D regrettex = LoadTextureFromImage(regretimg);
	Texture2D exittex = LoadTextureFromImage(exitimg);
	Texture2D swtex = LoadTextureFromImage(swimg);
	Texture2D rswtex = LoadTextureFromImage(rswimg);
	Texture2D rgwtex = LoadTextureFromImage(rgwimg);
	Texture2D ewtex = LoadTextureFromImage(ewimg);
	Texture2D sotex = LoadTextureFromImage(soimg);
	Texture2D rsotex = LoadTextureFromImage(rsoimg);
	Texture2D rgotex = LoadTextureFromImage(rgoimg);
	Texture2D eotex = LoadTextureFromImage(eoimg);
	while (!WindowShouldClose()) {
		chess_collect(chess, SetSound);
		BeginDrawing();
		ClearBackground(BROWN);
		board_init(boardtex);
		DrawTexture(starttex, 1066, 51.2, WHITE);
		DrawTexture(restarttex, 1066, 256, WHITE);
		DrawTexture(regrettex, 1066, 460.8, WHITE);
		DrawTexture(exittex, 1066, 665.6, WHITE);
		chess_set(chess, blacktex, whitetex);
		start(sotex, swtex);
		restart(chess, rsotex, rswtex);
		regret(chess, rgotex, rgwtex);
		Exit(eotex, ewtex);
		if (is_win(chess, 'b') == true && is_game_over == true) {
			DrawTexture(Bwintex, 256, 358, WHITE);
		}
		else if (is_win(chess, 'w') == true && is_game_over == true) {
			DrawTexture(WHwintex, 256, 358, WHITE);
		}
		EndDrawing();
	}
	UnloadImage(whiteimg);
	UnloadImage(blackimg);
	UnloadImage(boardimg);
	UnloadImage(Bwinimg);
	UnloadImage(WHwinimg);
	UnloadImage(startimg);
	UnloadImage(restartimg);
	UnloadImage(regretimg);
	UnloadImage(exitimg);
	UnloadTexture(boardtex);
	UnloadTexture(blacktex);
	UnloadTexture(whitetex);
	UnloadTexture(Bwintex);
	UnloadTexture(WHwintex);
	UnloadTexture(starttex);
	UnloadTexture(restarttex);
	UnloadTexture(regrettex);
	UnloadTexture(exittex);
	UnloadTexture(swtex);
	UnloadTexture(rswtex);
	UnloadTexture(rgwtex);
	UnloadTexture(ewtex);
	UnloadTexture(sotex);
	UnloadTexture(rsotex);
	UnloadTexture(rgotex);
	UnloadTexture(eotex);
	UnloadSound(SetSound);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}
//函数定义区
void board_init(Texture2D boardtex)
{
	DrawTexture(boardtex, 0, 0, WHITE);
}
void chess_init(Chess chess[][MAX_CHESS])
{
	for (int i = 0; i < MAX_CHESS; i++) {
		for (int j = 0; j < MAX_CHESS; j++) {
			chess[i][j].pos = (Vector2){ 0, 0 };
			chess[i][j].color = '\0';
		}
	}
}
void collect_pos(Chess chess[][MAX_CHESS], char c1, char c2)
{
	const float len = 51.2;//一个格子的长度
	const float half = 25.6;//半个格子的长度
	float X = 0.0f, Y = 0.0f;//对齐后的坐标
	X = roundf((GetMousePosition().x - SMALL_LIMIT) / len) * len + SMALL_LIMIT;
	Y = roundf((GetMousePosition().y - SMALL_LIMIT) / len) * len + SMALL_LIMIT;
	m = roundf((X - SMALL_LIMIT) / len);
	n = roundf((Y - SMALL_LIMIT) / len);
	if (m >= 0 && n >= 0 && m < MAX_CHESS && n < MAX_CHESS) {
		if (chess[m][n].pos.x == 0 && chess[m][n].pos.y == 0) {//如果没有棋子就存入坐标
			chess[m][n].pos.x = X;
			chess[m][n].pos.y = Y;
			chess[m][n].color = c1;
			current_round = c2;
		}
	}
}
void chess_collect(Chess chess[][MAX_CHESS], Sound sound)
{
	if (is_game_over == true) return;
	if (GetMousePosition().x >= SMALL_LIMIT && GetMousePosition().x <= BIG_LIMIT) {//如果x在棋盘内
		if (GetMousePosition().y >= SMALL_LIMIT && GetMousePosition().y <= BIG_LIMIT) {//如果y在棋盘内
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {//如果按下鼠标左键
				PlaySound(sound);
				if (current_round == 'b') {
					collect_pos(chess, 'b', 'w');
				}
				else if (current_round == 'w') {
					collect_pos(chess, 'w', 'b');
				}
			}
		}
	}
}
void chess_set(Chess chess[][MAX_CHESS], Texture2D black_tex, Texture2D white_tex)
{
	for (int i = 0; i < MAX_CHESS; i++) {
		for (int j = 0; j < MAX_CHESS; j++){
			if (chess[i][j].pos.x != 0 && chess[i][j].pos.y != 0 && chess[i][j].color == 'b') {
				DrawTexture(black_tex, chess[i][j].pos.x - R, chess[i][j].pos.y - R, WHITE);
			}
			else if (chess[i][j].pos.x != 0 && chess[i][j].pos.y != 0 && chess[i][j].color == 'w') {
				DrawTexture(white_tex, chess[i][j].pos.x - R, chess[i][j].pos.y - R, WHITE);
			}
		}
	}
}
bool is_win(Chess chess[][MAX_CHESS], char c)
{
	if (is_game_over == true) return;
	for (int i = 0; i < MAX_CHESS; i++) {
		for (int j = 0; j < MAX_CHESS; j++) {//遍历棋盘
			int direction[4] = { 0 };
			if (chess[i][j].pos.x != 0 && chess[i][j].pos.y != 0 && chess[i][j].color == c) {//如果该位置有棋子
				for (int k = 0; k < 5; k++) {
					if (j + 4 < MAX_CHESS) {//检查该棋子右面是否连接四个棋子
						if (chess[i][j + k].pos.x != 0 && chess[i][j + k].pos.y != 0 && chess[i][j + k].color == c) {
							direction[0]++;
						}
					}
					if (i + 4 < MAX_CHESS && j + 4 < MAX_CHESS) {//检查该棋子右下是否连接四个棋子
						if (chess[i + k][j + k].pos.x != 0 && chess[i + k][j + k].pos.y != 0 && chess[i + k][j + k].color == c) {
							direction[1]++;
						}
					}
					if (i + 4 < MAX_CHESS) {//检查该棋子下面是否连接四个棋子
						if (chess[i + k][j].pos.x != 0 && chess[i + k][j].pos.y != 0 && chess[i + k][j].color == c) {
							direction[2]++;
						}
					}
					if (i + 4 < MAX_CHESS && j >=4) {//检查该棋子左下是否连接四个棋子
						if (chess[i + k][j - k].pos.x !=0 && chess[i + k][j - k].pos.y != 0 && chess[i + k][j - k].color == c) {
							direction[3]++;
						}
					}
				}
			}
			for (int m = 0; m < 4; m++) {
				if (direction[m] == 5) {
					is_game_over = true;
					return true;
				}
			}
		}
	}
	return false;
}
void start(Texture2D tex1, Texture2D tex2)
{
	if (GetMousePosition().x >= 1066 && GetMousePosition().x <= 1238) {
		if (GetMousePosition().y >= 51.2 && GetMousePosition().y <= 145.2) {
			DrawTexture(tex1, 1066, 51.2, WHITE);
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				DrawTexture(tex2, 1066, 51.2, WHITE);
				is_game_over = false;
			}
		}
	}
}
void restart(Chess chess[][MAX_CHESS], Texture2D tex1, Texture2D tex2)
{
	if (GetMousePosition().x >= 1066 && GetMousePosition().x <= 1238) {
		if (GetMousePosition().y >= 256 && GetMousePosition().y <= 350) {
			DrawTexture(tex1, 1066, 256, WHITE);
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				DrawTexture(tex2, 1066, 256, WHITE);
				is_game_over = false;
				current_round = 'b';
				for (int i = 0; i < MAX_CHESS; i++) {
					for (int j = 0; j < MAX_CHESS; j++) {
						if (chess[i][j].pos.x != 0 && chess[i][j].pos.y != 0) {
							chess[i][j].pos.x = 0;
							chess[i][j].pos.y = 0;
						}
					}
				}
			}
		}
	}
}
void regret(Chess chess[][MAX_CHESS], Texture2D tex1, Texture2D tex2)
{
	if (GetMousePosition().x >= 1066 && GetMousePosition().x <= 1238) {
		if (GetMousePosition().y >= 460.8 && GetMousePosition().y <= 554.8) {
			DrawTexture(tex1, 1066, 460.8, WHITE);
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				DrawTexture(tex2, 1066, 460.8, WHITE);
				if (current_round == 'b') {
					chess[m][n].pos.x = 0;
					chess[m][n].pos.y = 0;
					current_round = 'w';
				}
				else if (current_round == 'w') {
					chess[m][n].pos.x = 0;
					chess[m][n].pos.y = 0;
					current_round = 'b';
				}
			}
		}
	}
}
void Exit(Texture2D tex1, Texture2D tex2)
{
	if (GetMousePosition().x >= 1066 && GetMousePosition().x <= 1238) {
		if (GetMousePosition().y >= 665.6 && GetMousePosition().y <= 759.6) {
			DrawTexture(tex1, 1066, 665.6, WHITE);
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				DrawTexture(tex2, 1066, 665.6, WHITE);
				exit(EXIT_SUCCESS);
			}
		}
	}
}