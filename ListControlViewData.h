#pragma once

class LSYMDIPainterFormView;

class CListControlViewData : public CListCtrl
{
	DECLARE_DYNAMIC(CListControlViewData)

public:
	CListControlViewData();
	virtual ~CListControlViewData();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLvnItemchanging(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
};