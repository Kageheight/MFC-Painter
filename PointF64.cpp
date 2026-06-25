#include "pch.h"
#include "PointF64.h"

CPointF64::CPointF64() :
	m_f64X(0.0),
	m_f64Y(0.0),
	m_i32LineThickness(0),
	m_sLineColor(RGB(0, 0, 0))
{

}

CPointF64::CPointF64(double f64X, double f64Y) :
	m_f64X(f64X),
	m_f64Y(f64Y),
	m_i32LineThickness(0),
	m_sLineColor(RGB(0, 0, 0))
{

}

CPointF64::CPointF64(const CPointF64& PtdPosition) :
	m_f64X(PtdPosition.m_f64X),
	m_f64Y(PtdPosition.m_f64Y),
	m_i32LineThickness(PtdPosition.m_i32LineThickness),
	m_sLineColor(PtdPosition.m_sLineColor)
{

}

CPointF64::~CPointF64()
{

}

const CPointF64& CPointF64::operator=(const CPointF64& ptdPosition)
{
	m_f64X = ptdPosition.m_f64X;
	m_f64Y = ptdPosition.m_f64Y;
	m_i32LineThickness = ptdPosition.m_i32LineThickness;
	m_sLineColor = ptdPosition.m_sLineColor;

	return *this;
}

const CPointF64& CPointF64::operator=(const CPoint& ptPosition)
{
	m_f64X = ptPosition.x;
	m_f64Y = ptPosition.y;
	m_i32LineThickness = 0;
	m_sLineColor = RGB(0, 0, 0);

	return *this;
}

CPointF64::operator CPoint() const
{
	CPoint ptRes((int32_t)m_f64X, (int32_t)m_f64Y);

	return ptRes;
}