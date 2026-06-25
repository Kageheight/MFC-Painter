#include "pch.h"
#include "ViewData.h"

CViewData::CViewData():
	m_strName{},
	m_f64OffsetX{},
	m_f64OffsetY{},
	m_f64Scale{},
	m_bModified{}
{
}

CViewData::CViewData(CString strName, double f64OffsetX, double f64OffsetY, double f64Scale, bool bModified):
	m_strName(strName),
	m_f64OffsetX(f64OffsetX),
	m_f64OffsetY(f64OffsetY),
	m_f64Scale(f64Scale),
	m_bModified(bModified)
{
}

CViewData::~CViewData()
{
}

const CViewData& CViewData::operator=(const CViewData& viewDataSrc)
{
	m_strName = viewDataSrc.m_strName;
	m_f64OffsetX = viewDataSrc.m_f64OffsetX;
	m_f64OffsetY = viewDataSrc.m_f64OffsetY;
	m_f64Scale = viewDataSrc.m_f64Scale;
	m_bModified = viewDataSrc.m_bModified;

	return *this;
}
