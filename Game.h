#pragma once

class CPlayField;

class CGame
{	
public:
	CGame(void);
	~CGame(void);
	int checkWin();
	void reset(void);
	void draw(HDC* pDC);
	void LMouseButton(POINT point, bool isDown, bool scope);
	void RMouseButton(POINT point);
	void MouseOutofScope(void);

	inline bool isGameOver(void) { return m_gameOver; }

private:
	CPlayField *pField;

	bool m_gameOver;
	bool m_foundBomb;
};
