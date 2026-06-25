#pragma once
class CViewData
{
public:
	CViewData();
	CViewData(CString strName, double f64OffsetX, double f64OffsetY, double f64Scale, bool bModified);
	virtual ~CViewData();

public:
	const CViewData& operator=(const CViewData& viewDataSrc);

public:
	CString m_strName;
	double m_f64OffsetX;
	double m_f64OffsetY;
	double m_f64Scale;
	bool m_bModified;
};

