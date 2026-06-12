#pragma once
#ifndef PLAYFIELD_H
#define PLAYFIELD_H

//class CFieldTile;								// forward class declaration
#include "fieldTile.h"

#define PLAYFIELD_HEIGHT 16
#define PLAYFIELD_WIDTH  15

class CPlayField
{
	enum states{ BLANK_TILE = 0, 
		   TILE_1, TILE_2, TILE_3, TILE_4,
		   TILE_5, TILE_6, TILE_7, TILE_8, TILE_9,
		   BOMB_TILE, REDBOMB_TILE, FLAG_TILE, COVER_TILE};

public:
	CPlayField(void);
	~CPlayField(void);
	void removeTiles(int x, int y);
	void reset(void);
	void scrambleField(int numBombs);
	void showAllBombs();
	bool checkWin(void);
	bool init();
	void draw(HDC* pDC);
	void LMouseButton(POINT point, bool isDown,bool outOfScope);
	void RMouseButton(POINT point);

	inline bool isFoundBomb() { return m_foundBomb; }

private:
	int m_fieldWidth;							// num tiles X
	int m_fieldHeight;							// num tiles Y
	int m_numMaxBombs;							// number of bombs max
	HBITMAP tileBitmap;
	
	int m_curDownTileX;
	int m_curDownTileY;

	bool m_foundBomb;							// did we find a bomb yet?

	CFieldTile playFieldArray[PLAYFIELD_WIDTH][PLAYFIELD_HEIGHT];
};

#endif