#pragma once

#include <map>
#include "MainFrm.h"
#include "ViewData.h"
#include "ListControlViewData.h"

#define WM_UPDATE_VIEWDATA (WM_USER + 6)

// LSYMDIPainterFormView 폼 보기

class LSYMDIPainterFormView : public CFormView
{
	DECLARE_DYNCREATE(LSYMDIPainterFormView)

protected:
	LSYMDIPainterFormView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~LSYMDIPainterFormView();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LSYMDIPainterFormView };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual void OnInitialUpdate();
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);

	DECLARE_MESSAGE_MAP()

private:
	bool CreateTable(int32_t i32Index, CViewData* pViewData);	
	bool ConvertIntegerToScientific(int32_t i32Src, CString& strDst);
	bool ConvertDoubleToScientific(double f64Src, CString& strDst);
	bool ReDraw(CPaintDC* pDc);
	bool SetScrollbars(bool bResize);
	bool MoveTable(int32_t i32Horz, int32_t i32Vert);

public:
	bool UpdateTable(int32_t i32Index, CViewData* pViewData);
	bool DeleteTable(int32_t i32Index);
	bool RelocateTable(bool bCreatedOrDeleted);
	bool RedrawScrollbar(bool bResize);
	bool IsDataEmpty(bool& bEmpty);
	bool GetHeightMax(int32_t& i32HeightMax);

public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg LRESULT OnUpdateTable(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnFileNew();
	afx_msg void OnPaint();
	afx_msg void OnFileOpen();
	afx_msg void OnCustomDrawListCtrl(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

private:
	std::map<int32_t, CListControlViewData*>& m_mapListControl;
	std::map<int32_t, CViewData*>& m_mapViewData;
	int32_t m_i32NextTablePosLeft;
	int32_t m_i32NextTablePosTop;
	int32_t m_i32WindowWidth;
	int32_t m_i32WindowHeight;
	int32_t m_i32WidthMax;
	int32_t m_i32HeightMax;
	int32_t m_i32VScrollPos;
	int32_t m_i32HScrollPos;
	const int32_t m_i32TableWidth;
	const int32_t m_i32TableHeight;
	const int32_t m_i32TableInterval;
	const int32_t m_i32ListLength;
	const int32_t m_i32ScrollbarWidth;
	COLORREF m_sLineColorBackgrd;
	CListCtrl* m_pLcUpdated;
	int32_t m_i32ViewIndex;
	int32_t m_i32UpdateCnt;
	bool m_bHScrollExist;
	bool m_bVScrollExist;
};


