#include "StdAfx.h"
#include "fieldtile.h"

CFieldTile::CFieldTile(void)
{
	m_covered = true;
	m_flagged = false;
	m_tileNum = 0;
	m_hilited = false;
}

CFieldTile::~CFieldTile(void)
{
}

/***********************************************************
* reset
* clear this tile
***********************************************************/
void CFieldTile::reset()
{
	m_tileNum = 0;
	m_covered = true;
	m_flagged = false;
	m_hilited = false;
}

/***********************************************************
* setType
* Set the type of this tile
***********************************************************/
void CFieldTile::setType(int tileType)
{
	m_type = tileType;
}

/***********************************************************
* setHilite
***********************************************************/
void CFieldTile::setHilite(bool state)
{
	m_hilited = state;
}

void CFieldTile::setCovered(bool state)
{
	m_covered = state;
}

void CFieldTile::setFlagged(bool state)
{
	m_flagged = state;
}