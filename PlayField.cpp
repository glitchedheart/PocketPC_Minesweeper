#include "StdAfx.h"
#include "FieldTile.h"
#include "playfield.h"
#include "resource.h"

#define MENUBAR_HEIGHT 26

extern HINSTANCE hMainInstance;

CPlayField::CPlayField(void)
{
	m_fieldWidth = PLAYFIELD_WIDTH;
	m_fieldHeight = PLAYFIELD_HEIGHT;
	m_numMaxBombs = 0;
	m_curDownTileX = -1;
	m_curDownTileY = -1;
	m_foundBomb = false;						// we haven't found the bomb yet
}

CPlayField::~CPlayField(void)
{
}

/***********************************************************
* init
* initialize the playfield
***********************************************************/
bool CPlayField::init()
{	
	// load in the tile graphic
	tileBitmap = LoadBitmap(hMainInstance, MAKEINTRESOURCE(IDB_BITMAP1));
	
	return true;
}

/***********************************************************
* draw
* draw the playfield
***********************************************************/
void CPlayField::draw(HDC* pDC)
{
	// create a temp context
	HDC tileDC = CreateCompatibleDC(*pDC);
	// select the bitmap into the device context
	SelectObject(tileDC, tileBitmap);
	
	// draw the playfield
	for (int y=0; y<m_fieldHeight; y++)
	{
		for (int x=0; x<m_fieldWidth; x++)
		{
			if (playFieldArray[x][y].getHilite())
				BitBlt(*pDC, x*16, y*16+MENUBAR_HEIGHT, 16, 16, tileDC, (BLANK_TILE * 16), 0, SRCCOPY);
			else if (playFieldArray[x][y].isFlagged())
				BitBlt(*pDC,x*16, y*16+MENUBAR_HEIGHT, 16, 16, tileDC, (FLAG_TILE * 16), 0, SRCCOPY); 
			else if (playFieldArray[x][y].isCovered())
				BitBlt(*pDC,x*16, y*16+MENUBAR_HEIGHT, 16, 16, tileDC, (COVER_TILE * 16), 0, SRCCOPY); 
			else
				BitBlt(*pDC,x*16, y*16+MENUBAR_HEIGHT, 16, 16, tileDC, (playFieldArray[x][y].getType() * 16), 0, SRCCOPY); 
		}
	}
	// remove the temp device context
	DeleteDC(tileDC);
}

/***********************************************************
* RMouseButton
* handle the right mouse button
***********************************************************/
void CPlayField::RMouseButton(POINT point)
{
	// get the tile we are over
	int tileX;
	int tileY;

	tileX = point.x/16;
	tileY = point.y/16;

	
	if (!playFieldArray[tileX][tileY].isCovered())
		return;

	// if this tile is flagged, unflag it
	if (playFieldArray[tileX][tileY].isFlagged())
	{
		playFieldArray[tileX][tileY].setFlagged(false);
	}
	// else flag the tile
	else
	{
		playFieldArray[tileX][tileY].setFlagged(true);
	}
}

/***********************************************************
* LMouseButton
* Handle the left mouse button
***********************************************************/
void CPlayField::LMouseButton(POINT point, bool isDown, bool outOfScope)
{
	// get the tile we are over
	static int tileX;
	static int tileY;

	tileX = point.x/16;
	tileY = point.y/16;

	// mouse is out of scope
	if (outOfScope)	
	{
		tileX = m_curDownTileX;
		tileY = m_curDownTileY;
		m_curDownTileX = -1;
		m_curDownTileY = -1;
	}

	// if this flagged, don't do anything
	if (playFieldArray[tileX][tileY].isFlagged())
		return;
	
	// if this is not the same tile as before
	else if ((isDown) && ((tileX != point.x/16) || (tileY != point.y/16)))
	{
		playFieldArray[tileX][tileY].setHilite(false);
		tileX = point.x/16;
		tileY = point.y/16;

		m_curDownTileX = tileX;
		m_curDownTileY = tileY;

		return;
	}
	// mouse is popping up
	else if (!isDown)
	{
		if (!(playFieldArray[tileX][tileY].isCovered()))
		{
			playFieldArray[tileX][tileY].setHilite(isDown);	
			return;
		}

		// turn off the hilite
		playFieldArray[tileX][tileY].setHilite(false);

		// set to the new tile
		tileX = point.x/16;
		tileY = point.y/16;

		// reset the down tile
		m_curDownTileX = -1;
		m_curDownTileY = -1;

		// uncover the square
		playFieldArray[tileX][tileY].setCovered(false);

		if (playFieldArray[tileX][tileY].getType() == BOMB_TILE)
		{
			playFieldArray[tileX][tileY].setType(REDBOMB_TILE);
			m_foundBomb = true;
		}
		removeTiles(tileX, tileY);
	}	
}

/***********************************************************
* removeTiles
* recursive function to remove the surrounding tiles
***********************************************************/
void CPlayField::removeTiles(int x, int y)
{
	//top
	if (y>0) {
		if ((playFieldArray[x][y-1].isCovered()) && (playFieldArray[x][y-1].getType() < BOMB_TILE) && (!playFieldArray[x][y-1].isFlagged()))
		{
			playFieldArray[x][y-1].setCovered(false);
			if (!((playFieldArray[x][y-1].getType() >= TILE_1) && (playFieldArray[x][y-1].getType() <= TILE_9)))
				removeTiles(x, y-1);			
		}		
	}
	//top left
	if ((x>0)&&(y>0)) {
		if ((playFieldArray[x-1][y-1].isCovered()) && (playFieldArray[x-1][y-1].getType() < BOMB_TILE) && (!playFieldArray[x-1][y-1].isFlagged()))
		{
			playFieldArray[x-1][y-1].setCovered(false);
			if (!((playFieldArray[x-1][y-1].getType() >= TILE_1) && (playFieldArray[x-1][y-1].getType() <= TILE_9)))
				removeTiles(x-1, y-1);			
		}
	}
	//top right
	if ((y>0)&&(x<m_fieldWidth-1)) {
		if ((playFieldArray[x+1][y-1].isCovered()) && (playFieldArray[x+1][y-1].getType() < BOMB_TILE) && (!playFieldArray[x+1][y-1].isFlagged()))
		{
			playFieldArray[x+1][y-1].setCovered(false);
			if (!((playFieldArray[x+1][y-1].getType() >= TILE_1) && (playFieldArray[x+1][y-1].getType() <= TILE_9)))
				removeTiles(x+1, y-1);
		}
	}

	//left
	if (x>0) {
		if ((playFieldArray[x-1][y].isCovered()) && (playFieldArray[x-1][y].getType() < BOMB_TILE) && (!playFieldArray[x-1][y].isFlagged()))
		{
			playFieldArray[x-1][y].setCovered(false);
			if (!((playFieldArray[x-1][y].getType() >= TILE_1) && (playFieldArray[x-1][y].getType() <= TILE_9)))
				removeTiles(x-1, y);			
		}
	}
	//right
	if (x<m_fieldWidth-1) {
		if ((playFieldArray[x+1][y].isCovered()) && (playFieldArray[x+1][y].getType() < BOMB_TILE) && (!playFieldArray[x+1][y].isFlagged()))
		{
			playFieldArray[x+1][y].setCovered(false);
			if (!((playFieldArray[x+1][y].getType() >= TILE_1) && (playFieldArray[x+1][y].getType() <= TILE_9)))
				removeTiles(x+1, y);			
		}
	}
	//bottom
	if (y < m_fieldHeight-1) {
		if ((playFieldArray[x][y+1].isCovered()) && (playFieldArray[x][y+1].getType() < BOMB_TILE) && (!playFieldArray[x][y+1].isFlagged()))
		{
			playFieldArray[x][y+1].setCovered(false);
			if (!((playFieldArray[x][y+1].getType() >= TILE_1) && (playFieldArray[x][y+1].getType() <= TILE_9)))
				removeTiles(x, y+1);			
		}
	}
	//bottom left
	if ((x>0) && (y<m_fieldHeight-1)) {
		if ((playFieldArray[x-1][y+1].isCovered()) && (playFieldArray[x-1][y+1].getType() < BOMB_TILE) && (!playFieldArray[x-1][y+1].isFlagged()))
		{
			playFieldArray[x-1][y+1].setCovered(false);
			if (!((playFieldArray[x-1][y+1].getType() >= TILE_1) && (playFieldArray[x-1][y+1].getType() <= TILE_9)))
				removeTiles(x-1, y+1);
		}		
	}
	//bottom right
	if ((x<m_fieldWidth-1) && (y<m_fieldHeight-1)) {
		if ((playFieldArray[x+1][y+1].isCovered()) && (playFieldArray[x+1][y+1].getType() < BOMB_TILE) && (!playFieldArray[x+1][y+1].isFlagged()))
		{
			playFieldArray[x+1][y+1].setCovered(false);
			if (!((playFieldArray[x+1][y+1].getType() >= TILE_1) && (playFieldArray[x+1][y+1].getType() <= TILE_9)))
				removeTiles(x+1, y+1);
		}		
	}
}

/***********************************************************
* reset
* reset the playing field
***********************************************************/
void CPlayField::reset(void)
{	
	for (int y=0; y<m_fieldHeight; y++)	
		for (int x=0; x<m_fieldWidth; x++)
		{
			playFieldArray[x][y].setType(BLANK_TILE);
			playFieldArray[x][y].reset();			
		}

	m_curDownTileX = -1;
	m_curDownTileY = -1;
	m_foundBomb = false;						// we haven't found the bomb yet
}

bool CPlayField::checkWin(void)
{
	int numFlagged = 0;
	int numIncorrect = 0;
	int numCovered = 0;
	
	for (int y=0; y<m_fieldHeight; y++)
	{
		for (int x=0; x<m_fieldWidth; x++)
		{
			// if this is covered and not a bomb
			if (playFieldArray[x][y].isCovered() && (playFieldArray[x][y].getType() != BOMB_TILE))
				numCovered++;

			// if it is flagged
			if (playFieldArray[x][y].isFlagged())
			{
				numFlagged++;
				if (playFieldArray[x][y].getType() != BOMB_TILE)
				{
					numIncorrect++;
				}
			}
		}
	}
	// actual win
	if ((numFlagged == m_numMaxBombs) && (numIncorrect == 0) && (numCovered == 0))
		return true;
	else
		return false;
}

/***********************************************************
* scrambleField
* mix up the position of the bombs
***********************************************************/
void CPlayField::scrambleField(int numBombs)
{
	int bombCount = 0;

	m_numMaxBombs = numBombs;
		
	// place all the bombs
	while (bombCount < m_numMaxBombs)
	{
		int xpos = (rand() % m_fieldWidth);
		int ypos = (rand() % m_fieldHeight);
		// if there is not a bomb here
		if (playFieldArray[xpos][ypos].getType() != BOMB_TILE)
		{
			playFieldArray[xpos][ypos].setType(BOMB_TILE);			
			bombCount++;
		}
	}

	// place the blank and count tiles
	bombCount = 0;

	for (int y=0; y<m_fieldHeight; y++)
	{
		for (int x=0; x<m_fieldWidth; x++)
		{
			// not a bomb itself, could be a number
			if (playFieldArray[x][y].getType() != BOMB_TILE)
			{				
				//top left
				if ((x>0)&&(y>0)) {
					if (playFieldArray[x-1][y-1].getType() == BOMB_TILE)
						bombCount++;
				}
				//top
				if (y>0) {
					if (playFieldArray[x][y-1].getType() == BOMB_TILE)
						bombCount++;
				}
				//top right
				if ((y>0)&&(x<m_fieldWidth-1)) {
					if (playFieldArray[x+1][y-1].getType() == BOMB_TILE)
						bombCount++;
				}
				//left
				if (x>0) {
					if (playFieldArray[x-1][y].getType() == BOMB_TILE)
						bombCount++;
				}
				//right
				if (x<m_fieldWidth-1) {
					if (playFieldArray[x+1][y].getType() == BOMB_TILE)
						bombCount++;
				}
				//bottom left
				if ((x>0) && (y<m_fieldHeight-1)) {
					if (playFieldArray[x-1][y+1].getType() == BOMB_TILE)
						bombCount++;
				}
				//bottom
				if (y<m_fieldHeight-1) {
					if (playFieldArray[x][y+1].getType() == BOMB_TILE)
						bombCount++;
				}
				//bottom right
				if ((x<m_fieldWidth-1) && (y<m_fieldHeight-1)) {
					if (playFieldArray[x+1][y+1].getType() == BOMB_TILE)
						bombCount++;
				}
				playFieldArray[x][y].setType(bombCount);
				bombCount = 0;
			}			
		}
	}
}

/***********************************************************
* showAllBombs
* show where all the bombs are
***********************************************************/
void CPlayField::showAllBombs()
{
	for (int y=0; y<m_fieldHeight; y++)
	{
		for (int x=0; x<m_fieldWidth; x++)
		{
			if (playFieldArray[x][y].getType() == BOMB_TILE)
			{
				playFieldArray[x][y].setFlagged(false);
				playFieldArray[x][y].setCovered(false);
			}
		}
	}
}