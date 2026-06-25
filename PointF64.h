#pragma once

class CPointF64
{
public:
	CPointF64();
	CPointF64(double f64X, double f64Y);
	CPointF64(const CPointF64& PtdPosition);
	virtual ~CPointF64();

public:
	const CPointF64& operator=(const CPointF64& ptdPosition);
	const CPointF64& operator=(const CPoint& ptdPosition);
	operator CPoint() const;

public:
	double m_f64X;
	double m_f64Y;
	int32_t m_i32LineThickness;
	COLORREF m_sLineColor;
};