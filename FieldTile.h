#pragma once

class CFieldTile
{
public:
	CFieldTile(void);
	~CFieldTile(void);
	void setType(int tileType);

	void setHilite(bool state);
	void setCovered(bool state);
	void setFlagged(bool state);
	void reset();

	inline int getType() { return m_type; }
	inline int getHilite() { return m_hilited; }
	inline bool isCovered() { return m_covered; }
	inline bool isFlagged() { return m_flagged; }

private:
	int m_type;									// tile type
	int m_tileNum;								// if this tile is a number, what is the number
	bool m_covered;								// is this tile covered?
	bool m_flagged;								// is this tile flagged?
	bool m_hilited;								// is this tile hilited?
};
