
// LSYMDIPainterView.h: CLSYMDIPainterView 클래스의 인터페이스
//

#pragma once

#include "PointF64.h"
#include "ViewData.h"
#include <vector>
#include "LSYMDIPainterDoc.h"

#define WM_UPDATE_TOOLBAR (WM_USER + 1)
#define WM_UPDATE_COMBOBOX_THICKNESS (WM_USER + 2)
#define WM_UPDATE_COMBOBOX_COLOR (WM_USER + 3)
#define WM_SAVE_FILE (WM_USER + 4)
#define WM_LOAD_FILE (WM_USER + 5)
#define WM_UPDATE_VIEWDATA (WM_USER + 6)

class CLSYMDIPainterView : public CView
{
protected: // serialization에서만 만들어집니다.
	CLSYMDIPainterView() noexcept;
	DECLARE_DYNCREATE(CLSYMDIPainterView)

// 특성입니다.
public:
	CLSYMDIPainterDoc* GetDocument() const;

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:

// 구현입니다.
public:
	virtual ~CLSYMDIPainterView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

private:
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnUpdateAboutProgram(CCmdUI* pCmdUI);
	afx_msg void OnFileSave();
	afx_msg void OnUpdateFileSave(CCmdUI* pCmdUI);
	afx_msg void OnFileNew();
	afx_msg void OnLineThickness1();
	afx_msg void OnLineThickness2();
	afx_msg void OnLineThickness3();
	afx_msg void OnColorBlack();
	afx_msg void OnColorBlue();
	afx_msg void OnColorLightred();
	afx_msg void OnColorLime();
	afx_msg void OnUpdateLineThickness1(CCmdUI* pCmdUI);
	afx_msg void OnUpdateLineThickness2(CCmdUI* pCmdUI);
	afx_msg void OnUpdateLineThickness3(CCmdUI* pCmdUI);
	afx_msg void OnUpdateColorBlack(CCmdUI* pCmdUI);
	afx_msg void OnUpdateColorBlue(CCmdUI* pCmdUI);
	afx_msg void OnUpdateColorLightred(CCmdUI* pCmdUI);
	afx_msg void OnUpdateColorLime(CCmdUI* pCmdUI);
	afx_msg void OnColorUserDefined();
	afx_msg void OnUpdateColorUserDefined(CCmdUI* pCmdUI);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnUpdateFileClose(CCmdUI* pCmdUI);
	afx_msg void OnCbnSelchangeLineThickness();
	afx_msg void OnCbnSelchangeLineColor();
	afx_msg void OnFileClose();
	afx_msg void OnFileSaveAs();
	afx_msg void OnFileOpen();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnInformationNew();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

private:
	bool DrawLine(CPointF64& ptdStart, CPointF64& ptdEnd, CDC* pDC, CRect& rtWnd);
	bool ReDrawLines(CDC* pDc);
	bool FindInScreenPoint(CPointF64& ptdPt1, CPointF64& ptdPt2, CRect& rtWnd);
	bool OpenColorPicker();
	bool SaveFile();
	bool SaveFileAs(bool& bSaved);
	bool UpdateViewData();
	bool GetOffset(CPointF64& ptdOffset);
	CPointF64 ConvertCanvasToReal(CPointF64& ptdInput);
	CPointF64 ConvertRealToCanvas(CPointF64& ptdInput);
	
public:
	bool GetModified(bool& bModified);
	bool GetFileSaved(bool& bFileSaved);
	bool GetPointData(std::vector<std::vector<CPointF64>>& vct2F64PtdData);
	bool SetPointData(std::vector<std::vector<CPointF64>>& vct2F64PtdData);
	bool SetFileName(CString strFileName);
	bool GetFileName(CString& strFileName);
	bool UpdateFileName();
	bool InitData(CString* pStrFilePath, bool bOpenFile);
	bool SetWindowIndex(int32_t i32Index);
	bool GetWindowIndex(int32_t& i32Index);

private:
	enum ELineThickness
	{
		ELineThickness_PX1,
		ELineThickness_PX2,
		ELineThickness_PX3
	};

	enum ELineColor
	{
		ELineColor_BLACK,
		ELineColor_LIGHTRED,
		ELineColor_LIME,
		ELineColor_BLUE,
		ELineColor_USERDEFINED
	};

private:
	bool m_bDrawing;
	bool m_bModificated;
	bool m_bCursorInScreen;
	bool m_bWheelClicked;
	bool m_bWheeled;
	bool m_bMaxZoom;
	bool m_bMinZoom;
	bool m_bResize;
	bool m_bClearScreen;
	bool m_bMenuClicked;
	bool m_bFileSaved;
	bool m_bInitialized;
	double m_f64ZoomScale;
	int32_t m_i32DrawingIndex;
	int32_t m_i32LineThicknessIndex;
	int32_t m_i32LineColorIndex;
	int32_t m_i32ThicknessArrLength;
	int32_t m_i32ColorArrLength;
	int32_t m_i32LineThickness;
	int32_t m_i32WindowCnt;
	int32_t m_i32WindowIndex;
	int32_t m_i32ViewDataUpdateCnt;

private:
	CPointF64& m_ptdStart;
	CPointF64& m_ptdEnd;
	CPointF64& m_ptdOffset;
	CPointF64& m_ptdPivot;
	CPointF64& m_ptdPrevScreenCenter;
	CPointF64& m_ptdScreenCenter;
	CPointF64& m_ptdViewDataOffset;
	CString& m_strDefaultName;
	CString& m_strName;
	CString& m_strUnsavedName;
	CString& m_strProgramName;
	CString& m_strFilePath;
	CString& m_strExtension;
	CBitmap& m_btmMemMap;
	HACCEL m_hAccelTable;
	COLORREF& m_sLineColorPen;
	CPen& m_penCurrent;
	CViewData& m_viewData;

private:
	std::vector<std::vector<CPointF64>>& m_vct2F64Point;
	std::vector<CPointF64>& m_vctF64Temp;
	std::vector<CPointF64>& m_vctF64ZoomPoint;
	std::vector<double>& m_vctF64ZoomScale;
	int32_t* m_pI32ThicknessID;
	int32_t* m_pI32ColorID;
	int32_t* m_pI32ThicknessValue;
	COLORREF* m_pSLineColorValue;
};

#ifndef _DEBUG  // LSYMDIPainterView.cpp의 디버그 버전
inline CLSYMDIPainterDoc* CLSYMDIPainterView::GetDocument() const
   { return reinterpret_cast<CLSYMDIPainterDoc*>(m_pDocument); }
#endif

