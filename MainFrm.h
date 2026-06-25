
// MainFrm.h: CMainFrame 클래스의 인터페이스
//

#pragma once

#define WM_UPDATE_TOOLBAR (WM_USER + 1)
#define WM_UPDATE_COMBOBOX_THICKNESS (WM_USER + 2)
#define WM_UPDATE_COMBOBOX_COLOR (WM_USER + 3)

#include <map>
#include "ViewData.h"
#include "ChildFrm.h"
#include "LSYMDIPainterView.h"
#include "LSYMDIPainterFormDoc.h"
#include "LSYMDIPainterFormView.h"
#include "ChildFrmForm.h"

class CMainFrame : public CMDIFrameWnd
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame() noexcept;

// 특성입니다.
public:

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 구현입니다.
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 컨트롤 모음이 포함된 멤버입니다.
	CToolBar          m_wndToolBar;
	CToolBar          m_wndToolBarClient;
	CStatusBar        m_wndStatusBar;
	CComboBox         m_cbbLineColor;
	CComboBox         m_cbbLineThickness;

// 생성된 메시지 맵 함수
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	DECLARE_MESSAGE_MAP()

private:
	bool SwitchToolbar();

public:
	afx_msg void OnClose();
	afx_msg LRESULT OnUpdateToolBar(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUpdateComboboxThickness(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUpdateComboboxColor(WPARAM wParam, LPARAM lParam);
	afx_msg void OnFileNew();
	afx_msg void OnFileOpen();
	afx_msg void OnAppExit();
	afx_msg void OnAboutProgram();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnInformationNew();
	afx_msg void OnUpdateInformationNew(CCmdUI* pCmdUI);
	afx_msg void OnDropDownFileNewButtonClicked(NMHDR* pNmHdr, LRESULT* pLRes);

public:
	CComboBox& GetComboBoxLineColor();
	CComboBox& GetComboBoxLineThickness();
	CToolBar& GetToolbar();
	LSYMDIPainterFormView* GetFormView();
	bool SetFileName(CString* pStrFileName, bool bNewFile, CChildFrame* pChildFrm);
	bool OnChildFrameClosed(bool bClosed);
	bool UpdateViewData(int32_t i32ViewIndex, CViewData* pViewDataNew);
	bool GetViewData(std::map<int32_t, CViewData*>** ppViewData);
	bool DeleteViewData(int32_t i32ViewIndex);
	bool SetMaximized(bool bMaximized, bool bPrevMaximized);
	bool GetMaximized(bool& bMaximized, bool& bPrevMaximized);
	bool UpdateChildFrameTitle();
	bool OnChildFrameFormClosed();
	bool SetInfoViewActivated(bool bActivated);
	bool IsFormViewExist(bool& bExist);

private:
	CBitmap& m_btmToolbar;
	CBitmap& m_btmToolbarDisable;
	CBitmap& m_btmToolbarClient;
	CImageList& m_imglToolbar;
	CImageList& m_imglToolbarDisbale;
	CImageList& m_imglToolbarClient;

private:
	CString& m_strExtension;
	CString& m_strProgramName;
	CString& m_strDefaultName;
	CString& m_strInfoViewName;
	int32_t m_i32WindowCnt;
	int32_t m_i32NameIndex;
	int32_t m_i32WindowIndex;
	bool m_bChildFrmClosed;
	bool m_bMaximized;
	bool m_bPrevMaximized;
	bool m_bInfoViewActivated;	
	std::map<int32_t, CViewData*>& m_mapViewData;
	LSYMDIPainterFormView* m_pFormView;
	LSYMDIPainterFormDoc* m_pFormDoc;
};
