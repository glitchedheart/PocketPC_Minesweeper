#include "StdAfx.h"
#include "game.h"

#include "PlayField.h"

CGame::CGame(void)
{
	pField = new CPlayField();
	m_gameOver = false;
	m_foundBomb = false;
	pField->init();
}

CGame::~CGame(void)
{
	if (pField)
		delete pField;
}

/***********************************************************
* checkWin
* check if the game is over
***********************************************************/
int CGame::checkWin()
{
	bool rc = pField->checkWin();

	if (rc) {
		m_gameOver = true;
		return 1;
	}

	if (m_foundBomb)
	{
		m_gameOver = true;
		return -1;
	}

	return 0;
}

/***********************************************************
* RMouseButton
* handle the right mouse button
* WinCE - single click
***********************************************************/
void CGame::RMouseButton(POINT point)
{
	if (!m_gameOver)
	{		
		// pass this info to the playfield
		pField->RMouseButton(point);
	}	
}

/***********************************************************
* LMouseButton
* handle the left mouse button
* WinCE - tap and hold
***********************************************************/
void CGame::LMouseButton(POINT point, bool isDown, bool scope)
{
	if (!m_gameOver)
	{		
		// pass this info to the playfield
		pField->LMouseButton(point, isDown, scope);

		// if we found a bomb
		if (pField->isFoundBomb())
		{
			// game is over
			m_gameOver = true;
			m_foundBomb = true;
			// display all the bombs
			pField->showAllBombs();		
		}
	}
}

/***********************************************************
* draw
* call the draw method in the playfield class
***********************************************************/
void CGame::draw(HDC* pDC)
{
	pField->draw(pDC);
}

/***********************************************************
* reset
* reset the playfield
***********************************************************/
void CGame::reset(void)
{	
	pField->reset();							// reset the playfield
	pField->scrambleField(100);					// scramble the field
	m_foundBomb = false;
	m_gameOver = false;
}
